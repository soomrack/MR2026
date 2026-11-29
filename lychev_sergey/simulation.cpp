// ============================================================
// Движок симуляции, здесь задаётся порядок действий:
// начисление процентов, бытовые траты, кредиты, ипотека и т.д.
// ============================================================

#include "simulation.h"
#include "events.h"
#include "mortgage.h"
#include "borrow.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>

// ============================================================
// Константы симуляции
// ============================================================

namespace {

constexpr int  SIMULATION_YEARS = 30;   // Длительность одного прогона (лет)
constexpr int  BENCHMARK_RUNS   = 1000; // Количество прогонов для статистики
constexpr int  START_YEAR       = 2026; // Начальный год
constexpr int  START_MONTH      = 9;    // Начальный месяц

// Сколько наличных человек оставляет себе "под матрасом"
// Всё, что выше — переводится на вклад под проценты
constexpr RUB  CASH_KEEP        = 50000;

} // namespace

// ============================================================
// Разбор аргументов командной строки
// ============================================================

Args parse_args(int argc, char** argv)
{
    Args a;
    // По умолчанию сид случайный (текущее время)
    a.base_seed = static_cast<unsigned>(std::time(nullptr));

    for (int i = 1; i < argc; ++i) {
        if (std::strcmp(argv[i], "-v") == 0) {
            a.verbose = true;
        } else if (std::strcmp(argv[i], "-1") == 0) {
            a.single = true;
        } else if (std::strcmp(argv[i], "-s") == 0 && i + 1 < argc) {
            a.base_seed = static_cast<unsigned>(std::atoi(argv[++i]));
        }
    }
    return a;
}

// ============================================================
// Инициализация мира
// ============================================================

void world_init(World& w)
{
    // 1. Создаём банки
    bank_init(w.alpha_bank, "AlphaBank");
    bank_init(w.micro_bank, "MicroFinance");
    w.micro_bank.is_mfo = true; // Включаем потолок переплаты (x3)

    // 2. Создаём людей
    person_init(w.alice, "Alice", w.alpha_bank);
    person_init(w.bob,   "Bob",   w.alpha_bank);

    // 3. Открываем счета для Alice
    int a_debit   = bank_open_account(w.alpha_bank, AccountKind::Debit, 0.0, 0, START_YEAR, START_MONTH);
    int a_deposit = bank_open_account(w.alpha_bank, AccountKind::Deposit, 9.6, 0, START_YEAR, START_MONTH);
    person_attach_accounts(w.alice, a_debit, a_deposit, -1);
    person_attach_mfo(w.alice, w.micro_bank);

    // 4. Открываем счета для Bob
    int b_debit   = bank_open_account(w.alpha_bank, AccountKind::Debit, 0.0, 0, START_YEAR, START_MONTH);
    int b_deposit = bank_open_account(w.alpha_bank, AccountKind::Deposit, 9.6, 0, START_YEAR, START_MONTH);
    person_attach_accounts(w.bob, b_debit, b_deposit, -1);
    person_attach_mfo(w.bob, w.micro_bank);

    // 5. Стартовые условия: оба снимают жильё за 30 000 руб
    w.alice.rent = 30000;
    w.bob.rent   = 30000;
}

// ============================================================
// Жизнь одного человека в течение месяца
// ============================================================

// Порядок действий строго определён, так как от него зависят балансы
void person_live_month(Person& p, int year, int month)
{
    // 1. Получаем зарплату (если не уволен и не болеем)
    person_apply_salary(p, month);

    // 2. Оплачиваем базовые нужды (еда, ЖКХ, аренда)
    person_pay_food(p);
    person_pay_utilities(p);
    person_pay_rent(p);

    // 3. Траты на машину, котика и хронические болезни
    person_pay_car(p, year, month);
    person_pay_pet(p, year, month);
    person_pay_chronic(p);

    // 4. Платим ипотеку (если она есть)
    mortgage_pay(p);

    // 5. Случайные события (болезни, премии, отпуск и т.д.)
    process_all_events(p, year, month);

    // 6. Проверяем подработку (если 2 месяца в минусе - ищем)
    person_update_side_job(p, month);

    // 7. Если после всех трат cash ушёл в минус - решаем проблему
    if (p.cash < 0) {
        borrow_handle_deficit(p, year, month);
    }

    // 8. Платим регулярные платежи по уже имеющимся кредитам
    person_pay_loans(p);

    // 9. Если есть свободные деньги - досрочно гасим кредиты 
    borrow_try_early_repay(p, year, month);

    // 10. Если есть ипотека и свободные деньги - гасим и её
    if (p.cash > 0 && p.has_mortgage) {
        mortgage_try_early_repay(p, year, month);
    }

    // 11. Излишек налички переводим на вклад под проценты
    if (p.cash > CASH_KEEP) {
        RUB surplus = p.cash - CASH_KEEP;
        person_move_to_deposit(p, surplus);
    }

    // 12. Если нет долгов - медленно повышаем кредитный рейтинг.
    if (!p.bankrupt && p.loan_count == 0) {
        person_change_credit_score(p, +1);
    }
}

// ============================================================
// Шаг симуляции на месяц
// ============================================================

void world_step_month(World& w, int year, int month)
{
    Person& alice = w.alice;
    Person& bob   = w.bob;

    alice.current_year  = year;
    alice.current_month = month;
    bob.current_year    = year;
    bob.current_month   = month;

    // 1. Банк начисляет проценты за прошедший месяц
    bank_accrue_monthly(w.alpha_bank);
    bank_accrue_monthly(w.micro_bank);

    // 2. Alice пытается взять ипотеку, как только накопила на взнос
    // Делаем это до person_live_month, чтобы она сразу перестала платить аренду
    if (!alice.has_apartment) {
        RUB price = person_apartment_price(alice, year, month);
        double down_raw = static_cast<double>(price) * MORTGAGE_DOWN_PERCENT / 100.0;
        RUB down = static_cast<RUB>(down_raw);
        
        RUB total = alice.cash;
        if (alice.deposit_acc >= 0) {
            total += bank_balance(*alice.bank, alice.deposit_acc);
        }

        if (total >= down) {
            mortgage_take(alice, price, year, month);
        }
    }

    // 3. Люди проживают месяц
    person_live_month(alice, year, month);
    person_live_month(bob,   year, month);

    // 4. Bob покупает квартиру за наличные, когда накопит полную сумму
    // Делаем это ПОСЛЕ проживания месяца, чтобы он не брал ипотеку
    if (!bob.has_apartment && bob.deposit_acc >= 0) {
        RUB price = person_apartment_price(bob, year, month);
        RUB dep   = bank_balance(*bob.bank, bob.deposit_acc);

        if (dep >= price) {
            if (bank_withdraw(*bob.bank, bob.deposit_acc, price)) {
                bob.has_apartment   = true;
                bob.apartment_price = price;
                bob.rent            = 0; // Больше не платим аренду
            }
        }
    }
}

// ============================================================
// Главный цикл симуляции
// ============================================================

RunResult run_one_simulation(unsigned seed, World& w)
{
    std::srand(seed);
    event_log.clear();
    world_init(w);

    RunResult r;
    bool a_had_side_job = false;
    bool b_had_side_job = false;

    int year = START_YEAR;
    int month = START_MONTH;

    // Крутим цикл 30 лет (360 месяцев)
    for (int step = 0; step < SIMULATION_YEARS * 12; ++step) {
        world_step_month(w, year, month);

        // Считаем количество новых подработок,
        // а не просто месяцы, проведённые на подработке
        if (w.alice.has_side_job && !a_had_side_job) {
            r.a_side_jobs++;
        }
        a_had_side_job = w.alice.has_side_job;

        if (w.bob.has_side_job && !b_had_side_job) {
            r.b_side_jobs++;
        }
        b_had_side_job = w.bob.has_side_job;

        // Увеличиваем дату
        if (month == 12) {
            year++;
            month = 1;
        } else {
            month++;
        }
    }

    // Фиксируем итоговый капитал после завершения симуляции
    w.alice.current_year  = year;
    w.alice.current_month = month;
    w.bob.current_year    = year;
    w.bob.current_month   = month;

    r.a_net = person_net_worth(w.alice);
    r.b_net = person_net_worth(w.bob);
    r.a_liq = person_liquid_capital(w.alice);
    r.b_liq = person_liquid_capital(w.bob);
    
    return r;
}

// ============================================================
// Сбор и вывод статистики
// ============================================================

void accumulate(const World& w, const RunResult& r, Stats& s)
{
    const Person& alice = w.alice;
    const Person& bob   = w.bob;

    // Капитал и ликвидность
    s.alice_net     += static_cast<double>(r.a_net);
    s.bob_net       += static_cast<double>(r.b_net);
    s.alice_liquid  += static_cast<double>(r.a_liq);
    s.bob_liquid    += static_cast<double>(r.b_liq);

    // Доходы и расходы
    s.alice_income  += static_cast<double>(alice.total_income);
    s.bob_income    += static_cast<double>(bob.total_income);
    s.alice_expense += static_cast<double>(alice.total_expense);
    s.bob_expense   += static_cast<double>(bob.total_expense);
    
    // Проценты по ипотеке
    s.alice_interest += static_cast<double>(alice.total_mortgage_interest);
    s.bob_interest   += static_cast<double>(bob.total_mortgage_interest);
    
    // Медицина
    s.alice_medical  += static_cast<double>(alice.total_medical_spent);
    s.bob_medical    += static_cast<double>(bob.total_medical_spent);
    
    // Состояние
    s.alice_happiness += alice.happiness;
    s.bob_happiness   += bob.happiness;
    s.alice_health    += alice.health;
    s.bob_health      += bob.health;
    
    // Рейтинг и подработки
    s.alice_score     += alice.credit_score;
    s.bob_score       += bob.credit_score;
    s.alice_side_jobs += r.a_side_jobs;
    s.bob_side_jobs   += r.b_side_jobs;

    // Победы (сравниваем чистый капитал)
    if (r.a_net > r.b_net) {
        s.alice_wins++;
    } else if (r.b_net > r.a_net) {
        s.bob_wins++;
    } else {
        s.draws++;
    }

    // Банкротства, депрессии, квартиры
    if (alice.bankrupt)      s.alice_bankrupt++;
    if (bob.bankrupt)        s.bob_bankrupt++;
    if (alice.depressed)     s.alice_depressed++;
    if (bob.depressed)       s.bob_depressed++;
    if (alice.has_apartment) s.alice_apartment++;
    if (bob.has_apartment)   s.bob_apartment++;
}

void print_stats(const Stats& s, int runs)
{
    std::printf("\n");
    std::printf("==============================================================\n");
    std::printf("  РЕЗУЛЬТАТЫ %d ПРОГОНОВ × %d лет (средние)\n", runs, SIMULATION_YEARS);
    std::printf("==============================================================\n");
    
    std::printf("Alice: капитал (ср.):    %14.0f\n", s.alice_net / runs);
    std::printf("Bob:   капитал (ср.):    %14.0f\n", s.bob_net / runs);
    std::printf("Alice: ликвидный (ср.):  %14.0f\n", s.alice_liquid / runs);
    std::printf("Bob:   ликвидный (ср.):  %14.0f\n", s.bob_liquid / runs);
    
    std::printf("Alice: недвижимость:     %14.0f\n", (s.alice_net - s.alice_liquid) / runs);
    std::printf("Bob:   недвижимость:     %14.0f\n", (s.bob_net - s.bob_liquid) / runs);
    
    std::printf("Alice: доходы (ср.):     %14.0f\n", s.alice_income / runs);
    std::printf("Bob:   доходы (ср.):     %14.0f\n", s.bob_income / runs);
    std::printf("Alice: расходы (ср.):    %14.0f\n", s.alice_expense / runs);
    std::printf("Bob:   расходы (ср.):    %14.0f\n", s.bob_expense / runs);
    
    std::printf("Alice: проценты ипотеки: %14.0f\n", s.alice_interest / runs);
    std::printf("Bob:   проценты ипотеки: %14.0f\n", s.bob_interest / runs);
    std::printf("Alice: медицина (ср.):   %14.0f\n", s.alice_medical / runs);
    std::printf("Bob:   медицина (ср.):   %14.0f\n", s.bob_medical / runs);
    
    std::printf("Alice: подработок:       %14.1f\n", s.alice_side_jobs / runs);
    std::printf("Bob:   подработок:       %14.1f\n", s.bob_side_jobs / runs);
    
    std::printf("Alice: счастье (ср.):    %14.1f\n", s.alice_happiness / runs);
    std::printf("Bob:   счастье (ср.):    %14.1f\n", s.bob_happiness / runs);
    std::printf("Alice: здоровье (ср.):   %14.1f\n", s.alice_health / runs);
    std::printf("Bob:   здоровье (ср.):   %14.1f\n", s.bob_health / runs);
    std::printf("Alice: рейтинг (ср.):    %14.1f\n", s.alice_score / runs);
    std::printf("Bob:   рейтинг (ср.):    %14.1f\n", s.bob_score / runs);
    
    std::printf("--------------------------------------------------------------\n");
    std::printf("Побед Alice: %d, Bob: %d, ничьих: %d\n", s.alice_wins, s.bob_wins, s.draws);
    std::printf("Банкротств: Alice=%d, Bob=%d\n", s.alice_bankrupt, s.bob_bankrupt);
    std::printf("Депрессий:  Alice=%d, Bob=%d\n", s.alice_depressed, s.bob_depressed);
    std::printf("С квартирой: Alice=%d, Bob=%d\n", s.alice_apartment, s.bob_apartment);
    std::printf("==============================================================\n");

    if (s.alice_wins > s.bob_wins) {
        std::printf("ВЫВОД: ипотека выгоднее накоплений\n");
    } else if (s.bob_wins > s.alice_wins) {
        std::printf("ВЫВОД: накопления выгоднее ипотеки\n");
    } else {
        std::printf("ВЫВОД: стратегии равнозначны\n");
    }
    std::printf("==============================================================\n");
}

// ============================================================
// Режимы запуска
// ============================================================

int run_single(unsigned seed)
{
    std::printf("Один прогон, seed=%u, лог включён\n\n", seed);

    event_log.verbose = true;
    event_log.clear();

    World w;
    RunResult r = run_one_simulation(seed, w);

    Stats stats;
    accumulate(w, r, stats);
    print_stats(stats, 1);
    event_log.print();

    std::printf("\nНажмите Enter...\n");
    std::getchar();
    return 0;
}

int run_benchmark(unsigned base_seed, bool verbose)
{
    std::printf("Запускаем %d прогонов по %d лет...\n", BENCHMARK_RUNS, SIMULATION_YEARS);
    std::printf("base_seed = %u\n", base_seed);

    event_log.verbose = false;
    Stats stats;

    for (int run = 0; run < BENCHMARK_RUNS; ++run) {
        World w;
        unsigned current_seed = base_seed + static_cast<unsigned>(run);
        RunResult r = run_one_simulation(current_seed, w);
        
        accumulate(w, r, stats);

        // Каждые 100 прогонов печатаем прогресс
        if ((run + 1) % 100 == 0) {
            std::printf("  прогресс: %d / %d\n", run + 1, BENCHMARK_RUNS);
        }
    }

    print_stats(stats, BENCHMARK_RUNS);

    // Если попросили подробный вывод - запускаем один прогон для лога
    if (verbose) {
        std::printf("\n=== Лог событий последнего прогона ===\n");
        event_log.verbose = true;
        event_log.clear();

        World w;
        run_one_simulation(base_seed, w);
        event_log.print();
        event_log.verbose = false;
    }

    std::printf("\nНажмите Enter...\n");
    std::getchar();
    return 0;
}
