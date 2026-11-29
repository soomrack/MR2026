// ============================================================
// Реализация жизненного цикла: заработок, траты, обслуживание 
//кредитов, работа со вкладами и вычисление капитала
// ============================================================

#include "person.h"

#include <cmath>
#include <cstdio>
#include <cstdlib>

// ============================================================
// Внутренние хелперы
// ============================================================

namespace {

// Ограничивает значение здоровья/счастья диапазоном [0, 100]
int clamp_points(int v)
{
    if (v < 0)   return 0;
    if (v > 100) return 100;
    return v;
}

// Ограничивает кредитный рейтинг диапазоном [300, 850]
int clamp_score(int v)
{
    if (v < 300) return 300;
    if (v > 850) return 850;
    return v;
}

// Инфлирует сумму на месячный процент и округляет до рубля
// rate_year_percent — это годовая ставка, мы переводим её в месячную
RUB inflate_monthly(RUB value, double rate_year_percent)
{
    const double r_month = monthly_rate_from_year_percent(rate_year_percent);
    double raw = static_cast<double>(value) * (1.0 + r_month);
    long long rounded = std::llround(raw);
    return static_cast<RUB>(rounded);
}

// Списывает деньги и увеличивает счётчик расходов
void pay_expense(Person& p, RUB value)
{
    if (value == 0) {
        return;
    }
    p.cash          -= value;
    p.total_expense += value;
}

// Заплатить по одному кредитному счёту: min(monthly_payment, balance, cash)
// Платим столько, сколько можем
void pay_one_loan(Bank& bank, int acc, RUB& cash, RUB& total_expense)
{
    Account* a = bank_get(bank, acc);
    if (a == nullptr || !a->active || a->balance == 0) {
        return;
    }

    RUB payment = a->monthly_payment;
    if (payment > a->balance) {
        payment = a->balance;
    }
    if (payment > cash) {
        payment = cash;
    }
    
    if (payment <= 0) {
        return;
    }

    if (bank_deposit(bank, acc, payment)) {
        cash          -= payment;
        total_expense += payment;
    }
}

// Считает сумму ежемесячных платежей по всем активным кредитам
// из массива индексов (для person_monthly_expenses)
RUB sum_loan_payments(Bank& bank, const int* accs, int count)
{
    RUB total = 0;
    for (int i = 0; i < count; ++i) {
        if (accs[i] < 0) {
            continue;
        }
        Account* a = bank_get(bank, accs[i]);
        if (a != nullptr && a->active && a->balance > 0) {
            total += a->monthly_payment;
        }
    }
    return total;
}

} // namespace

// ============================================================
// Инициализация
// ============================================================

// Задаёт стартовые значения для нового человека
void person_init(Person& p, const std::string& name, Bank& bank)
{
    p.name = name;
    p.bank = &bank;
    p.mfo  = nullptr;

    p.debit_acc    = -1;
    p.deposit_acc  = -1;
    p.mortgage_acc = -1;

    p.loan_count = 0;
    p.mfo_count  = 0;
    for (int i = 0; i < MAX_CREDITS; ++i) {
        p.loan_accs[i] = -1;
        p.mfo_accs[i]  = -1;
    }

    p.cash   = 200000;
    p.salary = 100000;
    p.salary2 = 0;
    p.salary_indexation = 6.0;

    p.side_job_income = 30000;
    p.has_side_job         = false;
    p.side_job_months_left = 0;
    p.months_in_deficit    = 0;

    p.food      = 25000;
    p.utilities = 8000;
    p.rent      = 0;
    p.pet       = 3000;

    p.infl_food      = 6.0;
    p.infl_utilities = 8.0;
    p.infl_rent      = 6.0;
    p.infl_pet       = 7.0;

    p.health     = 90;
    p.health_max = 100;
    p.happiness  = 80;

    p.alive    = true;
    p.bankrupt = false;

    p.credit_score = 700;

    p.has_apartment   = false;
    p.apartment_price = 8000000;

    p.current_year  = 2026;
    p.current_month = 9;

    p.has_cat              = true;
    p.cat_age_months       = 36;
    p.months_without_cat   = 0;
    p.months_until_new_cat = 0;
    p.cats_total           = 1;

    p.mortgage_newly_opened = false;
    p.mortgage_refund_total = 0;

    car_init(p.car);
}

void person_attach_accounts(Person& p, int debit, int deposit, int mortgage)
{
    p.debit_acc    = debit;
    p.deposit_acc  = deposit;
    p.mortgage_acc = mortgage;
}

void person_attach_mfo(Person& p, Bank& mfo)
{
    p.mfo = &mfo;
}

// ============================================================
// Доходы и расходы
// ============================================================

// Начисляет зарплату раз в месяц
// Если человек безработный или болеет - зарплата не приходит
void person_apply_salary(Person& p, int month)
{
    if (!p.alive) {
        return;
    }

    if (p.unemployed_months > 0) { 
        p.unemployed_months--; 
        return; 
    }
    if (p.sick_months > 0) { 
        p.sick_months--; 
        return; 
    }

    // В декабре проходит плановая индексация оклада
    if (month == 12) {
        double factor = 1.0 + p.salary_indexation / 100.0;
        p.salary = static_cast<RUB>(static_cast<double>(p.salary) * factor);
    }

    RUB income = p.salary + p.salary2;
    
    // В депрессии работается хуже - доход падает на 20%
    if (p.depressed) {
        double factor = 0.8;
        income = static_cast<RUB>(static_cast<double>(income) * factor);
    }

    p.cash         += income;
    p.total_income += income;
}

// Логика подработки: если человек два месяца подряд в минусе,
// он ищет подработку на 6 месяцев
void person_update_side_job(Person& p, int month)
{
    (void)month; 

    if (!p.alive || p.bankrupt) {
        return;
    }

    if (p.cash < 0) {
        p.months_in_deficit++;
    } else {
        p.months_in_deficit = 0;
    }

    // Уменьшаем счётчик до активации: если осталось 1 месяц,
    // он отработает этот месяц и отключится
    if (p.has_side_job) {
        p.side_job_months_left--;
        if (p.side_job_months_left <= 0) {
            p.has_side_job = false;
            p.salary2      = 0;
        }
    }

    // Если 2 месяца в минусе и подработки нет — начинаем
    if (!p.has_side_job && p.months_in_deficit >= 2) {
        p.has_side_job         = true;
        p.side_job_months_left = 6;
        p.salary2              = p.side_job_income;
    }
}

void person_pay_food(Person& p)
{
    pay_expense(p, p.food);
    p.food = inflate_monthly(p.food, p.infl_food);
}

void person_pay_utilities(Person& p)
{
    pay_expense(p, p.utilities);
    p.utilities = inflate_monthly(p.utilities, p.infl_utilities);
}

void person_pay_rent(Person& p)
{
    pay_expense(p, p.rent);
    if (p.rent > 0) {
        p.rent = inflate_monthly(p.rent, p.infl_rent);
    }
}

void person_pay_car(Person& p, int year, int month)
{
    car_monthly(p.car, p.cash, p.total_expense, year, month, p.name.c_str());
}

void person_pay_chronic(Person& p)
{
    if (!p.has_chronic_disease) {
        return;
    }
    pay_expense(p, p.chronic_monthly_cost);
    p.total_medical_spent     += p.chronic_monthly_cost;
    p.medical_spent_this_year += p.chronic_monthly_cost;
}

void person_pay_pet(Person& p, int year, int month)
{
    (void)year; 
    (void)month;

    if (!p.has_cat) {
        p.months_without_cat++;
        
        // Ждём от 2 до 5 месяцев, чтобы завести нового кота
        if (p.months_until_new_cat == 0) {
            p.months_until_new_cat = 2 + std::rand() % 4;
        }

        if (p.months_without_cat >= p.months_until_new_cat) {
            p.has_cat              = true;
            p.cat_age_months       = 0;
            p.pet                  = 3000;
            p.months_without_cat   = 0;
            p.months_until_new_cat = 0;
            p.cats_total++;
            person_change_happiness(p, +15);
        }
        return;
    }

    pay_expense(p, p.pet);
    p.pet = inflate_monthly(p.pet, p.infl_pet);
    p.cat_age_months++;

    // Кот живёт 15 лет (180 месяцев)
    if (p.cat_age_months >= 15 * 12) {
        p.has_cat            = false;
        p.months_without_cat = 0;
        person_change_happiness(p, -30);
    }
}

// ============================================================
// Кредиты и вклады
// ============================================================

// Списывает ежемесячные платежи по всем кредитам
void person_pay_loans(Person& p)
{
    if (!p.alive || p.bankrupt) {
        return;
    }

    // Банковские кредиты
    for (int i = 0; i < p.loan_count; ++i) {
        if (p.loan_accs[i] < 0) {
            continue;
        }
        Account* a = bank_get(*p.bank, p.loan_accs[i]);
        
        // Если кредит взят в этом же месяце, мы его не платим
        // Иначе человек мгновенно уйдёт в минус и возьмёт ещё один
        if (a != nullptr && 
            a->opened_year == p.current_year && 
            a->opened_month == p.current_month) {
            continue;
        }
        
        pay_one_loan(*p.bank, p.loan_accs[i], p.cash, p.total_expense);
    }

    // Микрозаймы (логика та же)
    if (p.mfo) {
        for (int i = 0; i < p.mfo_count; ++i) {
            if (p.mfo_accs[i] < 0) {
                continue;
            }
            Account* a = bank_get(*p.mfo, p.mfo_accs[i]);
            
            if (a != nullptr && 
                a->opened_year == p.current_year && 
                a->opened_month == p.current_month) {
                continue;
            }
            
            pay_one_loan(*p.mfo, p.mfo_accs[i], p.cash, p.total_expense);
        }
    }
}

// Переводит деньги с налички на вклад
void person_move_to_deposit(Person& p, RUB amount)
{
    if (amount > p.cash) {
        amount = p.cash;
    }
    if (amount <= 0) {
        return;
    }
    if (p.deposit_acc < 0) {
        return;
    }

    // Проверяем возврат bank_deposit на случай отказа банка
    if (bank_deposit(*p.bank, p.deposit_acc, amount)) {
        p.cash -= amount;
    }
}

// Если налички меньше target, снимает недостающее с вклада
void person_ensure_cash(Person& p, RUB target)
{
    if (p.cash >= target) {
        return;
    }
    if (p.deposit_acc < 0) {
        return;
    }

    RUB need = target - p.cash;
    RUB have = bank_balance(*p.bank, p.deposit_acc);
    RUB take = (need < have) ? need : have;
    
    if (take <= 0) {
        return;
    }

    if (bank_withdraw(*p.bank, p.deposit_acc, take)) {
        p.cash += take;
    }
}

// Режим жёсткой экономии после банкротства.
void person_bankrupt_austerity(Person& p)
{
    if (p.food      > 15000) p.food      = 15000;
    if (p.utilities >  5000) p.utilities =  5000;
    if (p.pet       >  1500) p.pet       =  1500;
    
    p.car.has_car = false;
    
    // Если жил в своей квартире - теперь придётся снимать (минимум 20к)
    if (p.rent < 20000) {
        p.rent = 20000;
    }
}

// ============================================================
// Изменение состояния (здоровье, счастье, рейтинг)
// ============================================================

void person_change_health(Person& p, int delta)
{
    p.health += delta;
    
    if (p.health > p.health_max) {
        p.health = p.health_max;
    }
    if (p.health < 0) {
        p.health = 0;
    }
    if (p.health == 0) {
        p.alive = false;
    }
}

void person_change_happiness(Person& p, int delta)
{
    p.happiness = clamp_points(p.happiness + delta);
}

void person_change_credit_score(Person& p, int delta)
{
    p.credit_score = clamp_score(p.credit_score + delta);
}

// ============================================================
// Подсчёт капитала и запросы
// ============================================================

// Сумма всех регулярных ежемесячных расходов
RUB person_monthly_expenses(const Person& p)
{
    RUB total = p.food + p.utilities + p.rent + p.pet + p.mortgage_payment;
    
    if (p.has_chronic_disease) {
        total += p.chronic_monthly_cost;
    }

    total += sum_loan_payments(*p.bank, p.loan_accs, p.loan_count);
    if (p.mfo) {
        total += sum_loan_payments(*p.mfo, p.mfo_accs, p.mfo_count);
    }

    return total;
}

// Рыночная стоимость квартиры на текущий месяц
// Считаем, что недвижимость растёт на 6% в год
RUB person_apartment_price(const Person& p, int year, int month)
{
    (void)p;
    int months = (year - 2026) * 12 + (month - 9);
    if (months < 0) {
        months = 0;
    }

    const double r_month = monthly_rate_from_year_percent(6.0);
    double k = std::pow(1.0 + r_month, months);
    double price = 8000000.0 * k;
    
    return static_cast<RUB>(std::llround(price));
}

// Ликвидный капитал: наличка + вклады - долги по кредитам - ипотека + машина
RUB person_liquid_capital(const Person& p)
{
    RUB net = p.cash;

    if (p.deposit_acc >= 0) net += bank_balance(*p.bank, p.deposit_acc);
    if (p.debit_acc   >= 0) net += bank_balance(*p.bank, p.debit_acc);

    for (int i = 0; i < p.loan_count; ++i) {
        if (p.loan_accs[i] >= 0) {
            net -= bank_balance(*p.bank, p.loan_accs[i]);
        }
    }

    if (p.mfo) {
        for (int i = 0; i < p.mfo_count; ++i) {
            if (p.mfo_accs[i] >= 0) {
                net -= bank_balance(*p.mfo, p.mfo_accs[i]);
            }
        }
    }

    net -= p.mortgage_debt;
    
    // Учет машины
    // Берем цену новой машины (она инфлируется в car_monthly)
    // и применяем коэффициент износа. Каждый год машина дешевеет на 10%,
    // но не ниже 20% от стоимости новой (чтобы не ушла в ноль)
    if (p.car.has_car) {
        // Считаем возраст в годах (дробное число).
        double age_years = static_cast<double>(p.car.age_months) / 12.0;
        
        // Износ: 1.0 (новая) - 0.10 (10% в год) * возраст
        double depreciation = 1.0 - (age_years * 0.10);
        
        // Ограничиваем износ: машина не может стоить меньше 20% от новой
        if (depreciation < 0.20) {
            depreciation = 0.20;
        }
        
        // Если машина сломана, она стоит совсем дешево
        if (p.car.broken) {
            depreciation = 0.10;
        }
        
        double car_val = static_cast<double>(p.car.new_car_price) * depreciation;
        net += static_cast<RUB>(car_val);
    }

    return net;
}

// Полный капитал: ликвидный + рыночная стоимость квартиры
RUB person_net_worth(const Person& p)
{
    RUB net = person_liquid_capital(p);
    if (p.has_apartment) {
        net += person_apartment_price(p, p.current_year, p.current_month);
    }
    return net;
}

// Продажа квартиры: деньги на руки, флаги сбрасываются
void person_sell_apartment(Person& p)
{
    if (!p.has_apartment) {
        return;
    }
    
    p.cash          += person_apartment_price(p, p.current_year, p.current_month);
    p.has_apartment  = false;
    p.has_mortgage   = false;
    p.mortgage_debt  = 0;
}

// ============================================================
// Печать состояния
// ============================================================

void person_print(const Person& p)
{
    std::printf("\n=== %s ===\n", p.name.c_str());
    
    
    const char* alive_str     = p.alive     ? "да" : "нет";
    const char* bankrupt_str  = p.bankrupt  ? "да" : "нет";
    const char* depressed_str = p.depressed ? "да" : "нет";
    
    std::printf("Жив: %s, банкрот: %s, депрессия: %s\n",
                alive_str, bankrupt_str, depressed_str);
                
    std::printf("Наличные:          %lld\n", static_cast<long long>(p.cash));

    if (p.deposit_acc >= 0) {
        std::printf("Вклад:             %lld\n",
                    static_cast<long long>(bank_balance(*p.bank, p.deposit_acc)));
    }

    for (int i = 0; i < p.loan_count; ++i) {
        if (p.loan_accs[i] < 0) continue;
        const RUB d = bank_balance(*p.bank, p.loan_accs[i]);
        if (d > 0) {
            std::printf("Потреб. кредит #%d: %lld\n",
                        i, static_cast<long long>(d));
        }
    }

    if (p.mfo) {
        for (int i = 0; i < p.mfo_count; ++i) {
            if (p.mfo_accs[i] < 0) continue;
            const RUB d = bank_balance(*p.mfo, p.mfo_accs[i]);
            if (d > 0) {
                std::printf("Микрозайм #%d:      %lld\n",
                            i, static_cast<long long>(d));
            }
        }
    }

    if (p.has_mortgage) {
        std::printf("Ипотека (долг):    %lld (осталось %d мес)\n",
                    static_cast<long long>(p.mortgage_debt),
                    p.mortgage_months_left);
    }

    const char* apt_str = p.has_apartment ? "да" : "нет";
    std::printf("Квартира:          %s\n", apt_str);
    
    if (p.has_apartment) {
        std::printf("Стоимость квартиры (рынок): %lld\n",
                    static_cast<long long>(
                        person_apartment_price(p, p.current_year, p.current_month)));
    }

    const char* car_str = "рабочая";
    if (!p.car.has_car) {
        car_str = "нет";
    } else if (p.car.broken) {
        car_str = "сломана";
    }
    std::printf("Машина:            %s\n", car_str);

    const char* cat_str = p.has_cat ? "жив" : "нет";
    std::printf("Котик:             %s (возраст %d мес, всего %d)\n",
                cat_str, p.cat_age_months, p.cats_total);

    std::printf("Зарплата:          %lld", static_cast<long long>(p.salary));
    if (p.has_side_job) {
        std::printf(" + подработка %lld (осталось %d мес)",
                    static_cast<long long>(p.side_job_income),
                    p.side_job_months_left);
    }
    std::printf("\n");

    std::printf("Без работы: %d мес, болеет: %d мес\n",
                p.unemployed_months, p.sick_months);
    std::printf("Здоровье: %d / %d, счастье: %d\n",
                p.health, p.health_max, p.happiness);
    std::printf("Кредитный рейтинг: %d\n", p.credit_score);

    const char* chron_str = p.has_chronic_disease ? "да" : "нет";
    std::printf("Хроническая: %s", chron_str);
    if (p.has_chronic_disease) {
        std::printf(" (лечение %lld/мес)",
                    static_cast<long long>(p.chronic_monthly_cost));
    }
    std::printf("\n");

    std::printf("Простуд:%d гриппов:%d травм:%d больниц:%d\n",
                p.cold_count, p.flu_count, p.injury_count, p.hospital_count);

    std::printf("Потрачено медицина: %lld\n",
                static_cast<long long>(p.total_medical_spent));
    std::printf("Всего доходов:      %lld\n",
                static_cast<long long>(p.total_income));
    std::printf("Всего расходов:     %lld\n",
                static_cast<long long>(p.total_expense));
    std::printf("Проценты (ипотека): %lld\n",
                static_cast<long long>(p.total_mortgage_interest));
    std::printf("Кредитов: %d (микро: %d)\n",
                p.credits_taken, p.micro_taken);
    std::printf("Ликвидный капитал:  %lld\n",
                static_cast<long long>(person_liquid_capital(p)));
    std::printf("Чистый капитал:     %lld\n",
                static_cast<long long>(person_net_worth(p)));
}
