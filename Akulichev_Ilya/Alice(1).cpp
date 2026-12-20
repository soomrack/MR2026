#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

using RUB = long long int;
using USD = long long int;
using BP = long long int; // 100 bp = 1 %

//                        Константы

const int MIN_SIMULATION_MONTHS = 120;   // минимум 10 лет по ТЗ
const int MAX_SIMULATION_MONTHS = 600;   // защита от вечного цикла
const unsigned int SIMULATION_SEED = 20260901u; // уникальный сид

//                          Налоги


struct TaxBracket
{
    RUB upper; // верхняя граница годового дохода
    BP rate;   // ставка в базисных пунктах
};

const TaxBracket NDFL_SCALE[] = {
    {2'400'000, 1300},
    {5'000'000, 1500},
    {20'000'000, 1800},
    {50'000'000, 2000},
    {LLONG_MAX, 2200},
};

const int UNIFIED_BASE_YEAR = 2027; // Новое постанавление в 2027 году, проценты по вкладам добавляются к зп и тоже налоги платить должен!)
const RUB DEPOSIT_EXEMPT_INCOME = 160'000; //Льготный доход по вкладам, который не облагается налогом
const BP BANK_WITHHOLDING_RATE = 1300; // 13% на доход по вкладам, который превышает льготный доход
const RUB SOCIAL_DEDUCTION_LIMIT = 150'000; //Короче, если ты потратил на лечение или обучение больше 150к, то налоговая тебе вернет 13% от этой суммы, но не больше, то есть 19500
const RUB PURCHASE_DEDUCTION_LIMIT = 2'000'000; // Короче, сколько бы квартир ты не купил, налоговая за раз вернёт 260 000, и если ты купишь много квартир, то больше 2 000 000 тебе не вернут
const RUB INTEREST_DEDUCTION_LIMIT = 3'000'000; // Тоже самое, только можно тратить только на проценты банку...

const int DECLARATION_MONTH = 7;   // Месяц уплаты налогов
const int TAX_NOTICE_MONTH = 11;   // Уведомление о повышении цен
const int PRICE_INDEX_MONTH = 9;   // Индексация цен

//                       Инфляция

// Инфляция индивидуальная для каждой категории расходов.
// Значения в базисных пунктах: 1000 bp = 10 % в год.
struct Inflation
{
    BP food;           // еда
    BP utilities;      // коммуналка
    BP pet;            // питомец
    BP car;            // машина (бензин, ремонт)
    BP medicine;       // медицина
    BP rent;           // аренда жилья
    BP rental_income;  // доход от сдачи квартиры
    BP salary;         // зарплаты
    BP tax;            // налоги на имущество
    BP clothes;        // одежда
    BP home_repair;    // ремонт квартиры
    BP communication;  // связь
    BP leisure;        // развлечения
    BP insurance;      // страховки
    BP education;      // образование
    BP household;      // бытовые товары
    BP flat;           // цена самой квартиры
};

//                      Машина

struct Car
{
    RUB repair;             // мелкий ремонт в месяц
    RUB fuel;               // бензин в месяц
    RUB service;            // ТО
    RUB credit;             // остаток автокредита
    RUB credit_payment;     // платёж по автокредиту
    BP credit_rate_bp;      // ставка автокредита
    int credit_months;      // месяцев осталось
    RUB value;              // текущая цена машины
    RUB replacement_price;  // цена новой машины
    RUB total_costs;        // всего потрачено на машину
    RUB interest_paid;      // процентов по автокредиту
    int age_months;         // возраст машины в месяцах
    int unavailable_months; // в ремонте (таймер)
    int accidents;          // всего ДТП
    int replacements;       // всего замен машины
};

//                      Налоги

// Всё, что накоплено для налогов за один календарный год.
struct TaxYear
{
    int year;
    RUB salary;            // зарплатный доход
    RUB other_income;      // аренда и подработка
    RUB deposit_income;    // проценты по вкладам
    RUB salary_withheld;   // удержанный работодателем НДФЛ
    RUB bank_withheld;     // удержанный банком НДФЛ
    RUB medical;           // расходы на медицину (соц. вычет)
    RUB education;         // расходы на обучение (соц. вычет)
    RUB sport;             // расходы на спорт (соц. вычет)
    RUB mortgage_interest; // проценты ипотеки (имуществ. вычет)
};

// Остатки имущественных вычетов, которые переходят из года в год.
struct Deductions // Структура вычетов
{
    RUB purchase_left;  // Остаток за покупку
    RUB interest_left;  // Остаток по процентам
    RUB interest_carry; // Накопленные проценты
};

struct TaxResult // Результат налогов
{
    RUB social_used; // Использовано соцвычетов
    RUB purchase_used; // Использовано за покупку
    RUB interest_used; // Использовано по процентам
    RUB declaration_balance; // Баланс декларации
    RUB notice_balance; // Налог по вкладам
};

struct Tax // Налоги
{
    RUB car_tax; // Налог на машину
    RUB home_tax; // Налог на жилье
    RUB rental_home_tax; // Налог на аренду
    RUB land_tax; // Налог на землю
    TaxYear current; // Текущий год
    TaxYear previous; // Прошлый год
    Deductions deductions; // Доступные вычеты
    bool declaration_pending; // Декларация ожидает
    bool notice_pending; // Уведомление ожидает
    RUB notice_amount; // Сумма уведомления
    int notice_year; // Год уведомления
    RUB withheld_by_employer; // Удержано работодателем
    RUB withheld_by_bank; // Удержано банком
    RUB paid_by_declaration; // Оплачено декларацией
    RUB paid_by_notice; // Оплачено уведомлением
    RUB paid_property_tax; // Оплачен имущественный налог
    RUB refund_received; // Получен возврат
    RUB social_used_total; // Всего соцвычетов
    RUB purchase_used_total; // Всего за покупку
    RUB interest_used_total; // Всего по процентам
};

//                     Семья и питомец
struct Family // Семья и питомец
{
    RUB food; // Еда семьи
    RUB dog; // Расходы на собаку
    RUB new_dog; // Новая собака
    RUB clothes; // Одежда
    int dog_life_months; // Срок жизни собаки
    int dog_age_months; // Возраст собаки
    RUB household; // Бытовые товары
    RUB family_support; // Помощь семье
    RUB gifts; // Подарки
    RUB dog_supplies; // Товары для собаки
    RUB dog_checkup; // Осмотр собаки
    RUB food_spent; // Потрачено на еду
    RUB dog_spent; // Потрачено на собаку
    RUB family_spent; // Потрачено на семью
};

//                        Здоровье
struct Medicine // Здоровье
{
    RUB remedy; // Лекарства
    RUB teeth; // Зубы
    RUB disease; // Болезни
    RUB sport; // Спорт
    RUB checkup; // Обследование
    RUB glasses; // Очки
    RUB spent; // Всего потрачено
    int sick_days; // Дни болезни
    int illnesses; // Количество болезней
    int sick_months; // Месяцы болезни
    bool serious_illness; // Тяжелая болезнь
};

//                        Жильё
struct Home // Жильё
{
    RUB utilities; // Коммунальные услуги
    RUB repair; // Ремонт
    RUB mortgage; // Ипотека
    RUB rent; // Аренда жилья
    RUB rental; // Расходы на сдачу
    RUB mortgage_payment; // Платеж по ипотеке
    BP mortgage_rate_bp; // Ставка ипотеки
    int mortgage_months; // Срок ипотеки
    RUB flat_value; // Стоимость квартиры
    RUB rental_flat_value; // Стоимость сдаваемой квартиры
    RUB land_value; // Стоимость земли
    RUB rental_repair_budget; // Бюджет ремонта аренды
    RUB tenant_search_cost; // Поиск арендатора
    RUB rental_received; // Получено за аренду
    RUB rental_spent; // Потрачено на аренду
    RUB mortgage_interest_paid; // Оплачено процентов ипотеки
    int vacant_months; // Месяцы простоя
    int vacant_total; // Всего месяцев простоя
    int tenant_changes; // Смены арендаторов
    bool new_tenant; // Новый арендатор
    bool refinanced; // Была рефинансировка
};

//                         Банк
struct Bank // Банк
{
    RUB account_RUB; // Рублевый счет
    USD account_USD; // Долларовый счет
    RUB check; // Долг по карте
    RUB credit; // Потребительский кредит
    RUB credit_payment; // Платеж по кредиту
    BP credit_rate_bp; // Ставка кредита
    int credit_months; // Срок кредита
    BP deposit_rate_bp; // Ставка вклада
    BP usd_deposit_rate_bp; // Ставка вклада USD
    BP card_rate_bp; // Ставка по карте
    RUB usd_rate; // Курс доллара
    RUB consumer_interest_paid; // Оплачено процентов
    RUB interest_received; // Получено процентов
    RUB usd_interest_remainder; // Остаток процентов USD
};

//                     Личные доходы
struct Person // Личные доходы
{
    RUB cash; // Наличные деньги
    RUB salary; // Зарплата до НДФЛ
    RUB rental_income; // Доход от аренды
};

//                        Работа
struct Work // Работа
{
    RUB side_income; // Подработка доход
    RUB side_cost; // Подработка расходы
    RUB commute; // Проезд до работы
    RUB lunch; // Обеды
    RUB course; // Курсы
    RUB equipment; // Оборудование
    RUB unemployment_benefit; // Пособие по безработице
    RUB side_received; // Получено за подработку
    RUB spent; // Всего потрачено
    int unemployed_months; // Месяцы безработицы
    int months_without_work; // Месяцы без работы
    int job_losses; // Потери работы
    int side_jobs; // Количество подработок
    int course_month; // Месяц курса
    int equipment_age; // Возраст оборудования
    bool employed; // Трудоустроен
    bool side_job_this_month; // Подработка в этом месяце
};

//                        Отдых
struct Leisure // Отдых
{
    RUB entertainment; // Развлечения
    RUB hobby; // Хобби
    RUB books; // Книги
    RUB travel_budget; // Бюджет на поездки
    RUB weekend_trip; // Поездка на выходные
    RUB holiday_budget; // Бюджет на отпуск
    RUB spent; // Всего потрачено
    int vacation_month; // Месяц отпуска
    int vacations; // Количество отпусков
    int trips; // Количество поездок
    bool vacation_this_month; // Отпуск в этом месяце
};

//                     Связь и техника
struct Communication // Связь и техника
{
    RUB mobile; // Мобильная связь
    RUB internet; // Интернет
    RUB subscriptions; // Подписки
    RUB phone_price; // Цена телефона
    RUB computer_price; // Цена компьютера
    RUB spent; // Всего потрачено
    int phone_age; // Возраст телефона
    int computer_age; // Возраст компьютера
};

//                      Страховки
struct Insurance // Страховки
{
    RUB car_policy; // Страховка машины
    RUB home_policy; // Страховка жилья
    RUB travel_policy; // Страховка путешествий
    RUB car_deductible; // Франшиза машины
    RUB home_deductible; // Франшиза жилья
    RUB paid; // Всего оплачено
    RUB compensation; // Получена компенсация
    int car_cases; // Случаи по машине
    int home_cases; // Случаи по жилью
    bool car_active; // Страховка машины активна
    bool home_active; // Страховка жилья активна
};

//                    События жизни
struct LifeEvents // События жизни
{
    RUB birthday; // День рождения
    RUB family_visit; // Визит семьи
    RUB celebration; // Празднование
    RUB documents; // Документы
    RUB lost_items; // Потерянные вещи
    RUB spent; // Всего потрачено
    int celebrations; // Количество праздников
    int lost_items_count; // Количество потерь
};

//                         Бюджет
struct Budget // Бюджет
{
    RUB initial_capital; // Начальный капитал
    RUB month_income_before; // Доход до вычетов
    RUB month_outflow_before; // Расход до вычетов
    RUB year_income_before; // Годовой доход до вычетов
    RUB year_outflow_before; // Годовой расход до вычетов
    RUB loan_payments; // Платежи по кредитам
    RUB loan_principal; // Тело кредита
    RUB prepayments; // Досрочные погашения
    RUB card_payments; // Платежи по карте
    RUB card_interest; // Проценты по карте
    RUB refinance_fees; // Комиссии рефинансирования
    RUB savings_used; // Использованные сбережения
    RUB largest_month_outflow; // Максимальный месячный расход
    RUB lowest_savings; // Минимальные сбережения
    RUB highest_debt; // Максимальный долг
    int months; // Количество месяцев
    int deficit_months; // Месяцы дефицита
    int debt_free_month; // Месяц без долгов
    int mortgage_closed_month; // Месяц закрытия ипотеки
    bool limit_reached; // Лимит достигнут
};

// Полное состояние человека, включая все расходы, доходы, налоги и имущество.
struct PersonState // Полное состояние
{
    const char *name; // Имя человека
    bool takes_mortgage; // Выбрана ипотека
    Car car; // Данные автомобиля
    Tax taxes; // Данные налогов
    Family family; // Данные семьи
    Medicine meds; // Данные здоровья
    Home home; // Данные жилья
    Bank bank; // Данные банка
    Person person; // Личные доходы
    Work work; // Данные работы
    Leisure leisure; // Данные отдыха
    Communication communication; // Данные связи
    Insurance insurance; // Данные страховок
    LifeEvents events; // События жизни
    Budget budget; // Данные бюджета
    RUB total_income; // Общий доход
    RUB total_outflow; // Общий расход
    RUB total_interest; // Общие проценты
};

//                          Общее состояние модели

int cur_year = 2026;
int cur_month = 9;

Inflation infl;
PersonState alice;
PersonState bob;

//                                 Прототипы

void person_extra_init(PersonState &ps);//для начальных значений
RUB person_debts(PersonState &ps); // для подсчета долгов
RUB person_net_worth(PersonState &ps); // для подсчёта чистого капитала
RUB loan_payment(RUB balance, BP rate_bp, int months); // для размера ежемесячного платежа по кредиту
void add_income(PersonState &ps, RUB sum);// для добавления дохода
void add_outflow(PersonState &ps, RUB sum);// для добавления расхода

//                         Вспомогательные функции

RUB min_rub(RUB a, RUB b)
{
    return a < b ? a : b;
}

RUB max_rub(RUB a, RUB b)
{
    return a > b ? a : b;
}

int rand_range(int lo, int hi)
{
    if (hi <= lo)
    {
        return lo;
    }
    return lo + rand() % (hi - lo + 1);
}

bool chance(int percent)
{
    return rand() % 100 < percent;
}

// Процент от суммы с округлением до целого рубля.
RUB percent_of(RUB value, BP rate_bp)
{
    return (value * rate_bp + 5000) / 10000;
}

RUB inflate_year(RUB value, BP yearly_bp)
{
    if (value <= 0)
    {
        return value;
    }
    return value + percent_of(value, yearly_bp);
}

// увеличение переменной на процент инфляции

void index_value(RUB &value, BP yearly_bp)
{
    value = inflate_year(value, yearly_bp);
}

//                       Доходы и рассходы

void add_income(PersonState &ps, RUB sum)
{
    ps.person.cash += sum;
    ps.total_income += sum;
}

void add_outflow(PersonState &ps, RUB sum)
{
    ps.person.cash -= sum;
    ps.total_outflow += sum;
}

//                        Рассчёт НДФЛ

// Каждая ставка применяется только к своей части дохода.
RUB ndfl_by_scale(RUB base)
{
    RUB lower = 0;
    RUB sum = 0;
    for (const TaxBracket &bracket : NDFL_SCALE)
    {
        if (base <= lower)
        {
            break;
        }
        RUB part = min_rub(base, bracket.upper) - lower;
        sum += part * bracket.rate;
        lower = bracket.upper;
    }
    return (sum + 5000) / 10000;
}

// До 2027 года проценты по вкладам считались отдельно: 13 и 15 %.
RUB old_deposit_tax(RUB base)
{
    if (base <= 0)
    {
        return 0;
    }
    RUB first = min_rub(base, 2'400'000);
    RUB rest = base - first;
    return (first * 1300 + rest * 1500 + 5000) / 10000;
}

// Считает налог за год и уменьшает переданные остатки вычетов.
TaxResult calculate_year_tax(const TaxYear &year, Deductions &left)
{
    TaxResult result = {};
    RUB main_income = year.salary + year.other_income;
    RUB deposit_base = max_rub(year.deposit_income - DEPOSIT_EXEMPT_INCOME, 0);
    bool unified = year.year >= UNIFIED_BASE_YEAR;
    RUB available = main_income + (unified ? deposit_base : 0);

    // Социальный вычет: общий лимит, на следующий год не переносится.
    RUB social = year.medical + year.education + year.sport;
    social = min_rub(social, SOCIAL_DEDUCTION_LIMIT);
    result.social_used = min_rub(social, available);
    available -= result.social_used;

    // Имущественные вычеты: неиспользованный остаток сохраняется.
    result.purchase_used = min_rub(left.purchase_left, available); // Берем остаток лимита или весь доступный доход (что меньше)
    available -= result.purchase_used; // Снова уменьшаем "доступный доход"
    left.purchase_left -= result.purchase_used; // Уменьшаем сам остаток лимита на будущее!

    left.interest_carry += year.mortgage_interest; // Добавляем новые проценты, уплаченные банку в этом году, в "копилку"
    RUB interest = min_rub(left.interest_carry, left.interest_left); // Смотрим, сколько из этой копилки еще влезает в гос. лимит (3 млн)
    result.interest_used = min_rub(interest, available); // Применяем к текущему доходу
    left.interest_carry -= result.interest_used; // Убираем использованное из копилки
    left.interest_left -= result.interest_used; // Убираем использованное из гос. лимита

    RUB deduction = result.social_used + result.purchase_used + result.interest_used; // Сумма всех примененных вычетов
    deduction += result.interest_used;
    RUB main_after = max_rub(main_income - deduction, 0); // Доход после вычетов (не может быть меньше 0)
    RUB main_tax = ndfl_by_scale(main_after); // Считаем налог по прогрессивной шкале (та функция, что мы разбирали)
    result.declaration_balance = main_tax - year.salary_withheld; // Разница: сколько должен минус сколько уже удержал работодатель

    if (unified)
    {
        RUB unused = deduction - (main_income - main_after); // Сколько вычетов "не влезло" в зарплату
        RUB deposit_after = max_rub(deposit_base - unused, 0); // Эти свободные вычеты можно применить к вкладу!
        RUB full_tax = ndfl_by_scale(main_after + deposit_after); // Считаем общий налог с зарплаты И вклада вместе
        result.notice_balance = full_tax - main_tax - year.bank_withheld; // Вычисляем, сколько еще надо доплатить с вкладов
    }
    else
    {
        result.notice_balance = old_deposit_tax(deposit_base);
    }
    return result;
}

// Положительная сумма - платим, отрицательная - получаем возврат.
void settle_tax(PersonState &ps, RUB balance, RUB &paid_total)
{
    if (balance > 0)
    {
        add_outflow(ps, balance);
        paid_total += balance;
    }
    else if (balance < 0)
    {
        add_income(ps, -balance);
        ps.taxes.refund_received += -balance;
    }
}

// Работодатель считает НДФЛ нарастающим итогом с начала года.
void add_salary_income(PersonState &ps, RUB sum)
{
    add_income(ps, sum);
    TaxYear &year = ps.taxes.current;
    year.salary += sum;
    RUB tax = ndfl_by_scale(year.salary) - year.salary_withheld;
    year.salary_withheld += tax;
    ps.taxes.withheld_by_employer += tax;
    add_outflow(ps, tax);
}

// С этих доходов человек платит сам после подачи декларации.
void add_side_income(PersonState &ps, RUB sum)
{
    add_income(ps, sum);
    ps.taxes.current.other_income += sum;
}

void add_rental_income(PersonState &ps, RUB sum)
{
    add_income(ps, sum);
    ps.taxes.current.other_income += sum;
}

// С 2027 года банк удерживает 13 % с процентов выше лимита.
void record_deposit_interest(PersonState &ps, RUB sum)
{
    TaxYear &year = ps.taxes.current;
    year.deposit_income += sum;
    if (year.year < UNIFIED_BASE_YEAR)
    {
        return;
    }
    RUB base = max_rub(year.deposit_income - DEPOSIT_EXEMPT_INCOME, 0);
    RUB tax = percent_of(base, BANK_WITHHOLDING_RATE) - year.bank_withheld;
    if (tax <= 0)
    {
        return;
    }
    year.bank_withheld += tax;
    ps.taxes.withheld_by_bank += tax;
    add_outflow(ps, tax);
}

void person_tax_new_year(PersonState &ps)
{
    if (cur_month != 1)
    {
        return;
    }
    ps.taxes.previous = ps.taxes.current;
    ps.taxes.current = {};
    ps.taxes.current.year = cur_year;
    ps.taxes.declaration_pending = true;
}

void person_tax_declaration(PersonState &ps)
{
    if (cur_month != DECLARATION_MONTH or not ps.taxes.declaration_pending)
    {
        return;
    }
    const TaxYear &year = ps.taxes.previous;
    TaxResult result = calculate_year_tax(year, ps.taxes.deductions);
    settle_tax(ps, result.declaration_balance, ps.taxes.paid_by_declaration);
    ps.taxes.social_used_total += result.social_used;
    ps.taxes.purchase_used_total += result.purchase_used;
    ps.taxes.interest_used_total += result.interest_used;
    ps.taxes.notice_amount = result.notice_balance;
    ps.taxes.notice_year = year.year;
    ps.taxes.notice_pending = true;
    ps.taxes.declaration_pending = false;

    RUB deduction = result.social_used + result.purchase_used;
    deduction += result.interest_used;
    printf("  [%s] 3-НДФЛ за %d: доход %lld, вычеты %lld, %s %lld RUB\n",
           ps.name, year.year, year.salary + year.other_income, deduction,
           result.declaration_balance >= 0 ? "доплата" : "возврат",
           llabs(result.declaration_balance));
}

void person_tax_notice(PersonState &ps)
{
    if (cur_month != TAX_NOTICE_MONTH or not ps.taxes.notice_pending)
    {
        return;
    }
    settle_tax(ps, ps.taxes.notice_amount, ps.taxes.paid_by_notice);
    if (ps.taxes.notice_amount != 0)
    {
        printf("  [%s] Налог по вкладам за %d: %lld RUB\n",
               ps.name, ps.taxes.notice_year, ps.taxes.notice_amount);
    }
    ps.taxes.notice_pending = false;
    ps.taxes.notice_amount = 0;
}

// Налоги, которые уже возникли, но срок расчёта ещё не наступил.
RUB person_outstanding_tax(PersonState &ps)
{
    Deductions left = ps.taxes.deductions;
    RUB total = 0;
    if (ps.taxes.notice_pending)
    {
        total += ps.taxes.notice_amount;
    }
    if (ps.taxes.declaration_pending)
    {
        TaxResult previous = calculate_year_tax(ps.taxes.previous, left);
        total += previous.declaration_balance + previous.notice_balance;
    }
    TaxResult current = calculate_year_tax(ps.taxes.current, left);
    total += current.declaration_balance + current.notice_balance;
    return total;
}

// Имущественные налоги платим в ноябре за прошлый год.
void person_property_tax(PersonState &ps)
{
    if (cur_month != TAX_NOTICE_MONTH)
    {
        return;
    }
    RUB sum = ps.taxes.car_tax + ps.taxes.home_tax;
    sum += ps.taxes.rental_home_tax + ps.taxes.land_tax;
    add_outflow(ps, sum);
    ps.taxes.paid_property_tax += sum;
}

//                           Старт

void person_init(PersonState &ps, const char *name, bool takes_mortgage)
{
    ps = {};
    ps.name = name;
    ps.takes_mortgage = takes_mortgage;

    cur_year = 2026;
    cur_month = 9;
    ps.total_income = 0;
    ps.total_outflow = 0;
    ps.total_interest = 0;

    // Машина у обоих одинаковая.
    ps.car.repair = 800;
    ps.car.fuel = 5000;
    ps.car.service = 6000;
    ps.car.credit = 400'000;
    ps.car.credit_rate_bp = 1200;
    ps.car.credit_months = 60;
    ps.car.value = 650'000;
    ps.car.replacement_price = 900'000;
    ps.car.age_months = 36;

    // Налоги на имущество: у Боба нет своей квартиры -> меньше.
    ps.taxes.car_tax = 6000;
    if (takes_mortgage)
    {
        ps.taxes.home_tax = 6000;
        ps.taxes.land_tax = 1500;
        ps.taxes.deductions.purchase_left = PURCHASE_DEDUCTION_LIMIT;
        ps.taxes.deductions.interest_left = INTEREST_DEDUCTION_LIMIT;
    }
    else
    {
        ps.taxes.home_tax = 0;
        ps.taxes.land_tax = 0;
    }
    ps.taxes.current.year = cur_year;

    // Семья: у обоих одинаковые базовые расходы.
    ps.family.food = 15000;
    ps.family.dog = 3500;
    ps.family.clothes = 1200;
    ps.family.dog_life_months = 96;
    ps.family.dog_age_months = 24;
    ps.family.household = 1200;
    ps.family.family_support = 1000;
    ps.family.gifts = 3000;
    ps.family.dog_supplies = 1500;
    ps.family.dog_checkup = 2500;

    ps.meds.remedy = 1000;
    ps.meds.teeth = 4000;
    ps.meds.disease = 800;
    ps.meds.sport = 1500;
    ps.meds.checkup = 5000;
    ps.meds.glasses = 6000;

    // Жильё: ключевое различие стратегий.
    ps.home.utilities = takes_mortgage ? 6000 : 4000;
    ps.home.repair = takes_mortgage ? 1000 : 0; // арендатор не ремонтирует
    if (takes_mortgage)
    {
        ps.home.mortgage = 2'000'000;
        ps.home.mortgage_rate_bp = 800;
        ps.home.mortgage_months = 120;
        ps.home.flat_value = 2'300'000;
        ps.home.rent = 0;
    }
    else
    {
        ps.home.mortgage = 0;
        ps.home.mortgage_months = 0;
        ps.home.rent = 18000;     // аренда
        ps.home.flat_value = 0;
    }
    ps.home.rental = 1000;
    ps.home.rental_flat_value = 1800000;
    ps.home.land_value = takes_mortgage ? 200000 : 0;
    ps.home.rental_repair_budget = 30000;
    ps.home.tenant_search_cost = 5000;
    ps.taxes.rental_home_tax = takes_mortgage ? 4000 : 0;

    // Банк: Боб не тратит первоначальный взнос — он лежит на вкладе.
    ps.bank.account_RUB = takes_mortgage ? 300'000 : 900'000;
    ps.bank.account_USD = 2000;
    ps.bank.credit = 100'000;
    ps.bank.credit_rate_bp = 2000;
    ps.bank.credit_months = 36;
    ps.bank.deposit_rate_bp = 700;
    ps.bank.usd_deposit_rate_bp = 200;
    ps.bank.card_rate_bp = 3000;
    ps.bank.usd_rate = 90;

    ps.person.cash = 20'000;
    ps.person.salary = 80'000;
    ps.person.rental_income = takes_mortgage ? 20'000 : 0;

    person_extra_init(ps);
}

void person_extra_init(PersonState &ps)
{
    ps.work = {};
    ps.leisure = {};
    ps.communication = {};
    ps.insurance = {};
    ps.events = {};
    ps.budget = {};

    // Инфляция одинаковая для обоих.
    infl.food = 1000;
    infl.utilities = 1200;
    infl.pet = 900;
    infl.car = 1100;
    infl.medicine = 1300;
    infl.rent = 800;
    infl.rental_income = 700;
    infl.salary = 600;
    infl.tax = 700;
    infl.clothes = 850;
    infl.home_repair = 950;
    infl.communication = 600;
    infl.leisure = 800;
    infl.insurance = 700;
    infl.education = 900;
    infl.household = 800;
    infl.flat = 500;

    ps.work.side_income = 7000;
    ps.work.side_cost = 800;
    ps.work.commute = 2000;
    ps.work.lunch = 1500;
    ps.work.course = 12000;
    ps.work.equipment = 10000;
    ps.work.unemployment_benefit = 8000;
    ps.work.course_month = 2;
    ps.work.employed = true;

    ps.leisure.entertainment = 1000;
    ps.leisure.hobby = 800;
    ps.leisure.books = 400;
    ps.leisure.travel_budget = 45000;
    ps.leisure.weekend_trip = 4000;
    ps.leisure.holiday_budget = 5000;
    ps.leisure.vacation_month = 7;

    ps.communication.mobile = 500;
    ps.communication.internet = 700;
    ps.communication.subscriptions = 400;
    ps.communication.phone_price = 25000;
    ps.communication.computer_price = 55000;
    ps.communication.phone_age = 12;
    ps.communication.computer_age = 24;

    ps.insurance.car_policy = 12000;
    ps.insurance.home_policy = ps.takes_mortgage ? 5000 : 0;
    ps.insurance.travel_policy = 1500;
    ps.insurance.car_deductible = 5000;
    ps.insurance.home_deductible = 10000;
    ps.insurance.car_active = true;
    ps.insurance.home_active = ps.takes_mortgage;

    ps.events.birthday = 4000;
    ps.events.family_visit = 3000;
    ps.events.celebration = 12000;
    ps.events.documents = 2000;
    ps.events.lost_items = 3000;

    ps.budget.debt_free_month = -1;
    ps.budget.mortgage_closed_month = -1;
    ps.budget.initial_capital = person_net_worth(ps);
    ps.budget.lowest_savings = ps.bank.account_RUB;
    ps.budget.highest_debt = person_debts(ps);

    ps.home.mortgage_payment = loan_payment(
        ps.home.mortgage, ps.home.mortgage_rate_bp, ps.home.mortgage_months);
    ps.car.credit_payment = loan_payment(
        ps.car.credit, ps.car.credit_rate_bp, ps.car.credit_months);
    ps.bank.credit_payment = loan_payment(
        ps.bank.credit, ps.bank.credit_rate_bp, ps.bank.credit_months);
}

//                         Доходы

void person_salary(PersonState &ps)
{
    if (not ps.work.employed)
    {
        // Пособие по безработице НДФЛ не облагается.
        add_income(ps, ps.work.unemployment_benefit);
        ++ps.work.months_without_work;
        return;
    }
    RUB salary = ps.person.salary;
    RUB sick_reduction = salary * ps.meds.sick_days / 30 * 20 / 100;
    salary -= sick_reduction;
    add_salary_income(ps, salary);
    if (cur_month == 3 or cur_month == 6 or cur_month == 9 or cur_month == 12)
    {
        if (chance(60))
        {
            RUB bonus = rand_range(10'000, 40'000);
            add_salary_income(ps, bonus);
        }
    }
    if (cur_month == 12 and chance(70))
    {
        add_salary_income(ps, ps.person.salary / 2);
    }
}

void person_side_job(PersonState &ps)
{
    if (ps.meds.sick_days > 7 or cur_month == ps.leisure.vacation_month)
    {
        return;
    }
    int probability = ps.work.employed ? 55 : 75;
    if (not chance(probability))
    {
        return;
    }
    RUB income = ps.work.side_income;
    income = income * rand_range(70, 130) / 100;
    add_side_income(ps, income);
    ps.work.side_received += income;
    ps.work.side_job_this_month = true;
    ++ps.work.side_jobs;
}

void person_rental_income(PersonState &ps)
{
    // Арендный доход только у Алисы (у Боба нет сдаваемой квартиры).
    if (not ps.takes_mortgage)
    {
        return;
    }
    if (ps.home.vacant_months > 0)
    {
        ++ps.home.vacant_total;
        return;
    }
    add_rental_income(ps, ps.person.rental_income);
    ps.home.rental_received += ps.person.rental_income;
}

void person_bank_income(PersonState &ps)
{
    RUB rub_interest =
        ps.bank.account_RUB * ps.bank.deposit_rate_bp / 120000;
    ps.bank.account_RUB += rub_interest;
    ps.total_income += rub_interest;

    RUB usd_numerator = ps.bank.account_USD * ps.bank.usd_deposit_rate_bp;
    usd_numerator += ps.bank.usd_interest_remainder;
    USD usd_interest = usd_numerator / 120000;
    ps.bank.usd_interest_remainder = usd_numerator % 120000;
    ps.bank.account_USD += usd_interest;
    RUB usd_in_rub = usd_interest * ps.bank.usd_rate;
    ps.total_income += usd_in_rub;

    ps.bank.interest_received += rub_interest + usd_in_rub;
    record_deposit_interest(ps, rub_interest + usd_in_rub);
}

// Надо отдавать кредиты

void person_check_interest(PersonState &ps)
{
    if (ps.bank.check <= 0)
    {
        return;
    }
    RUB interest = ps.bank.check * ps.bank.card_rate_bp / 120000;
    ps.bank.check += interest;
    ps.total_interest += interest;
    ps.budget.card_interest += interest;
}

void person_check_payment(PersonState &ps)
{
    if (ps.person.cash < 0)
    {
        ps.bank.check += -ps.person.cash;
        ps.person.cash = 0;
    }
    if (ps.bank.check <= 0)
    {
        return;
    }
    RUB min_pay = ps.bank.check * 5 / 100;
    if (min_pay < 1000)
    {
        min_pay = 1000;
    }
    if (min_pay > ps.bank.check)
    {
        min_pay = ps.bank.check;
    }
    if (ps.person.cash >= min_pay)
    {
        ps.person.cash -= min_pay;
        ps.bank.check -= min_pay;
        ps.budget.card_payments += min_pay;
    }
    else
    {
        ps.budget.card_payments += ps.person.cash;
        ps.bank.check -= ps.person.cash;
        ps.person.cash = 0;
    }
}

// Возвращает уплаченные проценты.
RUB pay_loan(PersonState &ps, RUB &balance, RUB payment, BP rate_bp, int &months)
{
    if (balance <= 0)
    {
        balance = 0;
        months = 0;
        return 0;
    }
    RUB interest = balance * rate_bp / 120000;
    RUB total_due = balance + interest;
    RUB due = payment;
    if (months <= 1 or due <= interest)
    {
        due = total_due;
    }
    if (due > total_due)
    {
        due = total_due;
    }
    add_outflow(ps, due);
    ps.budget.loan_payments += due;
    ps.budget.loan_principal += due - interest;
    balance = total_due - due;
    ps.total_interest += interest;
    if (balance <= 0)
    {
        balance = 0;
        months = 0;
    }
    else if (months > 0)
    {
        --months;
    }
    return interest;
}

void person_mortgage(PersonState &ps)
{
    if (not ps.takes_mortgage)
    {
        return;
    }
    RUB interest = pay_loan(
        ps, ps.home.mortgage, ps.home.mortgage_payment,
        ps.home.mortgage_rate_bp, ps.home.mortgage_months);
    ps.home.mortgage_interest_paid += interest;
    ps.taxes.current.mortgage_interest += interest;
}

void person_car_credit(PersonState &ps)
{
    ps.car.interest_paid += pay_loan(
        ps, ps.car.credit, ps.car.credit_payment,
        ps.car.credit_rate_bp, ps.car.credit_months);
}

void person_consumer_credit(PersonState &ps)
{
    ps.bank.consumer_interest_paid += pay_loan(
        ps, ps.bank.credit, ps.bank.credit_payment,
        ps.bank.credit_rate_bp, ps.bank.credit_months);
}

RUB loan_payment(RUB balance, BP rate_bp, int months)
{
    if (balance <= 0)
    {
        return 0;
    }
    if (months <= 0)
    {
        return balance;
    }
    if (rate_bp <= 0)
    {
        return balance / months + (balance % months != 0);
    }
    long double rate = static_cast<long double>(rate_bp) / 120000.0L;
    long double growth = 1.0L;
    for (int i = 0; i < months; ++i)
    {
        growth *= 1.0L + rate;
    }
    long double calculated = balance * rate * growth / (growth - 1.0L);
    RUB payment = static_cast<RUB>(calculated);
    if (static_cast<long double>(payment) < calculated)
    {
        ++payment;
    }
    return payment;
}

// Еда, семья, собака

void person_food(PersonState &ps)
{
    RUB sum = ps.family.food;
    if (chance(40))
    {
        sum += rand_range(500, 2500);
    }
    if (chance(8))
    {
        sum += rand_range(2000, 6000);
    }
    add_outflow(ps, sum);
    ps.family.food_spent += sum;
}

void person_food_habits(PersonState &ps)
{
    RUB extra = 0;
    if (cur_month <= 3 or cur_month >= 11)
    {
        extra += ps.family.food / 20;
    }
    if (ps.meds.sick_days > 0)
    {
        extra += ps.family.food / 30;
    }
    add_outflow(ps, extra);
    ps.family.food_spent += extra;
}

void person_pet_supplies(PersonState &ps)
{
    if (ps.family.dog_life_months <= 0 or cur_month != 4)
    {
        return;
    }
    add_outflow(ps, ps.family.dog_supplies);
    ps.family.dog_spent += ps.family.dog_supplies;
}

void person_pet_checkup(PersonState &ps)
{
    if (ps.family.dog_life_months <= 0 or cur_month != 9)
    {
        return;
    }
    RUB sum = ps.family.dog_checkup;
    if (ps.family.dog_age_months >= 84)
    {
        sum = sum * 150 / 100;
    }
    add_outflow(ps, sum);
    ps.family.dog_spent += sum;
}

void person_dog(PersonState &ps)
{
    if (ps.family.dog_life_months <= 0)
    {
        return;
    }
    RUB sum = ps.family.dog;
    if (chance(15))
    {
        sum += rand_range(800, 3000);
    }
    if (chance(3))
    {
        sum += rand_range(5000, 20000);
    }
    add_outflow(ps, sum);
    ps.family.dog_spent += sum;
    --ps.family.dog_life_months;
    ++ps.family.dog_age_months;
}

// Когда собака умирает, через год заводим новую.
void person_new_dog(PersonState &ps)
{
    if (ps.family.dog_life_months == 0 and ps.family.dog_age_months > 0)
    {
        // Год без питомца.
        if (chance(8))
        {
            add_outflow(ps, 25000);
            ps.family.dog_spent += 25000;
            ps.family.dog_life_months = 96;
            ps.family.dog_age_months = 0;
        }
    }
}

void person_clothes(PersonState &ps)
{
    RUB sum = ps.family.clothes;
    if (cur_month == 3 or cur_month == 9)
    {
        sum += rand_range(4000, 15000);
    }
    add_outflow(ps, sum);
    ps.family.family_spent += sum;
}

void person_household_goods(PersonState &ps)
{
    RUB sum = ps.family.household;
    if (cur_month == 5 or cur_month == 11)
    {
        sum += ps.family.household * 2;
    }
    add_outflow(ps, sum);
    ps.family.family_spent += sum;
}

void person_family_support(PersonState &ps)
{
    RUB sum = ps.family.family_support;
    if (not ps.work.employed)
    {
        sum /= 2;
    }
    add_outflow(ps, sum);
    ps.family.family_spent += sum;
}

void person_gifts(PersonState &ps)
{
    if (cur_month != 3 and cur_month != 6 and cur_month != 12)
    {
        return;
    }
    RUB sum = ps.family.gifts;
    if (cur_month == 12)
    {
        sum *= 2;
    }
    add_outflow(ps, sum);
    ps.family.family_spent += sum;
}

// Живём и не рыпаемся(Здоровье)

void person_health_events(PersonState &ps)
{
    int illness_chance = 12;
    if (cur_month >= 10 or cur_month <= 3)
    {
        illness_chance = 22;
    }
    if (chance(illness_chance))
    {
        ps.meds.sick_days = rand_range(3, 7);
        ++ps.meds.illnesses;
    }
    if (chance(2))
    {
        ps.meds.sick_days = rand_range(10, 20);
        ps.meds.serious_illness = true;
        ++ps.meds.illnesses;
    }
    if (ps.meds.sick_days > 0)
    {
        ++ps.meds.sick_months;
    }
}

void person_medicine(PersonState &ps)
{
    RUB sum = ps.meds.remedy + ps.meds.disease;
    if (ps.meds.sick_days > 0)
    {
        sum += rand_range(500, 2500);
    }
    if (cur_month != 6 or cur_month == 12)
    {
        sum += ps.meds.teeth * rand_range(1, 3);
    }
    if (ps.meds.serious_illness)
    {
        sum += rand_range(10000, 50000);
    }
    add_outflow(ps, sum);
    ps.meds.spent += sum;
    ps.taxes.current.medical += sum;
}

void person_sport(PersonState &ps)
{
    if (ps.meds.serious_illness)
    {
        return;
    }
    add_outflow(ps, ps.meds.sport);
    ps.meds.spent += ps.meds.sport;
    ps.taxes.current.sport += ps.meds.sport;
}

void person_preventive_medicine(PersonState &ps)
{
    if (cur_month != 5)
    {
        return;
    }
    RUB sum = ps.meds.checkup;
    ps.taxes.current.medical += ps.meds.checkup;
    if ((cur_year - 2026) % 3 == 0)
    {
        sum += ps.meds.glasses;
    }
    add_outflow(ps, sum);
    ps.meds.spent += sum;
}

// Немножечко работы, но не так много, чтобы это считалось доходом.

void spend_work(PersonState &ps, RUB sum)
{
    add_outflow(ps, sum);
    ps.work.spent += sum;
}

void person_work_events(PersonState &ps)
{
    if (ps.work.unemployed_months > 0)
    {
        --ps.work.unemployed_months;
        ps.work.employed = ps.work.unemployed_months == 0;
        return;
    }
    if (chance(2))
    {
        ps.work.unemployed_months = rand_range(1, 3);
        ps.work.employed = false;
        ++ps.work.job_losses;
    }
}

void person_work_costs(PersonState &ps)
{
    if (ps.work.employed)
    {
        int work_days = 22 - ps.meds.sick_days;
        if (ps.leisure.vacation_this_month)
        {
            work_days /= 2;
        }
        RUB transport = ps.work.commute;
        if (ps.car.unavailable_months > 0)
        {
            transport = transport * 150 / 100;
        }
        spend_work(ps, transport * work_days / 22);
        spend_work(ps, ps.work.lunch * work_days / 22);
    }
    if (ps.work.side_job_this_month)
    {
        spend_work(ps, ps.work.side_cost);
    }
    if (cur_month == ps.work.course_month and ps.bank.account_RUB > 150000)
    {
        spend_work(ps, ps.work.course);
        ps.taxes.current.education += ps.work.course;
        ps.work.side_income = inflate_year(ps.work.side_income, 300);
    }
    if (ps.work.equipment_age >= 36 and ps.work.employed)
    {
        spend_work(ps, ps.work.equipment);
        ps.work.equipment_age = 0;
    }
}

// Связь: телефон, интернет, подписки, замена устройств. У обоих одинаковая стратегия.

void spend_communication(PersonState &ps, RUB sum)
{
    add_outflow(ps, sum);
    ps.communication.spent += sum;
}

void person_communication_costs(PersonState &ps)
{
    RUB sum = ps.communication.mobile + ps.communication.internet;
    if (ps.work.employed and ps.bank.check == 0)
    {
        sum += ps.communication.subscriptions;
    }
    spend_communication(ps, sum);
}

void person_device_replacement(PersonState &ps)
{
    RUB available = ps.person.cash + ps.bank.account_RUB - 150000;
    if (ps.communication.phone_age >= 48 and
        available > ps.communication.phone_price)
    {
        spend_communication(ps, ps.communication.phone_price);
        available -= ps.communication.phone_price;
        ps.communication.phone_age = 0;
    }
    if (ps.communication.computer_age >= 72 and
        available > ps.communication.computer_price)
    {
        spend_communication(ps, ps.communication.computer_price);
        ps.communication.computer_age = 0;
    }
}

// Всё, что касается жилья, кроме ипотеки и аренды, у обоих одинаковое.

void person_utilities(PersonState &ps)
{
    RUB sum = ps.home.utilities;
    if (cur_month >= 10 or cur_month <= 4)
    {
        sum = sum * 130 / 100;
    }
    else
    {
        sum = sum * 85 / 100;
    }
    add_outflow(ps, sum);
}

void person_home_repair(PersonState &ps)
{
    // У арендатора ремонта своей квартиры нет.
    if (not ps.takes_mortgage)
    {
        return;
    }
    RUB sum = ps.home.repair;
    if (chance(10))
    {
        sum += rand_range(2000, 15000);
    }
    if (chance(2))
    {
        sum += rand_range(20000, 80000);
    }
    add_outflow(ps, sum);
}

void person_rent(PersonState &ps)
{
    // Аренда у Боба.
    if (ps.home.rent > 0)
    {
        add_outflow(ps, ps.home.rent);
    }
}

void person_rental_events(PersonState &ps)
{
    // События с арендаторами у Алисы.
    if (not ps.takes_mortgage)
    {
        return;
    }
    if (ps.home.vacant_months > 0)
    {
        --ps.home.vacant_months;
        if (ps.home.vacant_months == 0)
        {
            ps.home.new_tenant = true;
            ++ps.home.tenant_changes;
        }
        return;
    }
    if (chance(5))
    {
        ps.home.vacant_months = rand_range(1, 2);
    }
}

void person_rental_expense(PersonState &ps)
{
    if (ps.home.rental > 0)
    {
        add_outflow(ps, ps.home.rental);
        ps.home.rental_spent += ps.home.rental;
    }
}

void person_rental_repairs(PersonState &ps)
{
    RUB cost = 0;
    if (ps.home.new_tenant)
    {
        cost += ps.home.tenant_search_cost;
    }
    if (cur_month == 8 and cur_year % 3 == 0)
    {
        cost += ps.home.rental_repair_budget;
    }
    if (cost > 0)
    {
        add_outflow(ps, cost);
        ps.home.rental_spent += cost;
    }
}

//                      Машина

void person_car_costs(PersonState &ps)
{
    if (ps.car.unavailable_months > 0)
    {
        return;
    }
    RUB sum = ps.car.fuel + ps.car.repair;
    if (chance(30))
    {
        sum += rand_range(1000, 4000);
    }
    if (cur_month == 4 or cur_month == 10)
    {
        sum += ps.car.service;
    }
    if (cur_month == 4 or cur_month == 10)
    {
        sum += rand_range(6000, 12000);
    }
    if (chance(8))
    {
        sum += rand_range(3000, 25000);
    }
    if (chance(2))
    {
        sum += rand_range(15000, 60000);
    }
    add_outflow(ps, sum);
    ps.car.total_costs += sum;
}

void person_car_accident(PersonState &ps)
{
    if (ps.car.unavailable_months > 0 or not chance(1))
    {
        return;
    }
    RUB damage = rand_range(20000, 60000);
    RUB refund = 0;
    if (ps.insurance.car_active and damage > ps.insurance.car_deductible)
    {
        refund = damage - ps.insurance.car_deductible;
    }
    add_outflow(ps, damage);
    add_income(ps, refund);
    ps.car.total_costs += damage;
    ps.insurance.compensation += refund;
    ++ps.insurance.car_cases;
    ++ps.car.accidents;
    ps.car.unavailable_months = 2;
}

void person_car_depreciation(PersonState &ps)
{
    ++ps.car.age_months;
    ps.car.value -= ps.car.value * 800 / 120000;
}

void person_car_replacement(PersonState &ps)
{
    if (ps.car.age_months < 144 or ps.car.credit > 0)
    {
        return;
    }
    RUB net_cost = ps.car.replacement_price - ps.car.value;
    if (net_cost < 0)
    {
        net_cost = 0;
    }
    if (ps.person.cash + ps.bank.account_RUB < net_cost + 300000)
    {
        return;
    }
    if (ps.bank.check > 0 or ps.bank.credit > 0)
    {
        return;
    }
    add_income(ps, ps.car.value);
    add_outflow(ps, ps.car.replacement_price);
    ps.car.total_costs += ps.car.replacement_price;
    ps.car.value = ps.car.replacement_price;
    ps.car.age_months = 0;
    ps.car.unavailable_months = 0;
    ++ps.car.replacements;
}

void person_insurance_payments(PersonState &ps)
{
    if (cur_month != 9)
    {
        return;
    }
    RUB sum = 0;
    if (ps.insurance.car_active)
    {
        sum += ps.insurance.car_policy;
    }
    if (ps.insurance.home_active)
    {
        sum += ps.insurance.home_policy;
    }
    add_outflow(ps, sum);
    ps.insurance.paid += sum;
}

void person_home_accident(PersonState &ps)
{
    // Квартирный страховой случай только у владельца.
    if (not ps.takes_mortgage or not chance(1))
    {
        return;
    }
    RUB damage = rand_range(15000, 50000);
    RUB refund = 0;
    if (ps.insurance.home_active and damage > ps.insurance.home_deductible)
    {
        refund = damage - ps.insurance.home_deductible;
    }
    add_outflow(ps, damage);
    add_income(ps, refund);
    ps.insurance.compensation += refund;
    ++ps.insurance.home_cases;
}

// Если позволяют финансы, тратим на Бали, если нет — на выходные в Подмосковье.

void spend_leisure(PersonState &ps, RUB sum)
{
    add_outflow(ps, sum);
    ps.leisure.spent += sum;
}

void spend_event(PersonState &ps, RUB sum)
{
    add_outflow(ps, sum);
    ps.events.spent += sum;
}

void person_leisure_costs(PersonState &ps)
{
    RUB sum = ps.leisure.books;
    if (ps.work.employed and ps.bank.check == 0)
    {
        sum += ps.leisure.entertainment + ps.leisure.hobby;
    }
    if (cur_month == 12)
    {
        sum += ps.leisure.holiday_budget;
    }
    spend_leisure(ps, sum);
}

void person_vacation(PersonState &ps)
{
    if (cur_month != ps.leisure.vacation_month)
    {
        return;
    }
    if (not ps.work.employed or ps.meds.serious_illness)
    {
        return;
    }
    RUB cost = ps.leisure.travel_budget + ps.insurance.travel_policy;
    RUB free_money = ps.person.cash + ps.bank.account_RUB - 150000;
    if (ps.bank.check > 0 or free_money < cost)
    {
        return;
    }
    spend_leisure(ps, ps.leisure.travel_budget);
    add_outflow(ps, ps.insurance.travel_policy);
    ps.insurance.paid += ps.insurance.travel_policy;
    ps.leisure.vacation_this_month = true;
    ++ps.leisure.vacations;
}

void person_weekend_trip(PersonState &ps)
{
    if (cur_month != 5 and cur_month != 9)
    {
        return;
    }
    if (ps.bank.check > 0 or ps.meds.sick_days > 0)
    {
        return;
    }
    if (ps.bank.account_RUB > 100000 and chance(40))
    {
        spend_leisure(ps, ps.leisure.weekend_trip);
        ++ps.leisure.trips;
    }
}

void person_life_events(PersonState &ps)
{
    if (cur_month == 4)
    {
        spend_event(ps, ps.events.birthday);
    }
    if (cur_month == 1 or cur_month == 8)
    {
        spend_event(ps, ps.events.family_visit);
    }
    if (chance(2))
    {
        spend_event(ps, ps.events.celebration);
        ++ps.events.celebrations;
    }
    if (chance(2))
    {
        spend_event(ps, ps.events.lost_items);
        ++ps.events.lost_items_count;
    }
    if (cur_month == 10 and (cur_year - 2026) % 5 == 0)
    {
        spend_event(ps, ps.events.documents);
    }
}

// Здесь мы решаем, что делать с лишними деньгами и как покрывать дефицит.

void person_save_excess(PersonState &ps)
{
    const RUB cash_buffer = 50'000;
    if (ps.person.cash <= cash_buffer)
    {
        return;
    }
    RUB free_money = ps.person.cash - cash_buffer;
    if (ps.bank.check > 0)
    {
        RUB pay_check = min_rub(free_money, ps.bank.check);
        ps.bank.check -= pay_check;
        ps.budget.card_payments += pay_check;
        ps.person.cash -= pay_check;
        free_money -= pay_check;
    }
    if (free_money > 0)
    {
        ps.bank.account_RUB += free_money;
        ps.person.cash -= free_money;
    }
}

void person_cover_deficit(PersonState &ps)
{
    if (ps.person.cash >= 0)
    {
        return;
    }
    RUB need = -ps.person.cash;
    if (ps.bank.account_RUB > 0)
    {
        RUB take = min_rub(need, ps.bank.account_RUB);
        ps.bank.account_RUB -= take;
        ps.budget.savings_used += take;
        ps.person.cash += take;
        need -= take;
    }
    if (need > 0)
    {
        ps.bank.check += need;
        ps.person.cash = 0;
    }
}

void person_prepay_debts(PersonState &ps)
{
    const RUB savings_reserve = 100'000;
    if (ps.bank.account_RUB <= savings_reserve)
    {
        return;
    }
    RUB free = ps.bank.account_RUB - savings_reserve;
    RUB pay = min_rub(free, ps.bank.credit);
    ps.bank.credit -= pay;
    ps.budget.prepayments += pay;
    ps.bank.account_RUB -= pay;
    free -= pay;
    if (free > 0)
    {
        pay = min_rub(free, ps.car.credit);
        ps.car.credit -= pay;
        ps.budget.prepayments += pay;
        ps.bank.account_RUB -= pay;
        free -= pay;
    }
    if (free > 50'000 and ps.takes_mortgage)
    {
        pay = min_rub(free - 50'000, ps.home.mortgage);
        ps.home.mortgage -= pay;
        ps.budget.prepayments += pay;
        ps.bank.account_RUB -= pay;
    }
}

void person_refinance(PersonState &ps)
{
    if (not ps.takes_mortgage)
    {
        return;
    }
    if (cur_year != 2029 or cur_month != 9 or ps.home.refinanced)
    {
        return;
    }
    if (ps.home.mortgage <= 0 or ps.home.mortgage_months < 24)
    {
        return;
    }
    BP new_rate = 650;
    RUB new_payment = loan_payment(ps.home.mortgage, new_rate,
                                   ps.home.mortgage_months);
    RUB fee = ps.home.mortgage / 100;
    RUB saving = (ps.home.mortgage_payment - new_payment);
    saving *= ps.home.mortgage_months;
    if (new_rate >= ps.home.mortgage_rate_bp or saving <= fee)
    {
        return;
    }
    if (ps.bank.account_RUB < fee + 100000 or ps.bank.check > 0)
    {
        return;
    }
    add_outflow(ps, fee);
    ps.budget.refinance_fees += fee;
    ps.home.mortgage_rate_bp = new_rate;
    ps.home.mortgage_payment = new_payment;
    ps.home.refinanced = true;
    printf("  [%s] Рефинансирование ипотеки до %.2f%%\n",
           ps.name, new_rate / 100.0);
}

void person_credit_status(PersonState &ps)
{
    if (ps.home.mortgage == 0)
    {
        ps.home.mortgage_months = 0;
        if (ps.budget.mortgage_closed_month < 0)
        {
            ps.budget.mortgage_closed_month = ps.budget.months + 1;
        }
    }
    if (ps.car.credit == 0)
    {
        ps.car.credit_months = 0;
    }
    if (ps.bank.credit == 0)
    {
        ps.bank.credit_months = 0;
    }
    if (person_debts(ps) == 0 and ps.budget.debt_free_month < 0)
    {
        ps.budget.debt_free_month = ps.budget.months + 1;
    }
}

//                     Индексация

// Все цены взлетают!

void person_price_indexation(PersonState &ps)
{
    if (cur_month != PRICE_INDEX_MONTH or ps.budget.months == 0)
    {
        return;
    }
    index_value(ps.family.food, infl.food);
    index_value(ps.family.clothes, infl.clothes);
    index_value(ps.family.dog, infl.pet);
    index_value(ps.family.household, infl.household);
    index_value(ps.family.family_support, infl.food);
    index_value(ps.family.gifts, infl.leisure);
    index_value(ps.family.dog_supplies, infl.pet);
    index_value(ps.family.dog_checkup, infl.pet);

    index_value(ps.meds.remedy, infl.medicine);
    index_value(ps.meds.teeth, infl.medicine);
    index_value(ps.meds.disease, infl.medicine);
    index_value(ps.meds.sport, infl.leisure);
    index_value(ps.meds.checkup, infl.medicine);
    index_value(ps.meds.glasses, infl.medicine);

    index_value(ps.home.utilities, infl.utilities);
    index_value(ps.home.repair, infl.home_repair);
    index_value(ps.home.rent, infl.rent);
    index_value(ps.home.rental, infl.rent);
    index_value(ps.home.rental_repair_budget, infl.home_repair);
    index_value(ps.home.tenant_search_cost, infl.rent);
    index_value(ps.person.rental_income, infl.rental_income);

    index_value(ps.car.repair, infl.car);
    index_value(ps.car.fuel, infl.car);
    index_value(ps.car.service, infl.car);
    index_value(ps.car.replacement_price, infl.car);

    index_value(ps.taxes.car_tax, infl.tax);
    index_value(ps.taxes.home_tax, infl.tax);
    index_value(ps.taxes.rental_home_tax, infl.tax);
    index_value(ps.taxes.land_tax, infl.tax);

    index_value(ps.work.side_cost, infl.education);
    index_value(ps.work.commute, infl.car);
    index_value(ps.work.lunch, infl.food);
    index_value(ps.work.course, infl.education);
    index_value(ps.work.equipment, infl.education);
    index_value(ps.work.unemployment_benefit, infl.salary);

    index_value(ps.leisure.entertainment, infl.leisure);
    index_value(ps.leisure.hobby, infl.leisure);
    index_value(ps.leisure.books, infl.leisure);
    index_value(ps.leisure.travel_budget, infl.leisure);
    index_value(ps.leisure.weekend_trip, infl.leisure);
    index_value(ps.leisure.holiday_budget, infl.leisure);

    index_value(ps.communication.mobile, infl.communication);
    index_value(ps.communication.internet, infl.communication);
    index_value(ps.communication.subscriptions, infl.communication);
    index_value(ps.communication.phone_price, infl.education);
    index_value(ps.communication.computer_price, infl.education);

    index_value(ps.insurance.car_policy, infl.insurance);
    index_value(ps.insurance.home_policy, infl.insurance);
    index_value(ps.insurance.travel_policy, infl.insurance);

    index_value(ps.events.birthday, infl.leisure);
    index_value(ps.events.family_visit, infl.car);
    index_value(ps.events.celebration, infl.leisure);
    index_value(ps.events.documents, infl.household);
    index_value(ps.events.lost_items, infl.household);
}

// Индексация зарплаты и доходов раз в год, с января.

void person_salary_indexation(PersonState &ps)
{
    if (cur_month != 1)
    {
        return;
    }
    if (ps.takes_mortgage)
    {
        index_value(ps.home.flat_value, infl.flat);
        index_value(ps.home.rental_flat_value, infl.flat);
    }
    if (cur_year == 2027)
    {
        ps.person.salary = 100000;
    }
    else
    {
        index_value(ps.person.salary, infl.salary);
    }
    index_value(ps.work.side_income, infl.salary);
}

// Итак, кто сколько заработал или потерял

RUB person_assets(PersonState &ps)
{
    RUB assets = ps.person.cash + ps.bank.account_RUB;
    assets += ps.bank.account_USD * ps.bank.usd_rate;
    assets += ps.home.flat_value + ps.home.rental_flat_value;
    assets += ps.home.land_value;
    assets += ps.car.value;
    return assets;
}

RUB person_debts(PersonState &ps)
{
    return ps.home.mortgage + ps.car.credit +
        ps.bank.credit + ps.bank.check;
}

RUB person_net_worth(PersonState &ps)
{
    return person_assets(ps) - person_debts(ps);
}

void person_month_prepare(PersonState &ps)
{
    ps.budget.month_income_before = ps.total_income;
    ps.budget.month_outflow_before = ps.total_outflow;
    ps.meds.sick_days = 0;
    ps.meds.serious_illness = false;
    ps.work.side_job_this_month = false;
    ps.home.new_tenant = false;
    ps.leisure.vacation_this_month = false;
    ++ps.work.equipment_age;
    ++ps.communication.phone_age;
    ++ps.communication.computer_age;
    if (ps.car.unavailable_months > 0)
    {
        --ps.car.unavailable_months;
    }
}

void person_year_report(PersonState &ps)
{
    RUB income = ps.total_income - ps.budget.year_income_before;
    RUB outflow = ps.total_outflow - ps.budget.year_outflow_before;
    printf("[%s] Год %d: доход %lld, отток %lld, накопления %lld, долги %lld RUB\n",
           ps.name, cur_year, income, outflow,
           ps.bank.account_RUB, person_debts(ps));
    ps.budget.year_income_before = ps.total_income;
    ps.budget.year_outflow_before = ps.total_outflow;
}

void person_month_finish(PersonState &ps)
{
    ++ps.budget.months;
    RUB outflow = ps.total_outflow - ps.budget.month_outflow_before;
    RUB income = ps.total_income - ps.budget.month_income_before;
    if (outflow > income)
    {
        ++ps.budget.deficit_months;
    }
    if (outflow > ps.budget.largest_month_outflow)
    {
        ps.budget.largest_month_outflow = outflow;
    }
    if (ps.bank.account_RUB < ps.budget.lowest_savings)
    {
        ps.budget.lowest_savings = ps.bank.account_RUB;
    }
    if (person_debts(ps) > ps.budget.highest_debt)
    {
        ps.budget.highest_debt = person_debts(ps);
    }
    if (cur_month == 12)
    {
        person_year_report(ps);
    }
}

void person_print(PersonState &ps)
{
    RUB debts = person_debts(ps);
    RUB assets = person_assets(ps);
    RUB net_worth = assets - debts;

    printf("\n--- %s: состояние на конец ---\n", ps.name);
    printf("  Стратегия = %s\n",
           ps.takes_mortgage ? "ИПОТЕКА (квартира)" : "ВКЛАД (аренда)");
    printf("  Зарплата = %lld\n", ps.person.salary);
    printf("  Наличные = %lld\n", ps.person.cash);
    printf("  Вклад RUB = %lld\n", ps.bank.account_RUB);
    printf("  Вклад USD = %lld\n", ps.bank.account_USD);
    printf("  Остаток ипотеки = %lld (месяцев: %d)\n",
           ps.home.mortgage, ps.home.mortgage_months);
    printf("  Остаток автокредита = %lld (месяцев: %d)\n",
           ps.car.credit, ps.car.credit_months);
    printf("  Остаток потребкредита = %lld (месяцев: %d)\n",
           ps.bank.credit, ps.bank.credit_months);
    printf("  Долг по карте = %lld\n", ps.bank.check);
    printf("  Стоимость квартиры = %lld\n", ps.home.flat_value);
    printf("  Аренда в месяц = %lld\n", ps.home.rent);
    printf("  Весь доход = %lld\n", ps.total_income);
    printf("  Весь отток = %lld\n", ps.total_outflow);
    printf("  Все проценты по долгам = %lld\n", ps.total_interest);
    printf("  Активы = %lld\n", assets);
    printf("  Долги = %lld\n", debts);
    printf("  Капитал = %lld\n", net_worth);

    if (net_worth > 0 and debts == 0 and
        ps.budget.deficit_months < ps.budget.months / 4)
    {
        printf("  Вывод: модель хорошая, кредиты закрыты, есть активы.\n");
    }
    else if (net_worth > 0 and debts < assets / 2)
    {
        printf("  Вывод: модель средняя, есть долги или частые дефициты.\n");
    }
    else
    {
        printf("  Вывод: модель рискованная, долговая нагрузка велика.\n");
    }
}

void person_tax_print(PersonState &ps)
{
    RUB outstanding = person_outstanding_tax(ps);
    printf("\n--- %s: Налоги ---\n", ps.name);
    printf("  НДФЛ удержал работодатель = %lld\n", ps.taxes.withheld_by_employer);
    printf("  НДФЛ по вкладам удержал банк = %lld\n", ps.taxes.withheld_by_bank);
    printf("  Доплачено по декларациям = %lld\n", ps.taxes.paid_by_declaration);
    printf("  Доплачено по вкладам (ФНС) = %lld\n", ps.taxes.paid_by_notice);
    printf("  Имущественные, транспортный, земельный = %lld\n",
           ps.taxes.paid_property_tax);
    printf("  Возвращено налога = %lld\n", ps.taxes.refund_received);
    printf("  Социальный вычет использован = %lld\n", ps.taxes.social_used_total);
    printf("  Вычет на покупку жилья использован = %lld\n",
           ps.taxes.purchase_used_total);
    printf("  Вычет по процентам использован = %lld\n",
           ps.taxes.interest_used_total);
    printf("  Ещё не рассчитанный НДФЛ = %lld\n", outstanding);
    printf("  Капитал с учётом этого НДФЛ = %lld\n",
           person_net_worth(ps) - outstanding);
}

void person_life_print(PersonState &ps)
{
    printf("\n--- %s: жизнь за %d месяцев ---\n", ps.name, ps.budget.months);
    printf("  Начальный капитал = %lld RUB\n", ps.budget.initial_capital);
    printf("  Изменение капитала = %lld RUB\n",
           person_net_worth(ps) - ps.budget.initial_capital);
    printf("  Дефицитных месяцев = %d, минимум накоплений = %lld RUB\n",
           ps.budget.deficit_months, ps.budget.lowest_savings);
    printf("  Потерь работы = %d, месяцев без работы = %d\n",
           ps.work.job_losses, ps.work.months_without_work);
    printf("  Подработок = %d, заработано до налога = %lld RUB\n",
           ps.work.side_jobs, ps.work.side_received);
    printf("  Месяцев болезни = %d, медицина и спорт = %lld RUB\n",
           ps.meds.sick_months, ps.meds.spent);
    printf("  Отпусков = %d, коротких поездок = %d, отдых = %lld RUB\n",
           ps.leisure.vacations, ps.leisure.trips, ps.leisure.spent);
    printf("  Простой квартиры = %d месяцев, смен арендатора = %d\n",
           ps.home.vacant_total, ps.home.tenant_changes);
    printf("  Арендный доход = %lld, расходы квартиры = %lld RUB\n",
           ps.home.rental_received, ps.home.rental_spent);
    printf("  ДТП = %d, замен машины = %d\n",
           ps.car.accidents, ps.car.replacements);
    printf("  Страховые взносы = %lld, возмещения = %lld RUB\n",
           ps.insurance.paid, ps.insurance.compensation);

    printf("\n  --- %s: Кредиты ---\n", ps.name);
    printf("  Проценты ипотеки = %lld RUB\n", ps.home.mortgage_interest_paid);
    printf("  Проценты автокредита = %lld RUB\n", ps.car.interest_paid);
    printf("  Проценты потребкредита = %lld RUB\n", ps.bank.consumer_interest_paid);
    printf("  Проценты карты = %lld RUB\n", ps.budget.card_interest);
    printf("  Регулярные платежи = %lld, из них тело долга = %lld RUB\n",
           ps.budget.loan_payments, ps.budget.loan_principal);
    printf("  Досрочное погашение = %lld RUB\n", ps.budget.prepayments);
    printf("  Платежи по карте = %lld RUB\n", ps.budget.card_payments);
    printf("  Комиссия рефинансирования = %lld RUB\n", ps.budget.refinance_fees);
    printf("  Рефинансирование = %s\n", ps.home.refinanced ? "да" : "нет");
    printf("  Ипотека закрыта на месяце = %d\n", ps.budget.mortgage_closed_month);
    printf("  Первый месяц без всех долгов = %d\n", ps.budget.debt_free_month);
    if (ps.budget.limit_reached)
    {
        printf("  Достигнут предел времени.\n");
    }
}

// Начинаем СИМУЛИРОВАТЬ месяц: начисляем зарплату, проценты, проверяем события и расходы.

void simulate_month(PersonState &ps)
{
    person_month_prepare(ps);
    person_tax_new_year(ps);
    person_price_indexation(ps);
    person_salary_indexation(ps);

    person_health_events(ps);
    person_work_events(ps);
    person_rental_events(ps);

    person_check_interest(ps);
    person_salary(ps);
    person_side_job(ps);
    person_rental_income(ps);
    person_bank_income(ps);
    person_check_payment(ps);

    person_refinance(ps);
    person_mortgage(ps);
    person_car_credit(ps);
    person_consumer_credit(ps);

    person_food(ps);
    person_food_habits(ps);
    person_pet_supplies(ps);
    person_pet_checkup(ps);
    person_dog(ps);
    person_new_dog(ps);
    person_clothes(ps);
    person_household_goods(ps);
    person_family_support(ps);
    person_gifts(ps);

    person_medicine(ps);
    person_sport(ps);
    person_preventive_medicine(ps);

    person_vacation(ps);
    person_work_costs(ps);
    person_communication_costs(ps);
    person_device_replacement(ps);

    person_utilities(ps);
    person_home_repair(ps);
    person_rent(ps);
    person_rental_expense(ps);
    person_rental_repairs(ps);

    person_car_costs(ps);
    person_car_accident(ps);
    person_car_replacement(ps);
    person_insurance_payments(ps);
    person_home_accident(ps);

    person_leisure_costs(ps);
    person_weekend_trip(ps);
    person_life_events(ps);

    person_property_tax(ps);
    person_tax_declaration(ps);
    person_tax_notice(ps);

    person_save_excess(ps);
    person_cover_deficit(ps);
    person_prepay_debts(ps);
    person_credit_status(ps);
    person_car_depreciation(ps);
    person_month_finish(ps);
}

// Симуляция идёт до тех пор, пока Алиса не выплатит ипотеку

void simulation()
{
    while (alice.budget.months < MIN_SIMULATION_MONTHS or
           alice.home.mortgage > 0)
    {
        if (alice.budget.months >= MAX_SIMULATION_MONTHS)
        {
            alice.budget.limit_reached = true;
            bob.budget.limit_reached = true;
            break;
        }
        // У Алисы и Боба свои случайные события
        simulate_month(alice);
        simulate_month(bob);

        ++cur_month;
        if (cur_month == 13)
        {
            ++cur_year;
            cur_month = 1;
        }
    }
}

// Кто больше заработал за время симуляции: Алиса с ипотекой или Боб с арендой и вкладом.

void compare_strategies()
{
    RUB alice_nw = person_net_worth(alice);
    RUB bob_nw = person_net_worth(bob);
    RUB diff = alice_nw - bob_nw;

    printf("\n");
    printf("=== СРАВНЕНИЕ СТРАТЕГИЙ через %d месяцев ===\n", alice.budget.months);
    printf("Капитал Алисы (ипотека):        %lld RUB\n", alice_nw);
    printf("Капитал Боба  (аренда + вклад): %lld RUB\n", bob_nw);
    printf("Разница (Алиса - Боб):          %lld RUB\n", diff);
    printf("\n");

    if (diff > 0)
    {
        printf("ВЫВОД: ипотека выгоднее аренды с вкладом на %lld RUB.\n", diff);
        printf("В этих условиях (ипотека %.2f%%, вклад %.2f%%, рост\n",
               alice.home.mortgage_rate_bp / 100.0,
               alice.bank.deposit_rate_bp / 100.0);
        printf("цен на жильё %.2f%%/год, аренда %.2f%%/год) квартира\n",
               infl.flat / 100.0, infl.rent / 100.0);
        printf("Алисы вырастает в цене быстрее, чем Боб успевает\n");
        printf("накапливать на вкладе, а имущественные вычеты\n");
        printf("дополнительно усиливают её позицию.\n");
    }
    else if (diff < 0)
    {
        printf("ВЫВОД: аренда + вклад выгоднее ипотеки на %lld RUB.\n", -diff);
        printf("В этих условиях высокий платёж по ипотеке и низкий\n");
        printf("рост цен на жильё делают вклады Боба эффективнее.\n");
    }
    else
    {
        printf("ВЫВОД: обе стратегии дали одинаковый капитал.\n");
    }

    printf("\n");
    printf("Общие выводы:\n");
    printf("- Алиса вложила %lld RUB в ипотеку, проценты по ней %lld RUB.\n",
           alice.home.mortgage_interest_paid + alice.budget.loan_principal,
           alice.home.mortgage_interest_paid);
    printf("- Боб получил %lld RUB процентов по вкладам.\n",
           bob.bank.interest_received);
    printf("- Оба уплатили налогов (кроме НДФЛ с ЗП): Алиса %lld, Боб %lld.\n",
           alice.taxes.paid_property_tax + alice.taxes.paid_by_declaration +
               alice.taxes.paid_by_notice,
           bob.taxes.paid_property_tax + bob.taxes.paid_by_declaration +
               bob.taxes.paid_by_notice);
    printf("- Возврат налогов: Алиса %lld, Боб %lld (у Алисы больше из-за\n",
           alice.taxes.refund_received, bob.taxes.refund_received);
    printf("  имущественных вычетов по ипотеке и покупке).\n");
    printf("\nМодель учебная. Сид = %u. Курс USD и лимиты постоянны.\n",
           SIMULATION_SEED);
}

// Основная функция, которая запускает симуляцию и выводит результаты.

int main()
{
    srand(SIMULATION_SEED);
    person_init(alice, "Алиса", true);   // стратегия: ипотека
    person_init(bob, "Боб", false);       // стратегия: вклад + аренда

    printf("Алиса берёт ипотеку %lld RUB под %.2f%% на %d мес,\n",
           alice.home.mortgage,
           alice.home.mortgage_rate_bp / 100.0,
           alice.home.mortgage_months);
    printf("платёж %lld/мес. Квартира стоит %lld RUB.\n",
           alice.home.mortgage_payment, alice.home.flat_value);
    printf("Боб не берёт ипотеку, снимает квартиру за %lld/мес,\n",
           bob.home.rent);
    printf("а первоначальный взнос (%lld RUB) кладёт на вклад под %.2f%%.\n",
           bob.bank.account_RUB, bob.bank.deposit_rate_bp / 100.0);
    printf("События у каждого свои (болезни, увольнения, поломки).\n");
    printf("Старт: сентябрь %d.\n\n", cur_year);

    simulation();

    if (cur_month != 1)
    {
        printf("Неполный завершающий год:\n");
        person_year_report(alice);
        person_year_report(bob);
    }

    person_print(alice);
    person_print(bob);

    person_tax_print(alice);
    person_tax_print(bob);

    person_life_print(alice);
    person_life_print(bob);

    compare_strategies();

    bool limit = alice.budget.limit_reached or bob.budget.limit_reached;
    return limit ? 1 : 0;
}