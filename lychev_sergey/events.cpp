// ============================================================
// Случайные события в жизни Person: работа, здоровье, настроение, финансы. 
//Каждое событие проверяет свой шанс и применяет эффект
// Все события вызываются из process_all_events (см. конец файла)
// ============================================================

#include "events.h"

#include <cstdio>
#include <cstdlib>

// Глобальный лог событий. По умолчанию verbose = false, поэтому
// add() ничего не делает. Выключено т.к. при 1000 прогонов нет смысла и забьет память
// Записи включаются в run_single и в verbose-режиме бенчмарка
EventLog event_log;

// ============================================================
// Внутренние константы
//
// Лимиты налоговых вычетов - из НК РФ:
//   - социальный вычет (лечение): база 150 000 руб/год, возврат 13% = 19 500
//   - имущественный вычет по процентам ипотеки: база 3 000 000 руб
//     за всё время, возврат 13% = 390 000
//
// В модели ограничивается годовым доходом - допустимое упрощение
// ============================================================

namespace {

constexpr RUB SOCIAL_REFUND_MAX   = 19500;   // 150 000 * 13%
constexpr RUB MORTGAGE_REFUND_MAX = 390000;  // 3 000 000 * 13%

} // namespace

// ============================================================
// Генератор случайных чисел для реализации шанса ивента
// Сид задаётся через std::srand в run_one_simulation
// ============================================================

bool roll_chance(double p)
{
    double r = static_cast<double>(std::rand()) / RAND_MAX;
    return r < p;
}

// Случайное целое в диапазоне [lo, hi] включительно, кол-во месяцев 
//для некоторых функций (например срок безработицы)
int roll_range(int lo, int hi)
{
    int span = hi - lo + 1;
    return lo + std::rand() % span;
}

// ============================================================
// EventLog
// ============================================================

// Печатает накопленные записи лога. Чтобы записи копились, нужно поставить
// event_log.verbose = true (это делает run_single)
void EventLog::print() const
{
    if (lines.empty()) {
        return;
    }

    int n = static_cast<int>(lines.size());
    std::printf("\n=== Лог событий (%d) ===\n", n);

    // Проходим по всем строкам лога по индексу
    for (int i = 0; i < n; ++i) {
        std::printf("  %s\n", lines[i].c_str());
    }
}

// ============================================================
// Внутренние хелперы
// ============================================================

namespace {

// Формирует префикс строки лога: [2026-09] Alice
// Ширина 5 у %-5s - чтобы имена разной длины (Alice, Bob)
// выравнивались в столбик
std::string stamp(int year, int month, const std::string& who)
{
    char buf[64];
    std::snprintf(buf, sizeof(buf), "[%04d-%02d] %-5s",
                  year, month, who.c_str());
    return std::string(buf);
}

// Переводит RUB в строку
std::string rub_to_string(RUB value)
{
    long long v = static_cast<long long>(value);
    return std::to_string(v);
}

// Применяет эффект лечения: списывает стоимость, учитывает
// медицину в статистике, штрафует здоровье и счастье, логирует
//
// can_pay = (cash >= cost)
//   Если денег хватает - здоровье теряется ВДВОЕ меньше
//   (лечение помогает)
//   Если нет — полная потеря
//
// ВАЖНО: cost списывается ВСЕГДА, даже если денег не хватает -
// cash уходит в минус. Это осознанно: borrow_handle_deficit
// на следующем шаге увидит минус и возьмёт кредит или МФО
// Так моделируется "лечение в долг" без отдельной ветки
//
// sick_months > 0 — человек проболеет это число месяцев;
// в эти месяцы зарплата не приходит (см. person_apply_salary в person.cpp)
void treat(Person& p, int year, int month,
           const std::string& name,
           RUB cost, int health_loss_if_paid, int health_loss_if_broke,
           int sick_months)
{
    bool can_pay = (p.cash >= cost);

    int health_loss;
    if (can_pay) {
        health_loss = health_loss_if_paid / 2;
    } else {
        health_loss = health_loss_if_broke;
    }

    p.cash                     -= cost;
    p.total_expense            += cost;
    p.total_medical_spent      += cost;
    p.medical_spent_this_year  += cost;
    person_change_health(p, -health_loss);

    // В логе подчёркиваем, было ли лечение оплачено
    const char* paid_mark = "";
    if (can_pay) {
        paid_mark = " (лечение): -";
    } else {
        paid_mark = " (БЕЗ лечения): -";
    }
    event_log.add(stamp(year, month, p.name) + " " + name +
                  paid_mark + rub_to_string(cost));

    // Любая болезнь портит настроение
    person_change_happiness(p, -3);

    if (sick_months > 0) {
        p.sick_months = sick_months;
    }
}

} // namespace

// ============================================================
// События: работа
// ============================================================

// Повышение зарплаты на 10%. Только в декабре, только для
// работающего и не болеющего. Шанс 20%

void event_promotion(Person& p, int year, int month)
{
    if (!p.alive || p.bankrupt || month != 12) {
        return;
    }
    if (p.unemployed_months > 0 || p.sick_months > 0) {
        return;
    }
    if (!roll_chance(0.20)) {
        return;
    }

    double factor = 1.10;
    p.salary = static_cast<RUB>(static_cast<double>(p.salary) * factor);

    event_log.add(stamp(year, month, p.name) + " повышение: " +
                  rub_to_string(p.salary));
}

// Потеря работы. Шанс 2% в месяц. Человек остаётся без работы
// на 3-6 месяцев, зарплата в эти месяцы не начисляется
void event_job_loss(Person& p, int year, int month)
{
    if (!p.alive || p.bankrupt || p.unemployed_months > 0) {
        return;
    }
    if (!roll_chance(0.02)) {
        return;
    }

    p.unemployed_months = roll_range(3, 6);
    person_change_happiness(p, -10);
    event_log.add(stamp(year, month, p.name) + " потеря работы");
}

// Поиск новой работы. Шанс 25% в месяц. Новая зарплата на 10% ниже старой
// Проверяется сразу после event_job_loss, поэтому в теории
// человека могут уволить и в тот же месяц нанять обратно 
void event_new_job(Person& p, int year, int month)
{
    if (!p.alive || p.bankrupt || p.unemployed_months == 0) {
        return;
    }
    if (!roll_chance(0.25)) {
        return;
    }

    p.unemployed_months = 0;
    double factor = 0.90;
    p.salary = static_cast<RUB>(static_cast<double>(p.salary) * factor);
    person_change_happiness(p, +5);
    event_log.add(stamp(year, month, p.name) + " новая работа");
}

// ============================================================
// События: здоровье
//
// Все болезни независимы: за один месяц человек может подхватить
// и простуду, и грипп, и отравление — каждая со своим шансом.
// Порядок вызова: event_illness прогоняет все подряд (см. ниже).
// ============================================================

// Простуда. Шанс 5% в месяц
void event_cold(Person& p, int year, int month)
{
    if (!p.alive) {
        return;
    }
    if (!roll_chance(0.05)) {
        return;
    }

    treat(p, year, month, "простуда", 3000, 2, 2, 0);
    p.cold_count++;
}

// Грипп. Шанс 2% в месяц
void event_flu(Person& p, int year, int month)
{
    if (!p.alive) {
        return;
    }
    if (!roll_chance(0.02)) {
        return;
    }

    treat(p, year, month, "грипп", 7000, 4, 4, 0);
    p.flu_count++;
}

// Пищевое отравление. Шанс 1% в месяц
void event_food_poisoning(Person& p, int year, int month)
{
    if (!p.alive) {
        return;
    }
    if (!roll_chance(0.01)) {
        return;
    }

    treat(p, year, month, "отравление", 5000, 3, 3, 0);
}

// Травма. Шанс 0.5% в месяц. Дополнительно - 1 месяц больничного
void event_injury(Person& p, int year, int month)
{
    if (!p.alive) {
        return;
    }
    if (!roll_chance(0.005)) {
        return;
    }

    treat(p, year, month, "травма", 40000, 10, 10, 1);
    p.injury_count++;
}

// Больница. Шанс 0.1% в месяц. 2 месяца больничного и
// НЕОБРАТИМОЕ снижение health_max на 10 (до минимума 40)
void event_hospital(Person& p, int year, int month)
{
    if (!p.alive) {
        return;
    }
    if (!roll_chance(0.001)) {
        return;
    }

    treat(p, year, month, "больница", 100000, 20, 20, 2);
    p.hospital_count++;

    p.health_max -= 10;
    if (p.health_max < 40) {
        p.health_max = 40;
    }
}

// Хроническое заболевание. Шанс 0.3% в месяц. Срабатывает только
// один раз за жизнь (guard по has_chronic_disease)
//
// После установления: 3000/мес на лечение, health_max
// НЕОБРАТИМО -5 (до минимума 40), счастье -5
void event_chronic(Person& p, int year, int month)
{
    if (!p.alive || p.has_chronic_disease) {
        return;
    }
    if (!roll_chance(0.003)) {
        return;
    }

    p.has_chronic_disease  = true;
    p.chronic_monthly_cost = 3000;
    p.chronic_count++;

    p.health_max -= 5;
    if (p.health_max < 40) {
        p.health_max = 40;
    }

    person_change_happiness(p, -5);
    event_log.add(stamp(year, month, p.name) +
                  " хроническая болезнь (3000/мес)");
}

// Общий вызов всех болезней. Если человек на больничном - прорпуск
void event_illness(Person& p, int year, int month)
{
    if (!p.alive || p.sick_months > 0) {
        return;
    }

    event_cold          (p, year, month);
    event_flu           (p, year, month);
    event_food_poisoning(p, year, month);
    event_injury        (p, year, month);
    event_chronic       (p, year, month);
    event_hospital      (p, year, month);
}

// ============================================================
// События: настроение
// ============================================================

// Депрессия. Начинается, когда happiness < 20. Пока она идёт,
// каждый месяц списывается 15000 на терапию:
//   - если после списания cash >= 0 — терапия «помогла», +5 happiness
//   - если cash < 0 — не помогла, -5 happiness
// Заканчивается, когда happiness > 40. Разрыв 20 очков между
// входом и выходом — гистерезис: не дёргаемся туда-обратно,
// когда счастье колеблется около порога
void event_depression(Person& p, int year, int month)
{
    if (!p.alive) {
        return;
    }

    // Вход в депрессию
    if (!p.depressed && p.happiness < 20) {
        p.depressed        = true;
        p.depressed_months = 0;
        event_log.add(stamp(year, month, p.name) + " ДЕПРЕССИЯ началась");
    }
    if (!p.depressed) {
        return;
    }

    p.depressed_months++;

    // Расходы на терапию списываются ВСЕГДА, даже если денег нет
    RUB cost = 15000;
    p.cash                 -= cost;
    p.total_expense        += cost;
    p.total_therapy_spent  += cost;

    // Помогло, если после списания cash остался неотрицательным
    if (p.cash >= 0) {
        person_change_happiness(p, +5);
    } else {
        person_change_happiness(p, -5);
    }

    // Выход из депрессии
    if (p.happiness > 40) {
        p.depressed = false;
        event_log.add(stamp(year, month, p.name) + " вышел из депрессии");
    }
}

// Пассивное «выздоровление»: каждый месяц по чуть-чуть
// восстанавливаем здоровье и счастье до максимума
// Вызывается последним в process_all_events — так он частично
// компенсирует урон от событий выше
void event_recovery(Person& p, int year, int month)
{
    (void)year;
    (void)month;

    if (!p.alive) {
        return;
    }

    if (p.health    < p.health_max) person_change_health   (p, +2);
    if (p.happiness < 100)          person_change_happiness(p, +2);
}

// Пассивное изменение настроения от «качества жизни»
// Считается каждый месяц:
//   - работает (не безработный): -1 (рутина утомляет)
//   - есть квартира: +3, иначе: -1
//   - есть хоть один банковский кредит: -2
//   - есть хоть один микрозайм:        -3

void event_life_drain(Person& p, int year, int month)
{
    (void)year;
    (void)month;

    if (!p.alive || p.bankrupt) {
        return;
    }

    if (p.unemployed_months == 0) {
        person_change_happiness(p, -1);
    }

    if (p.has_apartment) {
        person_change_happiness(p, +3);
    } else {
        person_change_happiness(p, -1);
    }

    // Есть ли хоть один непогашенный банковский кредит?
    bool has_loan = false;
    for (int i = 0; i < p.loan_count; ++i) {
        if (p.loan_accs[i] >= 0 &&
            bank_balance(*p.bank, p.loan_accs[i]) > 0) {
            has_loan = true;
            break;
        }
    }
    if (has_loan) {
        person_change_happiness(p, -2);
    }

    // Есть ли хоть один непогашенный микрозайм?
    bool has_mfo = false;
    if (p.mfo) {
        for (int i = 0; i < p.mfo_count; ++i) {
            if (p.mfo_accs[i] >= 0 &&
                bank_balance(*p.mfo, p.mfo_accs[i]) > 0) {
                has_mfo = true;
                break;
            }
        }
    }
    if (has_mfo) {
        person_change_happiness(p, -3);
    }
}

// ============================================================
// События: финансы
// ============================================================

// Веселый отпуск, только в июле, шанс 40%, стоимость 80000
// Логика оплаты:
//   1. Если наличных (p.cash) хватает — платим сразу.
//   2. Если наличных не хватает — пробуем снять недостающее
//      с вклада (person_ensure_cash сама снимет нужную сумму).
//   3. Если после этого денег всё равно не хватает — отпуск
//      отменяется
void event_vacation(Person& p, int year, int month)
{
    // Отпуск бывает только в июле, у живых и не банкротов
    if (!p.alive || p.bankrupt || month != 7) {
        return;
    }

    // Шанс, что человек вообще захочет и сможет пойти в отпуск - 40%
    if (!roll_chance(0.40)) {
        return;
    }

    RUB cost = 80000;

    // Проверяем наличку. Если мало - просим person_ensure_cash
    // перевести недостающее с вклада в наличку
    if (p.cash < cost) {
        person_ensure_cash(p, cost);
    }

    // Если и на вкладе не хватает - сидим дома
    if (p.cash < cost) {
        return;
    }

    // Деньги есть - оплачиваем отпуск.
    p.cash          -= cost;
    p.total_expense += cost;

    // Отдых поднимает настроение.
    person_change_happiness(p, +10);

    event_log.add(stamp(year, month, p.name) + " отпуск: -" +
                  rub_to_string(cost));
}

// Премия 50000. Шанс зависит от счастья:
//   > 70 — 8%
//   40..70 — 5%
//   <= 40 — 0% 
// т.к. премия за качество раюоты, а депрессивные работают плохо 
void event_bonus(Person& p, int year, int month)
{
    if (!p.alive || p.bankrupt) {
        return;
    }

    double chance;
    if (p.happiness > 70) {
        chance = 0.08;
    } else if (p.happiness > 40) {
        chance = 0.05;
    } else {
        chance = 0.00;
    }

    if (!roll_chance(chance)) {
        return;
    }

    RUB amount = 50000;
    p.cash         += amount;
    p.total_income += amount;
    person_change_happiness(p, +2);
    event_log.add(stamp(year, month, p.name) + " премия: +" +
                  rub_to_string(amount));
}

// Налоговый вычет. Раз в год, в апреле
//
// Возврат состоит из двух частей:
//   1. Социальный вычет по лечению:
//      13% от medical_spent_this_year, но не больше 19 500 руб/год
//      (база 150 000 руб/год по НК РФ)
//   2. Имущественный вычет по процентам ипотеки:
//      13% от mortgage_interest_this_year, но суммарно за всё время
//      не больше 390 000 руб (база 3 000 000 руб по НК РФ)
//
// Дополнительно общий возврат ограничивается 13% от годового дохода:
// нельзя вернуть больше, чем заплатил НДФЛ
//
// Счётчики medical_spent_this_year и mortgage_interest_this_year
// обнуляются в конце. mortgage_refund_total — накопительный, на всю жизнь
void event_tax_return(Person& p, int year, int month)
{
    (void)year;

    if (!p.alive || p.bankrupt) {
        return;
    }
    if (month != 4) {
        return;
    }

    // социальный вычет за лечение, с годовым лимитом
    RUB medical_base   = p.medical_spent_this_year;
    RUB medical_refund = static_cast<RUB>(
        static_cast<double>(medical_base) * 0.13);
    if (medical_refund > SOCIAL_REFUND_MAX) {
        medical_refund = SOCIAL_REFUND_MAX;
    }

    // вычет по процентам ипотеки, с общим лимитом
    // Сначала смотрим, сколько еще осталось до поттолка лимита
    RUB mortgage_refund = 0;
    RUB mortgage_room   = MORTGAGE_REFUND_MAX - p.mortgage_refund_total;
    if (mortgage_room > 0) {
        RUB yearly = static_cast<RUB>(
            static_cast<double>(p.mortgage_interest_this_year) * 0.13);
        if (yearly > mortgage_room) {
            yearly = mortgage_room;
        }
        mortgage_refund          = yearly;
        p.mortgage_refund_total += mortgage_refund;
    }

    // Общая сумма и проверка "не больше, чем заплатил НДФЛ"
    RUB refund = medical_refund + mortgage_refund;

    // Верхняя граница: 13% от годового дохода
    double annual_income = static_cast<double>(p.salary + p.salary2) * 12.0;
    RUB max_refund = static_cast<RUB>(annual_income * 0.13);
    if (refund > max_refund) {
        refund = max_refund;
    }

    if (refund > 0) {
        p.cash         += refund;
        p.total_income += refund;
        event_log.add(stamp(year, month, p.name) +
                      " налоговый вычет: +" + rub_to_string(refund));
    }

    // Счётчики обнуляются даже если вычет вышел нулевым
    // Иначе расходы копились бы годами
    p.medical_spent_this_year     = 0;
    p.mortgage_interest_this_year = 0;
}

// ============================================================
// Общая точка входа
// ============================================================

// Вызывает все события в определённом порядке. Порядок важен:
//
//   1. Работа
//   2. Болезни (illness) — снижают health и happiness, тратят cash
//   3. Депрессия (depression) — проверяет итоговое happiness
//      после болезней
//   4. Отпуск/премия (vacation, bonus) — тратят/добавляют cash,
//      зависят от happiness
//   5. Налоговый вычет (tax_return) — раз в год, в апреле
//   6. Пассивный дрейф настроения (life_drain) — зависит от
//      состояния (долги, жильё)
//   7. Восстановление (recovery) — последним, чтобы частично
//      скомпенсировать урон этого месяца
void process_all_events(Person& p, int year, int month)
{
    event_promotion (p, year, month);
    event_job_loss  (p, year, month);
    event_new_job   (p, year, month);

    event_illness   (p, year, month);
    event_depression(p, year, month);

    event_vacation  (p, year, month);
    event_bonus     (p, year, month);
    event_tax_return(p, year, month);

    event_life_drain(p, year, month);
    event_recovery  (p, year, month);
}
