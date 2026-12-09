#include <cstdio>
#include <cmath>
#include <string>
#include <random>
#include <vector>
#include <array>
#include <algorithm>

/////////////////////////////////////////////////////////////////////////

using RUB = unsigned long long;

/////////////////////////////////////////////////////////////////////////

// расход, который каждый месяц случайно лежит в диапазоне [min, max]
struct PriceRange {
    RUB amount = 0;
    RUB min = 0;
    RUB max = 0;
};

struct Utilities {
    RUB amount = 0;
    RUB base = 0;
};

// любая вещь, которая ломается и заменяется (ноутбук, чайник, миксер...)
struct Appliance {
    RUB cost = 0;
    RUB expense = 0;     // расход текущего месяца (покупка/ремонт/замена)
    int year = 0;        // когда куплена (0 — ещё не куплена)
    int month = 0;
};

struct Appliances {
    Appliance kettle;
    Appliance iron;
    Appliance microwave;
    Appliance vacuum_cleaner;
    Appliance stove;
    Appliance fridge;
    bool needs_appliances = false;
};

struct Pet {
    bool has_pet = false;
    std::string type = "";
    int age_months = 0;
    int lifespan_months = 0;
    int danger_age_months = 0;
    RUB buy = 0;
    RUB food = 0;
    RUB vet = 0;
    RUB food_base = 0;
    int last_vet_year = 0;
    int total = 0;
};

struct Transport {
    RUB running = 0;                // регулярные траты: проезд, права, бензин
    RUB public_transport = 0;
    RUB public_transport_min = 0;
    RUB public_transport_max = 0;
    RUB car = 0;                    // покупка машины в этом месяце
    RUB car_cost = 0;
    RUB gas = 0;
    RUB car_repair = 0;
    RUB car_service_repair = 0;
    RUB expensive_car_cost = 0;
    int car_year = 0;
    int car_month = 0;
    int lessons_months = 0;
    int cars_total = 0;
    int cheap_bought = 0;
    int expensive_bought = 0;
    int cheap_sold = 0;
    bool has_expensive_car = false;
    bool has_driving_license = false;
    bool has_car = false;
    bool learning_to_drive = false;
};

struct Housing {
    RUB dormitory = 0;
    RUB mortgage_payment = 0;       // аннуитетный платёж
    RUB mortgage_debt = 0;
    RUB rent = 0;
    RUB apartment_cost = 0;
    RUB mortgage_start_cost = 0;
    double mortgage_monthly_rate = 0.005;   // 6% годовых
    int mortgage_months = 120;              // 10 лет
    int mortgage_start_month = 0;
    int mortgage_start_year = 0;
    bool live_in_dormitory = false;
    bool has_mortgage = false;
    bool has_rent = false;
    bool has_apartment = false;
};

struct Health {
    bool is_sick = false;
    int months_healthy = 0;
    int sickness_count = 0;
    RUB health_cost = 0;
    RUB health_cost_base = 0;
    RUB salary_cut = 0;             // удержание зарплаты в месяц болезни
};

struct Grant {
    RUB small = 0;
    RUB huge = 0;
    int cooldown_year = 0;
    int cooldown_month = 0;
};

/////////////////////////////////////////////////////////////////////////
// НАЛОГИ
/////////////////////////////////////////////////////////////////////////

// каждый работодатель отдельно считает прогрессивный НДФЛ с начала года
struct EmployerTax {
    RUB income_ytd = 0;
    RUB tax_ytd = 0;
    RUB income_last_year = 0;
    RUB tax_last_year = 0;
};

struct TaxBracket {
    RUB upper;
    int percent;
};

// шкала НДФЛ с 2025 года
const std::array<TaxBracket, 5> TAX_BRACKETS = { {
    { 2'400'000, 13 },
    { 5'000'000, 15 },
    { 20'000'000, 18 },
    { 50'000'000, 20 },
    { 1'000'000'000'000ULL, 22 }
} };

struct Tax {
    EmployerTax main_job;
    EmployerTax side_job;
    RUB interest_ytd = 0;           // проценты по накоплениям
    RUB interest_last_year = 0;
    RUB informal_ytd = 0;           // доход от тортов до регистрации
    RUB informal_last_year = 0;
    RUB total_paid = 0;
};

struct Deduction {
    // налоговые вычеты (НК РФ)
    int ndfl_percent = 13;
    RUB property_base_max = 2'000'000;
    RUB interest_base_max = 3'000'000;
    RUB medical_base_max = 120'000;

    RUB property_left = 0;          // имущественный вычет, ещё не возвращённый
    RUB interest_left = 0;          // вычет по процентам ипотеки
    RUB interest_base_used = 0;
    RUB interest_paid_ytd = 0;
    RUB interest_paid_last_year = 0;
    RUB medical_paid_ytd = 0;
    RUB medical_paid_last_year = 0;
    RUB refund_to_pay = 0;          // вернут после камеральной проверки
    RUB extra_tax_to_pay = 0;       // доплата по декларации
    RUB total_refunded = 0;
};

/////////////////////////////////////////////////////////////////////////
// БИЗНЕС: ТОРТЫ НА ДОМУ
/////////////////////////////////////////////////////////////////////////

enum class CakeStage {
    NONE,               // бизнеса нет
    FRIENDS,            // редкие заказы знакомых, без регистрации
    SELF_EMPLOYED,      // постоянные клиенты, самозанятый (НПД)
    SOLE_PROPRIETOR     // ИП на УСН, кафе-контракт, больше оборудования
};

struct CakeBusiness {
    CakeStage stage = CakeStage::NONE;
    bool closed = false;
    bool ads_on = false;
    bool has_cafe_contract = false;

    // оборудование
    Appliance mixer;                // планетарный миксер
    Appliance tools;                // формы, шпатели, кондитерские мешки, весы
    Appliance pro_mixer;            // профессиональный миксер
    Appliance oven_cabinet;         // доп. духовой/расстоечный шкаф

    // клиенты и репутация
    int regular_clients = 0;
    int reputation = 30;
    int experience_months = 0;
    int months_unprofitable = 0;
    int good_months = 0;
    int total_orders = 0;
    int failed_orders = 0;
    int lost_orders = 0;

    // цены
    RUB price_min = 0;
    RUB price_max = 0;
    RUB ingredients_per_cake = 0;
    RUB packaging_per_cake = 0;

    // текущий месяц
    RUB revenue = 0;
    RUB costs = 0;
    RUB ads = 0;
    RUB accounting = 0;
    RUB insurance = 0;
    RUB tax = 0;
    RUB equipment = 0;

    // налоговая база за год
    RUB income_ytd = 0;
    RUB usn_paid_ytd = 0;
    RUB insurance_ytd = 0;
    RUB insurance_extra_ytd = 0;

    // итоги
    RUB total_revenue = 0;
    RUB total_expenses = 0;
    RUB total_tax = 0;
    RUB investments = 0;
};

/////////////////////////////////////////////////////////////////////////
// ДОХОДЫ И РАСХОДЫ ЗА МЕСЯЦ
/////////////////////////////////////////////////////////////////////////

struct Income {
    RUB scholarship = 0;
    RUB parents_support = 0;
    RUB salary = 0;                 // брутто
    RUB side_job = 0;               // брутто, второй работодатель
    RUB grant = 0;
    RUB deposit_interest = 0;
    RUB business = 0;               // выручка от тортов
    RUB tax_refund = 0;             // возврат вычетов
};

struct Expenses {
    RUB income_tax = 0;             // НДФЛ, удержанный работодателями
    RUB tax_declaration = 0;        // доплата НДФЛ по декларации
    RUB property_tax = 0;
    RUB transport_tax = 0;
    RUB mortgage = 0;
    RUB rent = 0;
    RUB food = 0;
    RUB dormitory = 0;
    RUB entertainment = 0;
    RUB clothes = 0;
    RUB utilities = 0;
    RUB health = 0;
    RUB laptop = 0;
    RUB appliances = 0;
    RUB car_purchase = 0;
    RUB car_repair = 0;
    RUB pet_buy = 0;
    RUB pet_food = 0;
    RUB pet_vet = 0;
    RUB transport_running = 0;
    RUB business = 0;               // ингредиенты, реклама, налоги и взносы по тортам
};

struct Person {
    std::string profession;
    std::string alt_profession;

    RUB cash = 0;
    RUB debt = 0;
    RUB debt_to_parents = 0;
    RUB base_spend = 0;

    // ставки доходов (меняются по датам)
    RUB salary = 0;
    RUB scholarship = 0;
    RUB parents_support = 0;
    RUB side_job_max = 0;
    int side_job_length = 0;
    int months_in_debt = 0;
    bool has_side_job = false;

    Income income;
    Expenses expenses;
    Tax taxes;
    Deduction deductions;
    PriceRange food;
    PriceRange entertainment;
    PriceRange clothes;
    Utilities utilities;
    Appliance laptop;
    Appliances appliances;
    Pet pet;
    Transport transport;
    Housing housing;
    Health health;
    Grant grant;
    CakeBusiness cakes;
};

struct Exam {
    std::string name;
    int score;
    int number;
};

struct ExamInfo {
    std::string name1, name2, name3;
    int score1 = 0, score2 = 0, score3 = 0;
};

struct SalaryTable {
    const char* profession;
    RUB junior;     // с 09.2028
    RUB middle;     // с 09.2029
    RUB senior;     // с 09.2031
};

const std::array<SalaryTable, 6> SALARIES = { {
    { "programmer",            75'000, 140'000, 190'000 },
    { "engineer",              55'000,  75'000, 140'000 },
    { "theoretical physicist", 35'000,  45'000,  95'000 },
    { "web/game designer",     65'000, 100'000, 110'000 },
    { "economist",             65'000,  90'000, 140'000 },
    { "professor",             40'000,  65'000,  85'000 }
} };

/////////////////////////////////////////////////////////////////////////

Person ilya;
ExamInfo exam_info;

/////////////////////////////////////////////////////////////////////////

// основной генератор — для зависимых от профессии решений
std::mt19937 gen_main(std::random_device{}());

// общий генератор — для независимых решений (одинаков в обеих симуляциях)
std::mt19937 gen_shared(12345);

std::mt19937& get_gen() { return gen_main; }
std::mt19937& get_gen_shared() { return gen_shared; }

bool success(int difficulty, int modificator) {
    std::uniform_int_distribution<> dist(1, 20);
    int result = dist(get_gen());

    if (result == 20) {
        return true;
    }
    if (result == 1) {
        return false;
    }
    return result >= difficulty + modificator;
}

bool success_shared(int difficulty, int modificator) {
    std::uniform_int_distribution<> dist(1, 20);
    int result = dist(get_gen_shared());

    if (result == 20) {
        return true;
    }
    if (result == 1) {
        return false;
    }
    return result >= difficulty + modificator;
}

// true с вероятностью percent %
bool chance(const int percent) {
    std::uniform_int_distribution<> dist(1, 100);
    return dist(get_gen()) <= percent;
}

RUB percent_of(const RUB value, const int percent) {
    return value * percent / 100;
}

// сумма расходов не может быть отрицательной: вычитание без переполнения
RUB sub_floor(const RUB a, const RUB b) {
    return a > b ? a - b : 0;
}

bool has_debts() {
    return ilya.debt > 0 || ilya.debt_to_parents > 0;
}

bool lives_in_flat() {
    return ilya.housing.has_rent || ilya.housing.has_mortgage || ilya.housing.has_apartment;
}

bool owns_flat() {
    return ilya.housing.has_mortgage || ilya.housing.has_apartment;
}

/////////////////////////////////////////////////////////////////////////
// БЮДЖЕТ С УЧЁТОМ ДОЛГА
/////////////////////////////////////////////////////////////////////////

void pay(const RUB amount) {
    if (amount == 0) return;

    if (ilya.cash >= amount) {
        ilya.cash -= amount;
    }
    else {
        ilya.debt += amount - ilya.cash;
        ilya.cash = 0;
    }
}

void earn(const RUB amount) {
    if (amount == 0) return;

    if (ilya.debt == 0) {
        ilya.cash += amount;
        return;
    }

    if (amount >= ilya.debt) {
        ilya.cash += amount - ilya.debt;
        ilya.debt = 0;
    }
    else {
        ilya.debt -= amount;
    }
}

/////////////////////////////////////////////////////////////////////////
// ВЫБОР ПРОФЕССИИ
/////////////////////////////////////////////////////////////////////////

void choose_future_life(const std::vector<int>& best_numbers, std::string& profession) {
    int a = std::min(best_numbers[0], best_numbers[1]);
    int b = std::max(best_numbers[0], best_numbers[1]);

    if (a == 3 && b == 4) {
        profession = "programmer";
    }
    else if (a == 2 && b == 3) {
        profession = "engineer";
    }
    else if (a == 2 && b == 4) {
        profession = "theoretical physicist";
    }
    else if (a == 1 && b == 3) {
        profession = "web/game designer";
    }
    else if (a == 1 && b == 4) {
        profession = "economist";
    }
    else if (a == 1 && b == 2) {
        profession = "professor";
    }
    else {
        profession = "";
    }
}

void ilya_school_exam_results() {
    std::uniform_int_distribution<> dist(40, 100);
    Exam exams[4] = {
        {"humanities", dist(get_gen()), 1},
        {"physics",    dist(get_gen()), 2},
        {"IT",         dist(get_gen()), 3},
        {"math",       dist(get_gen()), 4}
    };

    std::sort(exams, exams + 4,
        [](const Exam& a, const Exam& b) {
            return a.score > b.score;
        });

    std::vector<int> best_exams = { exams[0].number, exams[1].number };
    std::vector<int> second_best_exams = { exams[0].number, exams[2].number };

    choose_future_life(best_exams, ilya.profession);
    choose_future_life(second_best_exams, ilya.alt_profession);

    exam_info.name1 = exams[0].name;
    exam_info.name2 = exams[1].name;
    exam_info.name3 = exams[2].name;
    exam_info.score1 = exams[0].score;
    exam_info.score2 = exams[1].score;
    exam_info.score3 = exams[2].score;
}

/////////////////////////////////////////////////////////////////////////
// НАЛОГИ: ПРОГРЕССИВНЫЙ НДФЛ
/////////////////////////////////////////////////////////////////////////

// налог с суммы amount при условии, что с начала года уже заработано from
RUB progressive_tax(const RUB from, const RUB amount) {
    RUB tax = 0;
    RUB lower = 0;
    RUB to = from + amount;

    for (const TaxBracket& bracket : TAX_BRACKETS) {
        RUB low = std::max(from, lower);
        RUB high = std::min(to, bracket.upper);
        if (high > low) {
            tax += percent_of(high - low, bracket.percent);
        }
        lower = bracket.upper;
    }
    return tax;
}

// работодатель удерживает НДФЛ, считая только свои выплаты
RUB withhold_tax(EmployerTax& job, const RUB amount) {
    RUB tax = progressive_tax(job.income_ytd, amount);
    job.income_ytd += amount;
    job.tax_ytd += tax;
    return tax;
}

void roll_employer_year(EmployerTax& job) {
    job.income_last_year = job.income_ytd;
    job.tax_last_year = job.tax_ytd;
    job.income_ytd = 0;
    job.tax_ytd = 0;
}

// в январе все годовые счётчики в прошлый год
void ilya_tax_new_year(const int month) {
    if (month != 1) return;

    roll_employer_year(ilya.taxes.main_job);
    roll_employer_year(ilya.taxes.side_job);

    ilya.taxes.interest_last_year = ilya.taxes.interest_ytd;
    ilya.taxes.interest_ytd = 0;
    ilya.taxes.informal_last_year = ilya.taxes.informal_ytd;
    ilya.taxes.informal_ytd = 0;

    ilya.deductions.interest_paid_last_year = ilya.deductions.interest_paid_ytd;
    ilya.deductions.interest_paid_ytd = 0;
    ilya.deductions.medical_paid_last_year = ilya.deductions.medical_paid_ytd;
    ilya.deductions.medical_paid_ytd = 0;

    ilya.cakes.income_ytd = 0;
    ilya.cakes.usn_paid_ytd = 0;
    ilya.cakes.insurance_ytd = 0;
    ilya.cakes.insurance_extra_ytd = 0;
}

// берёт часть вычета, не превышая лимит возврата (нельзя вернуть больше уплаченного НДФЛ)
RUB take_deduction(RUB& left, RUB& limit) {
    RUB used = std::min(left, limit);
    left -= used;
    limit -= used;
    return used;
}

// в апреле Илья подаёт декларацию 3-НДФЛ за прошлый год:
// - доплачивает НДФЛ, если у двух работодателей по отдельности вышло меньше, чем по общей шкале;
// - платит НДФЛ с процентов по накоплениям выше лимита и с тортов до регистрации;
// - возвращает вычеты (но не больше уплаченного налога).
void ilya_tax_declaration(const int month) {
    if (month != 4) return;

    Tax& t = ilya.taxes;
    Deduction& d = ilya.deductions;

    const RUB deposit_tax_free_year = 150'000;      // необлагаемый процентный доход за год

    RUB taxable_interest = sub_floor(t.interest_last_year, deposit_tax_free_year);
    RUB total_income = t.main_job.income_last_year + t.side_job.income_last_year
        + t.informal_last_year + taxable_interest;
    RUB withheld = t.main_job.tax_last_year + t.side_job.tax_last_year;
    RUB correct_tax = progressive_tax(0, total_income);

    d.extra_tax_to_pay += sub_floor(correct_tax, withheld);

    // вычет по процентам ипотеки копится по уплаченным за год процентам (до 3 000 000)
    RUB interest_room = d.interest_base_max - d.interest_base_used;
    RUB new_interest_base = std::min(d.interest_paid_last_year, interest_room);
    d.interest_base_used += new_interest_base;
    d.interest_left += percent_of(new_interest_base, d.ndfl_percent);

    RUB limit = std::min(withheld, percent_of(total_income, d.ndfl_percent));
    RUB refund = 0;
    refund += take_deduction(d.property_left, limit);
    refund += take_deduction(d.interest_left, limit);

    // вычет за лечение не переносится: 13% от расходов, не больше 120 000 в год
    RUB medical_left = percent_of(
        std::min(d.medical_paid_last_year, d.medical_base_max), d.ndfl_percent);
    refund += take_deduction(medical_left, limit);

    d.refund_to_pay += refund;
    d.total_refunded += refund;
}

// имущественный вычет: 13% от стоимости до 2 000 000 (максимум 260 000), возвращается частями
void ilya_property_deduction_start() {
    Deduction& d = ilya.deductions;

    RUB base = std::min(ilya.housing.mortgage_start_cost, d.property_base_max);
    d.property_left = percent_of(base, d.ndfl_percent);
}

// налог на имущество и транспортный налог платятся до 1 декабря
void ilya_property_tax(const int year, const int month) {
    if (month != 11) return;
    if (!owns_flat()) return;
    if (ilya.housing.mortgage_start_year >= year) return;

    const RUB property_tax_per_10000 = 7;           // 0.1% от 70% стоимости квартиры

    ilya.expenses.property_tax =
        ilya.housing.mortgage_start_cost * 7 / 10 * property_tax_per_10000 / 10'000;
}

void ilya_transport_tax(const int month) {
    if (month != 11) return;
    if (!ilya.transport.has_car) return;

    const RUB cheap_car_tax = 3'000;
    const RUB expensive_car_tax = 9'000;

    ilya.expenses.transport_tax =
        ilya.transport.has_expensive_car ? expensive_car_tax : cheap_car_tax;
}

// НДФЛ с зарплаты и подработки считается отдельно у каждого работодателя
void ilya_salary_tax() {
    ilya.expenses.income_tax =
        withhold_tax(ilya.taxes.main_job, ilya.income.salary)
        + withhold_tax(ilya.taxes.side_job, ilya.income.side_job);
}

// налоговые платежи месяца
void ilya_tax_expenses(const int year, const int month) {
    ilya_salary_tax();

    // доплата по декларации — до 15 июля
    if (month == 7) {
        ilya.expenses.tax_declaration = ilya.deductions.extra_tax_to_pay;
        ilya.deductions.extra_tax_to_pay = 0;
    }

    ilya_property_tax(year, month);
    ilya_transport_tax(month);
}

/////////////////////////////////////////////////////////////////////////
// ДОХОДЫ
/////////////////////////////////////////////////////////////////////////

void ilya_parents_support(const int year, const int month) {
    if (year == 2024 and month == 5) {
        ilya.parents_support = 20'000;
    }
    if (year == 2026 and month == 9) {
        ilya.parents_support = 0;
    }
    ilya.income.parents_support = ilya.parents_support;
}

void ilya_scholarship(const int year, const int month) {
    if (year == 2024 and month == 9) {
        ilya.scholarship = 6'000;
    }
    if (year == 2026 and month == 9) {
        ilya.scholarship = 8'000;
    }
    if (year == 2028 and month == 5) {
        ilya.scholarship = 0;
    }
    ilya.income.scholarship = ilya.scholarship;
}

RUB profession_salary(const int level) {
    for (const SalaryTable& row : SALARIES) {
        if (ilya.profession != row.profession) continue;
        if (level == 1) return row.junior;
        if (level == 2) return row.middle;
        return row.senior;
    }
    return 0;
}

void ilya_salary(const int year, const int month) {
    if (year == 2028 and month == 9) {
        ilya.salary = profession_salary(1);
    }
    if (year == 2029 and month == 9) {
        ilya.salary = profession_salary(2);
    }
    if (year == 2031 and month == 9) {
        ilya.salary = profession_salary(3);
    }

    // в месяц болезни зарплата меньше на 10%, сама ставка не меняется
    ilya.income.salary = sub_floor(ilya.salary, ilya.health.salary_cut);
}

// подработка — это второй работодатель; в болезнь и при своём деле её нет
void ilya_side_job() {
    ilya.income.side_job = 0;

    bool needs_money = ilya.cash < ilya.base_spend || !ilya.housing.has_apartment;
    bool has_own_business = ilya.cakes.stage >= CakeStage::SELF_EMPLOYED;
    ilya.has_side_job = needs_money && !ilya.health.is_sick && !has_own_business;

    if (ilya.side_job_length >= 3) {
        ilya.side_job_max = RUB(ilya.side_job_max * 1.05);
        ilya.side_job_length = 0;
    }

    if (ilya.has_side_job) {
        std::uniform_int_distribution<RUB> dist(10'000, ilya.side_job_max);
        ilya.income.side_job = dist(get_gen());
        ilya.side_job_length++;
    }
    else {
        ilya.side_job_length = 0;
    }
}

// гранты на науку не облагаются НДФЛ (п. 6 ст. 217 НК РФ)
void ilya_grant(const int year, const int month) {
    ilya.income.grant = 0;

    bool after_graduation = (year > 2028 || (year == 2028 && month >= 9));
    bool right_month = (month == 4 || month == 10);
    bool right_profession =
        (ilya.profession == "professor" || ilya.profession == "theoretical physicist");

    if (!(after_graduation && right_month && right_profession)) return;

    if (year < ilya.grant.cooldown_year) return;
    if (year == ilya.grant.cooldown_year
        && month < ilya.grant.cooldown_month) return;

    bool got_huge = success(17, 0);
    bool got_small = success(10, 0);

    if (got_huge) {
        ilya.income.grant = ilya.grant.huge;
    }
    else if (got_small) {
        ilya.income.grant = ilya.grant.small;
    }
    else {
        return;
    }

    ilya.grant.cooldown_year = year + 1;
    ilya.grant.cooldown_month = month;
}

// проценты на остаток; выше необлагаемого лимита идут в декларацию
void ilya_deposit_interest() {
    const double deposit_monthly_rate = 0.006;      // ~7% годовых на остаток

    ilya.income.deposit_interest = RUB(ilya.cash * deposit_monthly_rate);
    ilya.taxes.interest_ytd += ilya.income.deposit_interest;
}

// вычеты за прошлый год приходят в июне после камеральной проверки
void ilya_tax_refund(const int month) {
    if (month != 6) return;

    ilya.income.tax_refund = ilya.deductions.refund_to_pay;
    ilya.deductions.refund_to_pay = 0;
}

/////////////////////////////////////////////////////////////////////////
// ЗДОРОВЬЕ
/////////////////////////////////////////////////////////////////////////

// болезнь: шанс заболеть растёт с каждым здоровым месяцем.
// если заболел — платит за лечение и теряет 10% зарплаты в этом месяце.
void ilya_health() {
    ilya.health.health_cost = 0;
    ilya.health.salary_cut = 0;

    if (ilya.health.is_sick) {
        ilya.health.is_sick = false;
        ilya.health.months_healthy = 0;
        return;
    }

    double chance_percent = 2.0 + 1.0 * ilya.health.months_healthy;
    if (chance_percent > 60.0) chance_percent = 60.0;

    // здоровье не зависит от профессии — используем общий генератор
    std::uniform_real_distribution<double> dist(0.0, 100.0);
    double roll = dist(get_gen_shared());

    if (roll < chance_percent) {
        ilya.health.is_sick = true;
        ilya.health.sickness_count++;
        ilya.health.months_healthy = 0;
        ilya.health.health_cost = ilya.health.health_cost_base;
        ilya.health.salary_cut = percent_of(ilya.salary, 10);
    }
    else {
        ilya.health.months_healthy++;
        ilya.health.health_cost_base = RUB(ilya.health.health_cost_base * 1.003);
    }
}

// расходы на лечение копятся для социального вычета
void ilya_health_expenses() {
    ilya.expenses.health = ilya.health.health_cost;
    ilya.deductions.medical_paid_ytd += ilya.health.health_cost;
}

/////////////////////////////////////////////////////////////////////////
// ОБЫЧНЫЕ РАСХОДЫ
/////////////////////////////////////////////////////////////////////////

void ilya_food() {
    std::uniform_real_distribution<double> dist_inf(0.2, 0.5);
    double inflation = dist_inf(get_gen_shared());
    ilya.food.min = RUB(ilya.food.min * (100.0 + inflation) / 100.0);
    ilya.food.max = RUB(ilya.food.max * (100.0 + inflation) / 100.0);

    std::uniform_int_distribution<RUB> range(ilya.food.min, ilya.food.max);
    ilya.food.amount = range(get_gen_shared());
    ilya.expenses.food = ilya.food.amount;
}

void ilya_dormitory(const int year, const int month) {
    if (year == 2024 && month == 9) {
        ilya.housing.live_in_dormitory = true;
        ilya.housing.dormitory = 4'000;
    }
    if (year == 2028 && month == 5) {
        ilya.housing.live_in_dormitory = false;
        ilya.housing.dormitory = 0;
    }
    ilya.expenses.dormitory = ilya.housing.dormitory;
}

void ilya_entertainment() {
    std::uniform_real_distribution<double> dist_inf(0.5, 2.0);
    double inflation = dist_inf(get_gen_shared());
    ilya.entertainment.min = RUB(ilya.entertainment.min * (100.0 + inflation) / 100.0);
    ilya.entertainment.max = RUB(ilya.entertainment.max * (100.0 + inflation) / 100.0);

    std::uniform_int_distribution<RUB> range(ilya.entertainment.min, ilya.entertainment.max);
    ilya.entertainment.amount = range(get_gen_shared());
    ilya.expenses.entertainment = ilya.entertainment.amount;
}

void ilya_clothes() {
    std::uniform_real_distribution<double> dist_inf(0.1, 0.4);
    double inflation = dist_inf(get_gen_shared());
    ilya.clothes.min = RUB(ilya.clothes.min * (100.0 + inflation) / 100.0);
    ilya.clothes.max = RUB(ilya.clothes.max * (100.0 + inflation) / 100.0);

    ilya.clothes.amount = 0;
    if (success_shared(18, 0)) {
        std::uniform_int_distribution<RUB> range(ilya.clothes.min, ilya.clothes.max);
        ilya.clothes.amount = range(get_gen_shared());
    }
    ilya.expenses.clothes = ilya.clothes.amount;
}

void ilya_utilities() {
    std::uniform_real_distribution<double> dist_inf(0.1, 0.3);
    double inflation = dist_inf(get_gen_shared());
    ilya.utilities.base = RUB(ilya.utilities.base * (100.0 + inflation) / 100.0);

    if (ilya.housing.live_in_dormitory) {
        // общежитие: коммуналка включена в 4 000
        ilya.utilities.amount = 0;
    }
    else if (owns_flat()) {
        // своя квартира: полная коммуналка
        ilya.utilities.amount = ilya.utilities.base;
    }
    else if (ilya.housing.has_rent) {
        // аренда: половина (мелкий ремонт, счётчики)
        ilya.utilities.amount = ilya.utilities.base / 2;
    }
    else {
        // живёт с родителями — ничего не платит
        ilya.utilities.amount = 0;
    }
    ilya.expenses.utilities = ilya.utilities.amount;
}

void ilya_living_expenses(const int year, const int month) {
    ilya_food();
    ilya_dormitory(year, month);
    ilya_entertainment();
    ilya_clothes();
    ilya_utilities();
}

/////////////////////////////////////////////////////////////////////////
// ЖИЛЬЁ: ИПОТЕКА ИЛИ АРЕНДА
/////////////////////////////////////////////////////////////////////////

// аннуитетный платёж: debt * r / (1 - (1 + r)^-n)
RUB annuity_payment(const RUB debt, const double rate, const int months) {
    double k = std::pow(1.0 + rate, months);
    return RUB(debt * rate * k / (k - 1.0));
}

// стоимость квартиры растёт раз в год, пока ипотека не взята
// (случайное число берём всегда, чтобы общий генератор не рассинхронизировался)
void ilya_apartment_cost(const int month) {
    std::uniform_real_distribution<double> dist_inf(6.0, 12.0);
    double percent = dist_inf(get_gen_shared());

    if (month == 1 && !ilya.housing.has_mortgage) {
        ilya.housing.apartment_cost =
            RUB(ilya.housing.apartment_cost * (100.0 + percent) / 100.0);
    }
}

// попытка взять ипотеку или снять квартиру
void ilya_try_mortgage(const int year, const int month) {
    if (ilya.housing.has_mortgage || ilya.housing.has_apartment) return;

    RUB first_payment = ilya.housing.apartment_cost / 5;   // 20% стоимости
    RUB needed = first_payment + ilya.base_spend;

    if (ilya.cash >= needed && !ilya.housing.live_in_dormitory && !has_debts()) {
        ilya.cash -= first_payment;
        ilya.housing.mortgage_debt = ilya.housing.apartment_cost - first_payment;
        ilya.housing.mortgage_payment = annuity_payment(
            ilya.housing.mortgage_debt, ilya.housing.mortgage_monthly_rate,
            ilya.housing.mortgage_months);
        ilya.housing.has_mortgage = true;
        ilya.housing.has_rent = false;
        ilya.housing.rent = 0;
        ilya.housing.mortgage_start_cost = ilya.housing.apartment_cost;
        ilya.housing.mortgage_start_month = month;
        ilya.housing.mortgage_start_year = year;

        ilya_property_deduction_start();

        // переезд в свою квартиру — техника нужна заново
        ilya.appliances.needs_appliances = true;
        for (Appliance* item : { &ilya.appliances.kettle, &ilya.appliances.iron,
            &ilya.appliances.microwave, &ilya.appliances.vacuum_cleaner,
            &ilya.appliances.stove, &ilya.appliances.fridge }) {
            item->year = 0;
            item->month = 0;
        }
    }
    else if (!ilya.housing.has_rent
        && (year > 2028 || (year == 2028 && month >= 6))) {
        // не хватает — снимает квартиру (общежитие освобождается в мае 2028)
        ilya.housing.rent = 30'000;
        ilya.housing.has_rent = true;
    }

    if (ilya.housing.has_rent && month == 1) ilya.housing.rent += 3'000;
}

// платёж по ипотеке; если хватает денег с запасом — гасит остаток досрочно
void ilya_mortgage_payment() {
    ilya.expenses.mortgage = 0;
    if (!ilya.housing.has_mortgage) return;

    RUB interest = RUB(ilya.housing.mortgage_debt * ilya.housing.mortgage_monthly_rate);
    RUB full_payoff = ilya.housing.mortgage_debt + interest;
    ilya.deductions.interest_paid_ytd += interest;

    if (full_payoff <= ilya.housing.mortgage_payment
        || ilya.cash >= full_payoff + ilya.base_spend) {
        ilya.expenses.mortgage = full_payoff;
        ilya.housing.mortgage_debt = 0;
        ilya.housing.has_mortgage = false;
        ilya.housing.has_apartment = true;
    }
    else {
        ilya.expenses.mortgage = ilya.housing.mortgage_payment;
        ilya.housing.mortgage_debt -= ilya.housing.mortgage_payment - interest;
    }
}

void ilya_housing_expenses() {
    ilya_mortgage_payment();
    ilya.expenses.rent = ilya.housing.has_rent ? ilya.housing.rent : 0;
}

/////////////////////////////////////////////////////////////////////////
// ТЕХНИКА
/////////////////////////////////////////////////////////////////////////

// покупка ноутбука в начале обучения в вузе
void ilya_laptop_buy(const int year, const int month) {
    ilya.laptop.expense = 0;

    if (year == 2024 && month == 9) {
        ilya.laptop.expense = ilya.laptop.cost;
        ilya.laptop.year = year;
        ilya.laptop.month = month;
    }
}

// поломка ноутбука
void ilya_laptop_breakdown(const int year, const int month) {
    ilya.laptop.cost = RUB(ilya.laptop.cost * 1.001);

    // ноутбук ещё не куплен — ломаться нечему
    if (ilya.laptop.year == 0 && ilya.laptop.month == 0) return;

    int difficulty = 19;

    bool in_IT_sphere =
        (year > 2028 || (year == 2028 && month >= 9)) &&
        (ilya.profession == "programmer" || ilya.profession == "web/game designer");
    bool in_tech_sphere =
        (year > 2028 || (year == 2028 && month >= 9)) &&
        (ilya.profession == "engineer" || ilya.profession == "theoretical physicist");

    int repair_bonus = in_tech_sphere ? 4 : 0;

    if (in_IT_sphere) {
        bool roll1 = success(difficulty, 0);
        bool roll2 = success(difficulty, 0);
        if (!(roll1 || roll2)) return;
    }
    else {
        if (!success(difficulty, 0)) return;
    }

    int months_worked = (year - ilya.laptop.year) * 12 + (month - ilya.laptop.month);

    if (months_worked < 12) {
        // гарантия: получает новый бесплатно
        ilya.laptop.year = year;
        ilya.laptop.month = month;
        return;
    }

    if (success(15, repair_bonus)) {
        return;
    }

    ilya.laptop.expense = ilya.laptop.cost;
    ilya.laptop.year = year;
    ilya.laptop.month = month;
}

// поломка любого прибора: гарантия, самостоятельный ремонт, сервис, покупка нового
void appliance_breakdown(Appliance& item, const int year, const int month) {
    item.expense = 0;
    item.cost = RUB(item.cost * 1.005);

    // прибор ещё не куплен — ломаться нечему
    if (item.year == 0 && item.month == 0) return;

    int months_used = (year - item.year) * 12 + (month - item.month);
    if (months_used < 0) months_used = 0;

    double break_chance_percent = 0.5 + 0.05 * months_used;

    std::uniform_real_distribution<double> dist_break_chance(0.0, 100.0);
    double roll = dist_break_chance(get_gen());
    if (roll >= break_chance_percent) return;

    // гарантия 12 месяцев — замена бесплатно
    if (months_used < 12) {
        item.year = year;
        item.month = month;
        return;
    }

    int fix_bonus = (ilya.profession == "engineer") ? 3 : 0;
    if (success(16, fix_bonus)) {
        return;
    }

    if (success(14, 0)) {
        // сервис починил — платит 30% от цены
        item.expense = percent_of(item.cost, 30);
        return;
    }

    // сервис не починил — покупает новый
    item.expense = item.cost;
    item.year = year;
    item.month = month;
}

std::array<Appliance*, 6> home_appliances() {
    return { &ilya.appliances.kettle, &ilya.appliances.iron, &ilya.appliances.microwave,
        &ilya.appliances.vacuum_cleaner, &ilya.appliances.stove, &ilya.appliances.fridge };
}

// при аренде техника хозяйская — она не ломается и не оплачивается жильцом
void ilya_appliances_breakdown(const int year, const int month) {
    for (Appliance* item : home_appliances()) {
        item->expense = 0;
        if (!owns_flat()) continue;
        appliance_breakdown(*item, year, month);
        ilya.expenses.appliances += item->expense;
    }
}

// покупка техники при переезде в свою квартиру (по мере появления денег)
void ilya_appliances_buy(const int year, const int month) {
    if (!ilya.appliances.needs_appliances) return;

    for (Appliance* item : home_appliances()) {
        if (item->year != 0) continue;
        if (ilya.cash <= ilya.base_spend * 3 / 2 || ilya.cash < item->cost) return;

        pay(item->cost);
        item->year = year;
        item->month = month;
    }
    ilya.appliances.needs_appliances = false;
}

void ilya_equipment_expenses(const int year, const int month) {
    ilya_laptop_buy(year, month);
    ilya_laptop_breakdown(year, month);
    ilya.expenses.laptop = ilya.laptop.expense;

    ilya_appliances_breakdown(year, month);
}

/////////////////////////////////////////////////////////////////////////
// ПОМОЩЬ РОДИТЕЛЕЙ
/////////////////////////////////////////////////////////////////////////

// если в конце месяца есть долг, Илья может попросить у родителей
// не больше 100 000, чтобы погасить долг.
void ilya_ask_parents() {
    if (ilya.debt == 0) return;

    RUB request = std::min<RUB>(ilya.debt, 100'000);

    ilya.debt_to_parents += request;
    ilya.debt -= request;
}

// если cash > 2 * base_spend — возвращает родителям часть долга
void ilya_repay_parents() {
    if (ilya.debt_to_parents == 0) return;
    if (ilya.cash <= ilya.base_spend * 2) return;

    RUB can_pay = ilya.cash - ilya.base_spend * 2;
    RUB to_pay = std::min(can_pay, ilya.debt_to_parents);

    ilya.cash -= to_pay;
    ilya.debt_to_parents -= to_pay;
}

// счетчик месяцев в долгу (в том числе перед родителями)
void ilya_count_debt_months() {
    if (has_debts()) {
        ilya.months_in_debt++;
    }
}

/////////////////////////////////////////////////////////////////////////
// ПИТОМЕЦ
/////////////////////////////////////////////////////////////////////////

// покупка питомца: только когда есть своя квартира и нет долгов.
void ilya_pet_buy() {
    ilya.pet.buy = 0;
    if (ilya.pet.has_pet) return;
    if (has_debts()) return;
    if (!ilya.housing.has_apartment) return;

    RUB buy_cost = 5'000;
    if (ilya.cash < buy_cost + ilya.base_spend * 2) return;

    // случайный выбор: кошка или собака
    std::uniform_int_distribution<int> dist_choice(0, 1);
    int choice = dist_choice(get_gen());

    ilya.pet.buy = buy_cost;
    ilya.pet.has_pet = true;
    ilya.pet.age_months = 0;
    ilya.pet.last_vet_year = 0;
    ilya.pet.total++;

    if (choice == 0) {
        ilya.pet.type = "cat";
        ilya.pet.lifespan_months = 180;
        ilya.pet.danger_age_months = 144;
        ilya.pet.food_base = 3'000;
    }
    else {
        ilya.pet.type = "dog";
        ilya.pet.lifespan_months = 144;
        ilya.pet.danger_age_months = 108;
        ilya.pet.food_base = 5'000;
    }
}

void ilya_pet_food() {
    ilya.pet.food = 0;
    if (!ilya.pet.has_pet) return;

    std::uniform_real_distribution<double> dist_inf(0.2, 0.5);
    double inflation = dist_inf(get_gen());
    ilya.pet.food_base = RUB(ilya.pet.food_base * (100.0 + inflation) / 100.0);

    ilya.pet.food = ilya.pet.food_base;
}

void ilya_pet_vet(const int year) {
    ilya.pet.vet = 0;
    if (!ilya.pet.has_pet) return;

    // прививка раз в год
    if (year != ilya.pet.last_vet_year) {
        ilya.pet.vet += (ilya.pet.type == "cat") ? 3'000 : 5'000;
        ilya.pet.last_vet_year = year;
    }

    // базовый шанс болезни
    double chance_percent = 0.5 + 0.05 * (ilya.pet.age_months / 12.0);

    // резкое повышение в опасном возрасте
    if (ilya.pet.age_months >= ilya.pet.danger_age_months) {
        int months_over = ilya.pet.age_months - ilya.pet.danger_age_months;
        chance_percent += 3.0 * months_over;
    }

    std::uniform_real_distribution<double> dist(0.0, 100.0);
    if (dist(get_gen()) < chance_percent) {
        ilya.pet.vet += 10'000;
    }
}

void ilya_pet_age() {
    if (!ilya.pet.has_pet) return;

    ilya.pet.age_months++;

    // шанс смерти: базовый + добавка в опасном возрасте
    double death_chance_percent = 0.00001 * ilya.pet.age_months * 100.0;

    if (ilya.pet.age_months >= ilya.pet.danger_age_months) {
        int months_over = ilya.pet.age_months - ilya.pet.danger_age_months;
        death_chance_percent += 1.0 + 2.0 * months_over;
    }

    // срок жизни исчерпан
    if (ilya.pet.age_months >= ilya.pet.lifespan_months) {
        death_chance_percent = 100.0;
    }

    std::uniform_real_distribution<double> dist(0.0, 100.0);
    if (dist(get_gen()) < death_chance_percent) {
        ilya.pet.has_pet = false;
        ilya.pet.age_months = 0;
    }
}

void ilya_pet_expenses(const int year) {
    ilya_pet_buy();
    ilya_pet_food();
    ilya_pet_vet(year);

    ilya.expenses.pet_buy = ilya.pet.buy;
    ilya.expenses.pet_food = ilya.pet.food;
    ilya.expenses.pet_vet = ilya.pet.vet;
}

/////////////////////////////////////////////////////////////////////////
// ТРАНСПОРТ
/////////////////////////////////////////////////////////////////////////

void ilya_transport(const int year, const int month) {
    ilya.transport.running = 0;
    ilya.transport.car = 0;

    // общественный транспорт
    if (!ilya.transport.has_car) {
        std::uniform_int_distribution<RUB> dist(
            ilya.transport.public_transport_min, ilya.transport.public_transport_max);
        ilya.transport.public_transport = dist(get_gen());

        // 2 раза в год (январь и июль) цена растёт на 10%
        if (month == 1 || month == 7) {
            ilya.transport.public_transport_min = RUB(ilya.transport.public_transport_min * 1.10);
            ilya.transport.public_transport_max = RUB(ilya.transport.public_transport_max * 1.10);
        }

        ilya.transport.running += ilya.transport.public_transport;
    }

    // обучение на права
    if (year == 2026 && month == 9) {
        ilya.transport.learning_to_drive = true;
        ilya.transport.lessons_months = 0;
    }

    if (ilya.transport.learning_to_drive) {
        ilya.transport.lessons_months++;
        ilya.transport.running += 40'000 / 3;

        if (ilya.transport.lessons_months >= 3) {
            ilya.transport.learning_to_drive = false;
        }
    }

    // сдача на права
    if (!ilya.transport.has_driving_license
        && !ilya.transport.learning_to_drive
        && year > 2026) {
        if (success(12, 0)) {
            ilya.transport.has_driving_license = true;
        }
    }
}

// записывает новую машину: цена уходит в расход месяца
void ilya_car_set(const bool expensive, const RUB price, const int year, const int month) {
    ilya.transport.car = price;
    ilya.transport.has_car = true;
    ilya.transport.has_expensive_car = expensive;
    ilya.transport.car_year = year;
    ilya.transport.car_month = month;
    ilya.transport.cars_total++;

    if (expensive) {
        ilya.transport.expensive_bought++;
    }
    else {
        ilya.transport.cheap_bought++;
    }
}

// покупка машины
void ilya_car_buy(const int year, const int month) {
    // апгрейд: дешёвую продаёт, покупает дорогую
    if (ilya.transport.has_car && !ilya.transport.has_expensive_car && !has_debts()) {
        RUB sale_price = ilya.transport.car_cost / 2;
        if (ilya.cash + sale_price >= ilya.transport.expensive_car_cost + ilya.base_spend * 6) {
            ilya.cash += sale_price;
            ilya.transport.cheap_sold++;

            // продажа машины дешевле 250 000 НДФЛ не облагается
            ilya_car_set(true, ilya.transport.expensive_car_cost, year, month);
            ilya.transport.gas = RUB(ilya.transport.gas * 1.5);
        }
        return;
    }

    if (ilya.transport.has_car) return;
    if (!ilya.transport.has_driving_license) return;
    if (has_debts()) return;

    // первая покупка машины
    if (ilya.cash >= ilya.transport.expensive_car_cost + ilya.base_spend * 6) {
        ilya_car_set(true, ilya.transport.expensive_car_cost, year, month);
        ilya.transport.gas = 5'000;
        return;
    }

    if (ilya.cash >= ilya.transport.car_cost + ilya.base_spend) {
        ilya_car_set(false, ilya.transport.car_cost, year, month);
        ilya.transport.gas = 5'000;
    }
}

void ilya_gas() {
    if (!ilya.transport.has_car) return;

    ilya.transport.gas = RUB(ilya.transport.gas * 1.015);
    ilya.transport.running += ilya.transport.gas;
}

void ilya_car_breakdown(const int year, const int month) {
    ilya.transport.car_repair = 0;
    ilya.transport.car_service_repair = 0;

    // инфляция стоимости дешёвой машины — каждый месяц
    ilya.transport.car_cost = RUB(ilya.transport.car_cost * 1.001);

    // инфляция стоимости дорогой машины — раз в несколько месяцев (цены общие для обеих симуляций)
    std::uniform_int_distribution<int> dist_month(1, 6);
    std::uniform_real_distribution<double> dist_inf(3.0, 7.0);
    int roll_month = dist_month(get_gen_shared());
    double percent = dist_inf(get_gen_shared());
    if (roll_month == 1) {
        ilya.transport.expensive_car_cost =
            RUB(ilya.transport.expensive_car_cost * (100.0 + percent) / 100.0);
    }

    if (!ilya.transport.has_car) return;

    int months_worked = (year - ilya.transport.car_year) * 12
        + (month - ilya.transport.car_month);

    // дорогая машина
    if (ilya.transport.has_expensive_car) {
        // гарантия 18 месяцев
        if (months_worked < 18) return;

        // базовый шанс поломки 0.1% + 0.01% за каждый месяц
        double break_chance_percent = 0.1 + 0.01 * months_worked;

        std::uniform_real_distribution<double> dist_break_chance(0.0, 100.0);
        if (dist_break_chance(get_gen()) >= break_chance_percent) return;

        // стоимость ремонта в сервисе
        RUB base_repair = ilya.transport.expensive_car_cost / 100;
        RUB extra = RUB(ilya.transport.expensive_car_cost * (months_worked - 18) / 800);
        ilya.transport.car_service_repair = base_repair + extra;
        return;
    }

    // дешевая машина: шанс поломки 1% + 0.1% за каждый месяц эксплуатации
    double break_chance_percent = 1.0 + 0.1 * months_worked;

    std::uniform_real_distribution<double> dist_break_chance(0.0, 100.0);
    if (dist_break_chance(get_gen()) >= break_chance_percent) return;

    // пытается починить сам
    int repair_bonus = (ilya.profession == "engineer") ? 3 : 0;
    if (success(17, repair_bonus)) {
        return;
    }

    // не смог починить — покупает новую
    ilya.transport.car_repair = ilya.transport.car_cost;
    ilya.transport.cheap_bought++;
    ilya.transport.cars_total++;
    ilya.transport.car_year = year;
    ilya.transport.car_month = month;
}

// продажа машины при долге
void ilya_car_sell_for_debt(const int year, const int month) {
    if (!ilya.transport.has_car) return;
    if (ilya.transport.has_expensive_car) return;   // дорогую машину не продаём
    if (ilya.debt <= 100'000) return;

    // не продаём машину в первые 3 месяца после покупки
    int months_worked = (year - ilya.transport.car_year) * 12
        + (month - ilya.transport.car_month);
    if (months_worked < 3) return;

    ilya.transport.cheap_sold++;
    ilya.transport.has_car = false;
    ilya.transport.has_expensive_car = false;
    ilya.transport.gas = 0;

    earn(ilya.transport.car_cost / 2);
}

void ilya_transport_expenses(const int year, const int month) {
    ilya_car_breakdown(year, month);
    ilya_transport(year, month);
    ilya_car_buy(year, month);
    ilya_gas();

    ilya.expenses.transport_running = ilya.transport.running;
    ilya.expenses.car_purchase = ilya.transport.car;
    ilya.expenses.car_repair = ilya.transport.car_repair + ilya.transport.car_service_repair;
}

/////////////////////////////////////////////////////////////////////////
// ТОРТЫ НА ДОМУ: ЦЕНЫ И ОБОРУДОВАНИЕ
/////////////////////////////////////////////////////////////////////////

// ингредиенты и цены на торты дорожают как еда (общий генератор, каждый месяц)
void ilya_cake_prices() {
    CakeBusiness& c = ilya.cakes;

    std::uniform_real_distribution<double> dist_inf(0.2, 0.6);
    double inflation = dist_inf(get_gen_shared());

    c.ingredients_per_cake = RUB(c.ingredients_per_cake * (100.0 + inflation) / 100.0);
    c.packaging_per_cake = RUB(c.packaging_per_cake * (100.0 + inflation) / 100.0);
    c.price_min = RUB(c.price_min * (100.0 + inflation) / 100.0);
    c.price_max = RUB(c.price_max * (100.0 + inflation) / 100.0);
}

// сколько тортов Илья успевает испечь за месяц, не бросая основную работу
int ilya_cake_capacity() {
    CakeBusiness& c = ilya.cakes;

    // болеет — заказы не выполняет
    if (ilya.health.is_sick) return 0;

    int capacity = 6;
    if (c.pro_mixer.year != 0) capacity += 6;
    if (c.oven_cabinet.year != 0) capacity += 8;
    return capacity;
}

// сезонный спрос
int ilya_cake_season_percent(const int month) {
    if (month == 12) return 150;                    // Новый год
    if (month == 2 or month == 3) return 140;       // 23 февраля и 8 марта
    if (month == 5 or month == 6) return 130;       // выпускные и свадьбы
    if (month == 7 or month == 8) return 70;        // отпуска
    return 100;
}

// постоянные клиенты: часть уходит, остальные заказывают с вероятностью 60%
int ilya_cake_regular_orders() {
    CakeBusiness& c = ilya.cakes;

    int clients_left = 0;
    for (int i = 0; i < c.regular_clients; ++i) {
        if (!chance(3)) clients_left++;
    }
    c.regular_clients = clients_left;

    int orders = 0;
    for (int i = 0; i < c.regular_clients; ++i) {
        if (chance(60)) orders++;
    }
    return orders;
}

// новые клиенты приходят по сарафанному радио и с рекламы
int ilya_cake_new_orders(const int month) {
    CakeBusiness& c = ilya.cakes;

    int min_orders = 0;
    int max_orders = 2;

    if (c.stage == CakeStage::SELF_EMPLOYED) {
        min_orders = 1;
        max_orders = 4 + c.reputation / 25;
    }
    if (c.stage == CakeStage::SOLE_PROPRIETOR) {
        min_orders = 2;
        max_orders = 6 + c.reputation / 20;
    }
    if (c.ads_on) max_orders += 2;

    std::uniform_int_distribution<int> dist(min_orders, max_orders);
    return dist(get_gen()) * ilya_cake_season_percent(month) / 100;
}

// один торт: цена, ингредиенты, риск неудачи; новый клиент может стать постоянным
RUB ilya_cake_bake(const int price_percent, const bool is_new_client) {
    CakeBusiness& c = ilya.cakes;

    std::uniform_int_distribution<RUB> dist(c.price_min, c.price_max);
    RUB price = percent_of(dist(get_gen()), price_percent);
    c.costs += c.ingredients_per_cake + c.packaging_per_cake;

    // опыт помогает: каждые полгода практики +1 к проверке
    int skill_bonus = std::min(c.experience_months / 6, 5);

    if (!success(8, -skill_bonus)) {
        // торт испорчен: пересобирает заказ, деньги клиенту возвращает
        c.failed_orders++;
        c.costs += c.ingredients_per_cake;
        c.reputation = std::max(0, c.reputation - 2);
        return 0;
    }

    c.total_orders++;
    c.reputation = std::min(100, c.reputation + 1);

    if (is_new_client && chance(15 + c.reputation / 5)) {
        c.regular_clients++;
    }
    return price;
}

// выручка месяца
void ilya_cake_income(const int month) {
    CakeBusiness& c = ilya.cakes;

    c.revenue = 0;
    c.costs = 0;
    c.lost_orders = 0;

    ilya_cake_prices();
    if (c.stage == CakeStage::NONE) return;

    c.experience_months++;

    int cafe_orders = c.has_cafe_contract ? 8 : 0;
    int regular_orders = ilya_cake_regular_orders();
    int new_orders = ilya_cake_new_orders(month);
    int capacity = ilya_cake_capacity();

    // приоритет: контракт с кафе, затем постоянные, затем новые клиенты
    int cafe_done = std::min(cafe_orders, capacity);
    capacity -= cafe_done;
    int regular_done = std::min(regular_orders, capacity);
    capacity -= regular_done;
    int new_done = std::min(new_orders, capacity);

    c.lost_orders = cafe_orders + regular_orders + new_orders
        - cafe_done - regular_done - new_done;
    c.reputation = std::max(0, c.reputation - c.lost_orders / 3);

    // кафе берёт оптом со скидкой 35%
    for (int i = 0; i < cafe_done; ++i) c.revenue += ilya_cake_bake(65, false);
    for (int i = 0; i < regular_done; ++i) c.revenue += ilya_cake_bake(100, false);
    for (int i = 0; i < new_done; ++i) c.revenue += ilya_cake_bake(100, true);

    ilya.income.business = c.revenue;
    c.total_revenue += c.revenue;
    c.income_ytd += c.revenue;

    // до регистрации доход нигде не учтён — попадёт в декларацию
    if (c.stage == CakeStage::FRIENDS) {
        ilya.taxes.informal_ytd += c.revenue;
    }
}

// покупка оборудования: деньги уходят сразу
bool ilya_cake_buy(Appliance& item, const int year, const int month) {
    if (item.year != 0) return false;
    if (ilya.cash < item.cost + ilya.base_spend * 3) return false;

    pay(item.cost);
    ilya.cakes.investments += item.cost;
    item.year = year;
    item.month = month;
    return true;
}

// миксеры тоже ломаются; расходы на замену и ремонт идут в расходы бизнеса
void ilya_cake_equipment_breakdown(const int year, const int month) {
    CakeBusiness& c = ilya.cakes;

    appliance_breakdown(c.mixer, year, month);
    appliance_breakdown(c.pro_mixer, year, month);
    c.equipment = c.mixer.expense + c.pro_mixer.expense;
}

/////////////////////////////////////////////////////////////////////////
// ТОРТЫ НА ДОМУ: НАЛОГИ
/////////////////////////////////////////////////////////////////////////

// самозанятый: НПД 4% с каждого поступления, взносов нет
RUB ilya_cake_tax_npd() {
    const int npd_percent = 4;      // клиенты — физлица

    return percent_of(ilya.cakes.revenue, npd_percent);
}

// ИП на УСН «доходы» 6%: налог уменьшается на уплаченные страховые взносы (100%, т.к. сотрудников нет)
RUB ilya_cake_tax_usn() {
    CakeBusiness& c = ilya.cakes;

    const int usn_percent = 6;
    const RUB ip_fixed_insurance_year = 57'390;     // фиксированные взносы ИП за себя
    const RUB ip_extra_insurance_from = 300'000;    // +1% с дохода свыше этой суммы

    RUB fixed_month = ip_fixed_insurance_year / 12;
    RUB extra_total = percent_of(sub_floor(c.income_ytd, ip_extra_insurance_from), 1);
    RUB extra_now = sub_floor(extra_total, c.insurance_extra_ytd);

    c.insurance_extra_ytd += extra_now;
    c.insurance = fixed_month + extra_now;
    c.insurance_ytd += c.insurance;

    RUB due_ytd = sub_floor(percent_of(c.income_ytd, usn_percent), c.insurance_ytd);
    RUB tax_now = sub_floor(due_ytd, c.usn_paid_ytd);
    c.usn_paid_ytd += tax_now;
    return tax_now;
}

void ilya_cake_tax() {
    CakeBusiness& c = ilya.cakes;

    c.tax = 0;
    c.insurance = 0;

    if (c.stage == CakeStage::SELF_EMPLOYED) {
        c.tax = ilya_cake_tax_npd();
    }
    if (c.stage == CakeStage::SOLE_PROPRIETOR) {
        c.tax = ilya_cake_tax_usn();
    }
    c.total_tax += c.tax + c.insurance;
}

// все расходы бизнеса за месяц
void ilya_cake_expenses(const int year, const int month) {
    CakeBusiness& c = ilya.cakes;

    c.ads = 0;
    c.accounting = 0;
    c.equipment = 0;
    c.tax = 0;
    c.insurance = 0;
    if (c.stage == CakeStage::NONE) return;

    ilya_cake_equipment_breakdown(year, month);
    ilya_cake_tax();

    if (c.ads_on) c.ads = 3'000;
    if (c.stage == CakeStage::SOLE_PROPRIETOR) c.accounting = 1'500;

    ilya.expenses.business = c.costs + c.ads + c.accounting
        + c.insurance + c.tax + c.equipment;
    c.total_expenses += ilya.expenses.business;

    // счётчик убыточных месяцев нужен, чтобы вовремя закрыть дело
    if (c.stage >= CakeStage::SELF_EMPLOYED) {
        if (ilya.expenses.business >= c.revenue) {
            c.months_unprofitable++;
        }
        else {
            c.months_unprofitable = 0;
        }
    }
}

/////////////////////////////////////////////////////////////////////////
// ТОРТЫ НА ДОМУ: РАЗВИТИЕ БИЗНЕСА
/////////////////////////////////////////////////////////////////////////

// старт: нужна квартира (не общежитие), нет долгов, деньги на миксер и инструменты
void ilya_cake_start(const int year, const int month) {
    CakeBusiness& c = ilya.cakes;

    if (c.closed) return;
    if (!lives_in_flat() || has_debts()) return;
    if (ilya.cash < c.mixer.cost + c.tools.cost + ilya.base_spend * 2) return;

    // решиться на дело можно не сразу
    if (!success(12, 0)) return;

    pay(c.mixer.cost + c.tools.cost);
    c.investments += c.mixer.cost + c.tools.cost;
    c.mixer.year = year;
    c.mixer.month = month;
    c.tools.year = year;
    c.tools.month = month;
    c.stage = CakeStage::FRIENDS;
}

// знакомых заказчиков стало достаточно — регистрируется самозанятым,
// стабильный доход — открывает ИП
void ilya_cake_grow_stage() {
    CakeBusiness& c = ilya.cakes;

    if (c.stage == CakeStage::FRIENDS
        && c.regular_clients >= 3 && c.total_orders >= 10) {
        c.stage = CakeStage::SELF_EMPLOYED;
    }

    if (c.stage == CakeStage::SELF_EMPLOYED) {
        if (c.revenue >= 40'000) {
            c.good_months++;
        }
        else {
            c.good_months = 0;
        }

        if (c.good_months >= 3 && c.reputation >= 40) {
            c.stage = CakeStage::SOLE_PROPRIETOR;
        }
    }
}

// профессиональное оборудование — когда не хватает мощности (были потерянные заказы)
void ilya_cake_upgrade(const int year, const int month) {
    CakeBusiness& c = ilya.cakes;

    if (c.stage < CakeStage::SELF_EMPLOYED || c.lost_orders == 0) return;

    if (c.pro_mixer.year == 0) {
        ilya_cake_buy(c.pro_mixer, year, month);
    }
    else if (c.stage == CakeStage::SOLE_PROPRIETOR) {
        ilya_cake_buy(c.oven_cabinet, year, month);
    }
}

// контракт с кафе даёт стабильные 8 тортов в месяц, но только ИП и при хорошей репутации
void ilya_cake_contracts() {
    CakeBusiness& c = ilya.cakes;

    if (c.stage == CakeStage::SOLE_PROPRIETOR && !c.has_cafe_contract
        && c.reputation >= 50 && chance(10)) {
        c.has_cafe_contract = true;
    }
    if (c.has_cafe_contract && c.reputation < 30) {
        c.has_cafe_contract = false;
    }
}

// реклама включается, пока мало постоянных клиентов и есть запас денег
void ilya_cake_ads() {
    CakeBusiness& c = ilya.cakes;

    c.ads_on = c.stage >= CakeStage::SELF_EMPLOYED
        && c.regular_clients < 10
        && ilya.cash > ilya.base_spend * 2;
}

// полгода убытков подряд — дело закрывается
void ilya_cake_close() {
    CakeBusiness& c = ilya.cakes;

    if (c.stage < CakeStage::SELF_EMPLOYED) return;
    if (c.months_unprofitable < 6) return;

    c.stage = CakeStage::NONE;
    c.closed = true;
    c.regular_clients = 0;
    c.has_cafe_contract = false;
    c.ads_on = false;
}

void ilya_cake_decisions(const int year, const int month) {
    if (ilya.cakes.stage == CakeStage::NONE) {
        ilya_cake_start(year, month);
        return;
    }

    ilya_cake_grow_stage();
    ilya_cake_upgrade(year, month);
    ilya_cake_contracts();
    ilya_cake_ads();
    ilya_cake_close();
}

/////////////////////////////////////////////////////////////////////////
// ДОХОДЫ, РАСХОДЫ, КЭШ
/////////////////////////////////////////////////////////////////////////

RUB total_income() {
    const Income& i = ilya.income;
    return i.scholarship + i.parents_support + i.salary + i.side_job + i.grant
        + i.deposit_interest + i.business + i.tax_refund;
}

RUB total_expenses() {
    const Expenses& e = ilya.expenses;
    return e.income_tax + e.tax_declaration + e.property_tax + e.transport_tax
        + e.mortgage + e.rent + e.food + e.dormitory + e.entertainment
        + e.clothes + e.utilities + e.health + e.laptop + e.appliances
        + e.car_purchase + e.car_repair + e.pet_buy + e.pet_food + e.pet_vet
        + e.transport_running + e.business;
}

// регулярные траты: по ним Илья решает, хватит ли денег на подработку, ипотеку, машину
void ilya_base_spend() {
    const Expenses& e = ilya.expenses;
    ilya.base_spend = e.income_tax + e.mortgage + e.rent + e.food + e.dormitory
        + e.entertainment + e.utilities + e.transport_running + e.pet_food;
}

// доходы за месяц (каждый источник отдельно)
void ilya_income(const int year, const int month) {
    ilya.income = Income();

    ilya_tax_new_year(month);
    ilya_tax_declaration(month);

    ilya_health();                       // болезнь влияет на зарплату и подработку
    ilya_parents_support(year, month);
    ilya_scholarship(year, month);
    ilya_salary(year, month);
    ilya_side_job();
    ilya_grant(year, month);
    ilya_deposit_interest();
    ilya_cake_income(month);
    ilya_tax_refund(month);
}

// расходы за месяц
void ilya_expenses(const int year, const int month) {
    ilya.expenses = Expenses();

    ilya_living_expenses(year, month);
    ilya_housing_expenses();
    ilya_equipment_expenses(year, month);
    ilya_transport_expenses(year, month);
    ilya_pet_expenses(year);
    ilya_health_expenses();
    ilya_tax_expenses(year, month);
    ilya_cake_expenses(year, month);
    ilya_base_spend();
}

// обновление бюджета за месяц и решения «по итогам месяца»
void ilya_cash(const int year, const int month) {
    earn(total_income());
    pay(total_expenses());

    const Expenses& e = ilya.expenses;
    ilya.taxes.total_paid += e.income_tax + e.tax_declaration + e.property_tax + e.transport_tax;

    ilya_appliances_buy(year, month);
    ilya_ask_parents();
    ilya_repay_parents();
    ilya_count_debt_months();
    ilya_car_sell_for_debt(year, month);
    ilya_apartment_cost(month);
    ilya_try_mortgage(year, month);
    ilya_pet_age();
    ilya_cake_decisions(year, month);
}

/////////////////////////////////////////////////////////////////////////

void ilya_init() {
    ilya.cash = 500'000;
    ilya.side_job_max = 50'000;
    ilya.food.min = 8'000;
    ilya.food.max = 12'000;
    ilya.entertainment.min = 8'000;
    ilya.entertainment.max = 10'000;
    ilya.clothes.min = 1'000;
    ilya.clothes.max = 3'000;
    ilya.utilities.base = 5'000;
    ilya.housing.apartment_cost = 5'000'000;
    ilya.laptop.cost = 80'000;
    ilya.health.health_cost_base = 10'000;
    ilya.appliances.kettle.cost = 3'000;
    ilya.appliances.stove.cost = 25'000;
    ilya.appliances.fridge.cost = 40'000;
    ilya.appliances.microwave.cost = 8'000;
    ilya.appliances.iron.cost = 4'000;
    ilya.appliances.vacuum_cleaner.cost = 15'000;
    ilya.grant.small = 50'000;
    ilya.grant.huge = 300'000;
    ilya.transport.public_transport_min = 2'000;
    ilya.transport.public_transport_max = 3'000;
    ilya.transport.car_cost = 200'000;
    ilya.transport.expensive_car_cost = 1'000'000;

    // торты
    ilya.cakes.mixer.cost = 25'000;
    ilya.cakes.tools.cost = 12'000;
    ilya.cakes.pro_mixer.cost = 80'000;
    ilya.cakes.oven_cabinet.cost = 45'000;
    ilya.cakes.price_min = 1'800;
    ilya.cakes.price_max = 3'500;
    ilya.cakes.ingredients_per_cake = 800;
    ilya.cakes.packaging_per_cake = 150;
}

/////////////////////////////////////////////////////////////////////////

void simulation() {
    // период симуляции
    const int start_year = 2024;
    const int start_month = 5;
    const int end_year = 2040;
    const int end_month = 9;

    int year = start_year, month = start_month;

    while (!(year == end_year && month == end_month)) {
        ilya_income(year, month);
        ilya_expenses(year, month);
        ilya_cash(year, month);

        ++month;
        if (month == 13) {
            ++year;
            month = 1;
        }
    }
}

/////////////////////////////////////////////////////////////////////////

// чистый капитал: деньги + квартира - долги
RUB ilya_net_worth() {
    RUB assets = ilya.cash;
    if (owns_flat()) {
        assets += ilya.housing.mortgage_start_cost;
    }
    RUB liabilities = ilya.debt + ilya.debt_to_parents + ilya.housing.mortgage_debt;
    return sub_floor(assets, liabilities);
}

const char* cake_stage_name(const CakeStage stage) {
    if (stage == CakeStage::FRIENDS) return "friends orders";
    if (stage == CakeStage::SELF_EMPLOYED) return "self-employed";
    if (stage == CakeStage::SOLE_PROPRIETOR) return "sole proprietor";
    return "none";
}

void print_cakes() {
    const CakeBusiness& c = ilya.cakes;

    printf("cake business: %s%s\n", cake_stage_name(c.stage), c.closed ? " (closed)" : "");
    if (c.experience_months == 0) return;

    printf("  months active: %d\n", c.experience_months);
    printf("  orders done: %d, failed: %d\n", c.total_orders, c.failed_orders);
    printf("  regular clients: %d, reputation: %d\n", c.regular_clients, c.reputation);
    printf("  cafe contract: %d\n", c.has_cafe_contract ? 1 : 0);
    printf("  investments (equipment): %llu\n", c.investments);
    printf("  revenue: %llu\n", c.total_revenue);
    printf("  expenses (incl. taxes): %llu\n", c.total_expenses);
    printf("  of them taxes and insurance: %llu\n", c.total_tax);
    printf("  profit: %lld\n", (long long)c.total_revenue - (long long)c.total_expenses
        - (long long)c.investments);
}

void print_taxes() {
    printf("total taxes paid (income tax, property, transport): %llu\n", ilya.taxes.total_paid);
    printf("tax deductions refunded: %llu\n", ilya.deductions.total_refunded);
    printf("property deduction not yet used: %llu\n", ilya.deductions.property_left);
}

void print() {
    printf("best exams: %s (%d), %s (%d), %s (%d)\n",
        exam_info.name1.c_str(), exam_info.score1,
        exam_info.name2.c_str(), exam_info.score2,
        exam_info.name3.c_str(), exam_info.score3);
    printf("chosen profession: %s\n", ilya.profession.c_str());
    printf("alternative profession: %s\n", ilya.alt_profession.c_str());
    printf("has mortgage %d\n", ilya.housing.has_mortgage ? 1 : 0);
    printf("has apartment (mortgage paid) %d\n", ilya.housing.has_apartment ? 1 : 0);
    printf("has rent %d\n", ilya.housing.has_rent ? 1 : 0);
    printf("has driving license %d\n", ilya.transport.has_driving_license ? 1 : 0);
    printf("has car %d\n", ilya.transport.has_car ? 1 : 0);

    printf("cars bought total: %d\n", ilya.transport.cars_total);
    printf("  cheap cars bought: %d\n", ilya.transport.cheap_bought);
    printf("  expensive cars bought: %d\n", ilya.transport.expensive_bought);
    printf("cheap cars sold: %d\n", ilya.transport.cheap_sold);
    printf("current car: %s\n",
        ilya.transport.has_car
        ? (ilya.transport.has_expensive_car ? "expensive" : "cheap")
        : "none");

    printf("months in debt: %d\n", ilya.months_in_debt);
    printf("debt to parents: %llu\n", ilya.debt_to_parents);

    printf("pets total: %d\n", ilya.pet.total);
    printf("has pet: %d\n", ilya.pet.has_pet ? 1 : 0);
    if (ilya.pet.has_pet) {
        printf("  pet type: %s\n", ilya.pet.type.c_str());
        printf("  pet age (months): %d\n", ilya.pet.age_months);
    }

    printf("sickness count: %d\n", ilya.health.sickness_count);
    printf("months healthy (last streak): %d\n", ilya.health.months_healthy);

    if (ilya.housing.mortgage_start_year != 0) {
        printf("mortgage taken: %02d.%d\n",
            ilya.housing.mortgage_start_month, ilya.housing.mortgage_start_year);
        printf("the apartment cost, when the mortgage was taken out: %llu\n",
            ilya.housing.mortgage_start_cost);
    }
    else {
        printf("mortgage was not taken\n");
    }

    print_taxes();
    print_cakes();

    printf("mortgage debt: %llu\n", ilya.housing.mortgage_debt);
    printf("debt: %llu\n", ilya.debt);
    printf("final cash: %llu\n", ilya.cash);
    printf("net worth (cash + apartment - debts): %llu\n", ilya_net_worth());
}

// запуск одной симуляции с заданной профессией
void run_simulation(const std::string& prof, const std::string& alt_prof, const char* title) {
    ilya = Person();
    ilya_init();
    ilya.profession = prof;
    ilya.alt_profession = alt_prof;

    gen_shared.seed(12345);
    simulation();

    printf("%s (profession: %s) ===\n", title, ilya.profession.c_str());
    print();
}

/////////////////////////////////////////////////////////////////////////

int main() {
    ilya_init();
    ilya_school_exam_results();

    // обе профессии запоминаем до того, как объект будет пересоздан
    std::string main_prof = ilya.profession;
    std::string main_alt = ilya.alt_profession;

    // СИМУЛЯЦИЯ 1: основная профессия
    run_simulation(main_prof, main_alt, "=== SIMULATION 1");

    // СИМУЛЯЦИЯ 2: альтернативная профессия
    printf("\n");
    run_simulation(main_alt, main_prof, "=== SIMULATION 2");

}