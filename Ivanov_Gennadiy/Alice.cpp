#include <iostream>
#include <random>
#include <math.h>


using RUB = unsigned long long int;
using namespace std;


random_device rd;
mt19937 global_rng(rd());


int get_random_int(int min, int max) {
    uniform_int_distribution<int> dist(min, max);
    return dist(global_rng);
}


bool chance(int percent) {
    return get_random_int(0, 99) < percent;
}


struct Person {
    int birth_year;
    int birth_month;
    int age;
    int months_lived;

    int health;
    bool is_alive;

    RUB start_cash;
    RUB cash;
    RUB salary;
    double salary_growth;

    RUB food_expense;
    RUB utility_expense;
    RUB heating_expense;
    double inflation;

    int ndfl;
    int food_nds;
    int utility_nds;

    RUB income_year;
    RUB expense_year;
    RUB ndfl_year;
    RUB nds_year;

    RUB total_income;
    RUB total_expense;
    RUB total_ndfl;
    RUB total_nds;

    // Сколько месяцев Алиса жила в плюс, в минус и в ноль.
    int surplus_months;
    int deficit_months;
    int balanced_months;
    RUB largest_surplus;
    RUB largest_deficit;
    int surplus_year;
    int surplus_month;
    int deficit_year;
    int deficit_month;

    RUB total_food;
    RUB total_utilities;
    RUB unpaid_bills;

    // Основная работа и подработки.
    bool has_job;
    bool has_side_job;
    int months_at_job;
    int months_worked;
    int months_unemployed;
    int next_review;
    int promotions;
    int dismissals;
    int side_months;
    RUB starting_salary;
    RUB side_salary;
    RUB total_side_income;

    // Базовые цены для питомцев указаны до НДС.
    bool has_dog;
    bool has_cat;
    int dog_month;
    int cat_month;
    int dog_next_visit;
    int cat_next_visit;
    int dog_visits;
    int cat_visits;
    RUB dog_food_price;
    RUB cat_food_price;
    RUB litter_price;
    RUB vet_price;
    int pet_nds;

    RUB total_dog_food;
    RUB total_cat_food;
    RUB total_litter;
    RUB total_dog_vet;
    RUB total_cat_vet;
    RUB total_pet_nds;

    // Аренда.
    bool is_renting;
    RUB rent;
    RUB rent_debt;
    RUB total_rent;
    int months_rented;
    int late_rent_months;

    // Покупка квартиры.
    RUB flat_price;
    RUB purchase_price;
    int purchase_month;
    int purchase_year;
    int deposit_percent;
    RUB down_payment;

    // Ипотека.
    int mortgage_term;
    int mortgage_rate;
    int mortgage_months;
    int payoff_month;
    RUB original_loan;
    RUB mortgage_debt;
    RUB monthly_principal;
    RUB total_principal;
    RUB total_interest;

    // Просрочки и годовые расходы.
    RUB overdue_interest;
    RUB overdue_principal;
    int late_mortgage_months;
    RUB housing_year;
    RUB unpaid_at_start;

    // Болезни и больничные.
    bool is_sick;
    int colds;
    int serious_cases;
    int sick_months;
    int sick_pay_percent;
    RUB total_sick_pay;
    RUB lost_salary;
    RUB cold_cost;
    RUB serious_cost;
    RUB treatment_cost;
    int illness_damage;
    RUB total_treatment;
    int missed_treatments;

    bool has_chronic_disease;
    RUB medicine_cost;
    RUB total_medicine;
    int missed_medicine;

    // Медицинская страховка и учебные ставки НДС.
    bool has_insurance;
    int coverage;
    RUB insurance_cost;
    int insurance_months;
    RUB total_insurance;
    RUB total_covered;
    int medical_nds;
    int service_nds;

    // Стресс и отдых.
    int stress;
    int max_stress;
    int high_stress_months;
    RUB psychologist_cost;
    int psychologist_visits;
    RUB total_psychologist;

    bool took_vacation;
    int vacations;
    int min_vacation_cost;
    int max_vacation_cost;
    RUB total_vacation;

    // Привычки.
    bool is_smoking;
    RUB smoking_expense;
    int smoking_months;
    int times_quit;
    RUB total_smoking;

    bool goes_to_gym;
    RUB gym_expense;
    int gym_months;
    RUB total_gym;

    // Курсы повышения квалификации.
    bool is_studying;
    int education_months;
    int completed_courses;
    int failed_exams;
    int study_breaks;
    RUB education_cost;
    RUB total_education;

    // Накопительный счёт.
    bool has_savings_account;
    int account_month;
    int savings_rate;
    RUB savings_balance;
    RUB total_deposits;
    RUB total_withdrawals;
    RUB total_bank_interest;
    RUB savings_for_flat;

    // Портфель акций.
    RUB investment_balance;
    RUB investment_income;
    RUB investment_loss;
    RUB total_purchases;
    RUB total_sales;
    int purchase_count;
    int sales_count;
    int market_crashes;

    // Пункт выдачи заказов.
    bool owns_pvz;
    bool pvz_closed;
    int pvz_open_month;
    int pvz_close_month;
    int pvz_months;
    int unprofitable_months;
    int pvz_repairs;
    int pvz_tax_rate;

    RUB pvz_setup;
    RUB pvz_rent;
    RUB pvz_salary;
    RUB pvz_utilities;
    int pvz_min_income;
    int pvz_max_income;
    int pvz_min_repair;
    int pvz_max_repair;

    RUB pvz_setup_paid;
    RUB pvz_income;
    RUB pvz_expense;
    RUB pvz_total_tax;
    RUB pvz_total_repairs;

    // Расходы для возврата НДФЛ за текущий год симуляции.
    RUB deductible_education;
    RUB deductible_medical;
    RUB deductible_interest;
    RUB total_refund;

    // Отношения с Бобом. Месяцы считаем от начала симуляции.
    bool has_partner;
    int meeting_month;
    int partner_months;
    RUB date_price;
    int dates;
    RUB total_dates;

    bool is_married;
    int wedding_month;
    int marriage_months;
    RUB wedding_price;
    RUB wedding_paid;

    // Боб ведёт свой бюджет и после свадьбы помогает семье.
    RUB personal_cost;
    RUB total_personal;
    RUB family_contribution;

    // Ожидание ребёнка и расходы в разном возрасте.
    int expected_birth;
    bool has_child;
    int child_birth_month;
    int child_age_months;
    RUB baby_equipment;
    RUB equipment_paid;
    RUB baby_cost;
    RUB kindergarten_cost;
    RUB preschool_cost;
    RUB total_child;
    int missed_child_bills;

    // В отпуске по уходу за ребёнком вместо оклада приходит пособие.
    bool on_maternity_leave;
    int maternity_months;
    int leave_duration;
    int benefit_percent;
    RUB monthly_benefit;
    RUB total_benefit;
    RUB total_salary;

    // Автомобиль и общественный транспорт.
    bool has_car;
    int car_purchase_month;
    int car_sale_month;
    RUB car_price;
    RUB car_paid;
    RUB car_value;
    RUB car_sale_income;
    RUB ticket_price;
    RUB fuel_cost;
    RUB service_cost;
    RUB total_tickets;
    RUB total_fuel;
    RUB total_service;
    RUB total_repairs;
    int repairs;
    int next_service;

    // Случайные события.
    RUB appliance_price;
    RUB gift_price;
    int bonuses;
    int gifts;
    int breakdowns;
    RUB total_bonus;
    RUB total_gifts;
    RUB total_appliances;
    RUB pending_repair;
};


struct Person alice;
struct Person bob;


void alice_init() {
    alice.birth_year = 2008;
    alice.birth_month = 9;
    alice.age = 18;
    alice.months_lived = 0;

    alice.health = 100;
    alice.is_alive = true;

    // Все суммы указаны в целых рублях.
    alice.start_cash = 90000;
    alice.cash = alice.start_cash;
    alice.salary = 55000;
    alice.salary_growth = 0.05;

    alice.food_expense = 15000;
    alice.utility_expense = 3900;
    alice.heating_expense = 1100;
    alice.inflation = 0.06;

    // Учебные ставки налогов в процентах.
    alice.ndfl = 13;
    alice.food_nds = 10;
    alice.utility_nds = 20;

    alice.income_year = 0;
    alice.expense_year = 0;
    alice.ndfl_year = 0;
    alice.nds_year = 0;

    alice.total_income = 0;
    alice.total_expense = 0;
    alice.total_ndfl = 0;
    alice.total_nds = 0;

    alice.surplus_months = 0;
    alice.deficit_months = 0;
    alice.balanced_months = 0;
    alice.largest_surplus = 0;
    alice.largest_deficit = 0;
    alice.surplus_year = 0;
    alice.surplus_month = 0;
    alice.deficit_year = 0;
    alice.deficit_month = 0;

    alice.total_food = 0;
    alice.total_utilities = 0;
    alice.unpaid_bills = 0;

    alice.has_job = true;
    alice.has_side_job = false;
    alice.months_at_job = 0;
    alice.months_worked = 0;
    alice.months_unemployed = 0;
    alice.next_review = 12;
    alice.promotions = 0;
    alice.dismissals = 0;
    alice.side_months = 0;
    alice.starting_salary = alice.salary;
    alice.side_salary = 15000;
    alice.total_side_income = 0;

    alice.has_dog = false;
    alice.has_cat = false;
    alice.dog_month = 0;
    alice.cat_month = 0;
    alice.dog_next_visit = 0;
    alice.cat_next_visit = 0;
    alice.dog_visits = 0;
    alice.cat_visits = 0;
    alice.dog_food_price = 3000;
    alice.cat_food_price = 1800;
    alice.litter_price = 700;
    alice.vet_price = 3000;
    alice.pet_nds = 20;

    alice.total_dog_food = 0;
    alice.total_cat_food = 0;
    alice.total_litter = 0;
    alice.total_dog_vet = 0;
    alice.total_cat_vet = 0;
    alice.total_pet_nds = 0;

    alice.is_renting = true;
    alice.rent = 20000;
    alice.rent_debt = 0;
    alice.total_rent = 0;
    alice.months_rented = 0;
    alice.late_rent_months = 0;

    alice.flat_price = 12000000;
    alice.purchase_price = 0;
    alice.purchase_month = 0;
    alice.purchase_year = 0;
    alice.deposit_percent = 20;
    alice.down_payment = 0;

    alice.mortgage_term = 180;
    alice.mortgage_rate = 9;
    alice.mortgage_months = 0;
    alice.payoff_month = 0;
    alice.original_loan = 0;
    alice.mortgage_debt = 0;
    alice.monthly_principal = 0;
    alice.total_principal = 0;
    alice.total_interest = 0;

    alice.overdue_interest = 0;
    alice.overdue_principal = 0;
    alice.late_mortgage_months = 0;
    alice.housing_year = 0;
    alice.unpaid_at_start = 0;

    alice.is_sick = false;
    alice.colds = 0;
    alice.serious_cases = 0;
    alice.sick_months = 0;
    alice.sick_pay_percent = 70;
    alice.total_sick_pay = 0;
    alice.lost_salary = 0;
    alice.cold_cost = 2000;
    alice.serious_cost = 15000;
    alice.treatment_cost = 0;
    alice.illness_damage = 0;
    alice.total_treatment = 0;
    alice.missed_treatments = 0;

    alice.has_chronic_disease = false;
    alice.medicine_cost = 1800;
    alice.total_medicine = 0;
    alice.missed_medicine = 0;

    alice.has_insurance = false;
    alice.coverage = 80;
    alice.insurance_cost = 3000;
    alice.insurance_months = 0;
    alice.total_insurance = 0;
    alice.total_covered = 0;
    alice.medical_nds = 10;
    alice.service_nds = 20;

    alice.stress = 10;
    alice.max_stress = 10;
    alice.high_stress_months = 0;
    alice.psychologist_cost = 3500;
    alice.psychologist_visits = 0;
    alice.total_psychologist = 0;

    alice.took_vacation = false;
    alice.vacations = 0;
    alice.min_vacation_cost = 30000;
    alice.max_vacation_cost = 100000;
    alice.total_vacation = 0;

    alice.is_smoking = false;
    alice.smoking_expense = 4000;
    alice.smoking_months = 0;
    alice.times_quit = 0;
    alice.total_smoking = 0;

    alice.goes_to_gym = false;
    alice.gym_expense = 2300;
    alice.gym_months = 0;
    alice.total_gym = 0;

    alice.is_studying = false;
    alice.education_months = 0;
    alice.completed_courses = 0;
    alice.failed_exams = 0;
    alice.study_breaks = 0;
    alice.education_cost = 6000;
    alice.total_education = 0;

    alice.has_savings_account = false;
    alice.account_month = 0;
    alice.savings_rate = 8;
    alice.savings_balance = 0;
    alice.total_deposits = 0;
    alice.total_withdrawals = 0;
    alice.total_bank_interest = 0;
    alice.savings_for_flat = 0;

    alice.investment_balance = 0;
    alice.investment_income = 0;
    alice.investment_loss = 0;
    alice.total_purchases = 0;
    alice.total_sales = 0;
    alice.purchase_count = 0;
    alice.sales_count = 0;
    alice.market_crashes = 0;

    alice.owns_pvz = false;
    alice.pvz_closed = false;
    alice.pvz_open_month = 0;
    alice.pvz_close_month = 0;
    alice.pvz_months = 0;
    alice.unprofitable_months = 0;
    alice.pvz_repairs = 0;
    alice.pvz_tax_rate = 6;

    alice.pvz_setup = 250000;
    alice.pvz_rent = 30000;
    alice.pvz_salary = 40000;
    alice.pvz_utilities = 5000;
    alice.pvz_min_income = 60000;
    alice.pvz_max_income = 140000;
    alice.pvz_min_repair = 5000;
    alice.pvz_max_repair = 20000;

    alice.pvz_setup_paid = 0;
    alice.pvz_income = 0;
    alice.pvz_expense = 0;
    alice.pvz_total_tax = 0;
    alice.pvz_total_repairs = 0;

    alice.deductible_education = 0;
    alice.deductible_medical = 0;
    alice.deductible_interest = 0;
    alice.total_refund = 0;

    alice.has_partner = false;
    alice.meeting_month = 0;
    alice.partner_months = 0;
    alice.date_price = 3000;
    alice.dates = 0;
    alice.total_dates = 0;

    alice.is_married = false;
    alice.wedding_month = 0;
    alice.marriage_months = 0;
    alice.wedding_price = 200000;
    alice.wedding_paid = 0;

    alice.personal_cost = 0;
    alice.total_personal = 0;
    alice.family_contribution = 0;

    alice.expected_birth = 0;
    alice.has_child = false;
    alice.child_birth_month = 0;
    alice.child_age_months = 0;
    alice.baby_equipment = 65000;
    alice.equipment_paid = 0;
    alice.baby_cost = 15000;
    alice.kindergarten_cost = 20000;
    alice.preschool_cost = 23000;
    alice.total_child = 0;
    alice.missed_child_bills = 0;

    alice.on_maternity_leave = false;
    alice.maternity_months = 0;
    alice.leave_duration = 18;
    alice.benefit_percent = 40;
    alice.monthly_benefit = 0;
    alice.total_benefit = 0;
    alice.total_salary = 0;

    alice.has_car = false;
    alice.car_purchase_month = 0;
    alice.car_sale_month = 0;
    alice.car_price = 450000;
    alice.car_paid = 0;
    alice.car_value = 0;
    alice.car_sale_income = 0;
    alice.ticket_price = 1800;
    alice.fuel_cost = 8000;
    alice.service_cost = 12000;
    alice.total_tickets = 0;
    alice.total_fuel = 0;
    alice.total_service = 0;
    alice.total_repairs = 0;
    alice.repairs = 0;
    alice.next_service = 0;

    alice.appliance_price = 9000;
    alice.gift_price = 5000;
    alice.bonuses = 0;
    alice.gifts = 0;
    alice.breakdowns = 0;
    alice.total_bonus = 0;
    alice.total_gifts = 0;
    alice.total_appliances = 0;
    alice.pending_repair = 0;
}


// Для Боба используем ту же структуру Person. У него свои зарплата,
// стаж и деньги. В таблицу Алисы попадает только его взнос в бюджет.
void bob_init() {
    bob = {};
    bob.birth_year = 2006;
    bob.birth_month = 5;
    bob.age = 20;
    bob.start_cash = 50000;
    bob.cash = bob.start_cash;
    bob.has_job = true;
    bob.starting_salary = 65000;
    bob.salary = bob.starting_salary;
    bob.salary_growth = 0.05;
    bob.ndfl = alice.ndfl;
    bob.personal_cost = 32000;
    bob.next_review = 12;
}


void bob_check_job() {
    if (!bob.has_job) {
        if (chance(40)) {
            bob.has_job = true;
            bob.salary = bob.starting_salary;
            bob.months_at_job = 0;
            bob.next_review = 12;
        }
        return;
    }

    if (bob.months_at_job >= 6 and chance(2)) {
        bob.has_job = false;
        ++bob.dismissals;
        return;
    }

    if (bob.months_at_job == bob.next_review) {
        if (chance(40)) {
            bob.salary += (bob.salary + 5) / 10;
            ++bob.promotions;
        }
        bob.next_review += 12;
    }
}


void bob_salary() {
    if (!bob.has_job) {
        ++bob.months_unemployed;
        return;
    }

    RUB tax = (bob.salary * bob.ndfl + 50) / 100;
    bob.cash += bob.salary - tax;
    bob.total_income += bob.salary;
    bob.total_ndfl += tax;
    bob.total_expense += tax;
    ++bob.months_at_job;
    ++bob.months_worked;
}


void bob_personal_expenses() {
    // До свадьбы Боб снимает жильё отдельно.
    RUB amount = bob.personal_cost;
    if (alice.is_married) {
        amount = amount * 60 / 100;
    }

    if (amount > bob.cash) {
        bob.unpaid_bills += amount - bob.cash;
        amount = bob.cash;
    }

    bob.cash -= amount;
    bob.total_personal += amount;
    bob.total_expense += amount;
}


void bob_support_family() {
    if (!alice.is_married) {
        return;
    }

    ++alice.marriage_months;
    RUB contribution = bob.salary * 40 / 100;

    if (alice.on_maternity_leave) {
        contribution = bob.salary * 55 / 100;
    }

    // В период безработицы Боб может помочь из своих накоплений.
    if (!bob.has_job) {
        contribution = contribution / 2;
    }
    if (contribution > bob.cash) {
        contribution = bob.cash;
    }

    bob.cash -= contribution;
    bob.family_contribution += contribution;
    bob.total_expense += contribution;

    alice.cash += contribution;
    alice.income_year += contribution;
}


void bob_month(int year, int month) {
    if (!alice.has_partner) {
        return;
    }

    bob.age = year - bob.birth_year;
    if (month < bob.birth_month) {
        --bob.age;
    }

    ++alice.partner_months;
    bob_check_job();
    bob_salary();
    bob_personal_expenses();
    bob_support_family();
}


void alice_receive_income(RUB income) {
    alice.cash += income;
    alice.income_year += income;

    // Работодатель удерживает НДФЛ с зарплаты.
    RUB tax = (income * alice.ndfl + 50) / 100;

    alice.cash -= tax;
    alice.ndfl_year += tax;
    alice.expense_year += tax;
}


// НДС уже входит в цену. Например, из 120 рублей при ставке 20 процентов
// на налог приходится 120 * 20 / 120 = 20 рублей.
RUB calculate_nds(RUB price, int percent) {
    int divisor = 100 + percent;
    return (price * percent + divisor / 2) / divisor;
}


// Для покупок питомца считаем полную цену до проверки кошелька.
RUB pet_price(RUB base) {
    RUB tax = (base * alice.pet_nds + 50) / 100;
    return base + tax;
}


RUB living_cost(int month) {
    RUB cost = alice.food_expense + alice.utility_expense;
    if (month >= 10 or month <= 3) {
        cost += alice.heating_expense;
    }
    return cost;
}


RUB pet_monthly_cost(bool dog, bool cat) {
    RUB cost = 0;
    if (dog) {
        cost += pet_price(alice.dog_food_price);
    }
    if (cat) {
        cost += pet_price(alice.cat_food_price);
        cost += pet_price(alice.litter_price);
    }
    return cost;
}


void alice_change_stress(int change) {
    alice.stress += change;

    if (alice.stress < 0) {
        alice.stress = 0;
    }
    if (alice.stress > 100) {
        alice.stress = 100;
    }
    if (alice.stress > alice.max_stress) {
        alice.max_stress = alice.stress;
    }
}


void alice_change_health(int change) {
    if (!alice.is_alive) {
        return;
    }

    alice.health += change;

    if (alice.health > 100) {
        alice.health = 100;
    }
    if (alice.health <= 0) {
        alice.health = 0;
        alice.is_alive = false;
    }
}


// Каждый месяц проверяем риск новой болезни до начисления зарплаты.
int alice_disease_chance() {
    int risk = 5;

    if (alice.stress > 70) {
        risk += 12;
    }
    if (alice.is_smoking) {
        risk += 5;
    }
    if (alice.health < 50) {
        risk += 5;
    }

    return risk;
}


void alice_disease() {
    alice.is_sick = chance(alice_disease_chance());
    alice.treatment_cost = 0;
    alice.illness_damage = 0;

    if (!alice.is_sick) {
        return;
    }

    alice_change_stress(10);

    if (chance(25)) {
        ++alice.serious_cases;
        alice.treatment_cost = alice.serious_cost;
        alice.illness_damage = 20;

        if (!alice.has_chronic_disease and chance(20)) {
            alice.has_chronic_disease = true;
        }
    }
    else {
        ++alice.colds;
        alice.treatment_cost = alice.cold_cost;
        alice.illness_damage = 5;
    }
}


void alice_find_job() {
    int probability = 30;
    if (alice.months_worked >= 12) {
        probability = 45;
    }

    probability += 10 * alice.completed_courses;
    if (chance(probability)) {
        alice.has_job = true;
        alice.months_at_job = 0;
        alice.next_review = 12;
        alice.salary = alice.starting_salary;
    }
}


void alice_check_job() {
    if (!alice.has_job) {
        alice_find_job();
        return;
    }

    if (alice.months_at_job >= 3 and chance(3)) {
        alice.has_job = false;
        alice.months_at_job = 0;
        ++alice.dismissals;
        alice_change_stress(25);
    }
}


void alice_salary() {
    if (!alice.has_job) {
        ++alice.months_unemployed;
        return;
    }

    if (alice.months_at_job == alice.next_review) {
        if (chance(50)) {
            alice.salary += (alice.salary + 5) / 10;
            ++alice.promotions;
            alice_change_stress(-10);
        }
        alice.next_review += 12;
    }

    RUB income = alice.salary;
    if (alice.is_sick) {
        income = (alice.salary * alice.sick_pay_percent + 50) / 100;
        ++alice.sick_months;
        alice.total_sick_pay += income;
        alice.lost_salary += alice.salary - income;
    }

    alice_receive_income(income);
    alice.total_salary += income;
    ++alice.months_at_job;
    ++alice.months_worked;
}


// Проценты за один месяц начисляются только на остаток основного долга.
// Например, при 9 процентах годовых с 100000 рублей получится 750 рублей.
RUB mortgage_interest(RUB debt) {
    return (debt * alice.mortgage_rate + 600) / 1200;
}


// Делим долг на равные части, округляя платёж вверх до рубля.
RUB mortgage_part(RUB debt) {
    return (debt + alice.mortgage_term - 1) / alice.mortgage_term;
}


RUB mortgage_principal_due() {
    RUB due = alice.overdue_principal + alice.monthly_principal;

    // Последний платёж может быть меньше обычного.
    if (due > alice.mortgage_debt) {
        due = alice.mortgage_debt;
    }

    return due;
}


RUB housing_bill() {
    if (alice.is_renting) {
        return alice.rent + alice.rent_debt;
    }

    if (alice.mortgage_debt == 0) {
        return 0;
    }

    RUB interest = mortgage_interest(alice.mortgage_debt);
    return mortgage_principal_due() + interest + alice.overdue_interest;
}


// Списываем только доступную сумму. Остаток счёта переносится на следующий месяц.
RUB alice_pay_housing(RUB amount) {
    RUB paid = amount;
    if (paid > alice.cash) {
        paid = alice.cash;
    }

    alice.cash -= paid;
    alice.expense_year += paid;
    alice.housing_year += paid;
    return paid;
}


void alice_rent() {
    ++alice.months_rented;

    RUB bill = alice.rent + alice.rent_debt;
    RUB paid = alice_pay_housing(bill);

    alice.total_rent += paid;
    alice.rent_debt = bill - paid;

    if (alice.rent_debt > 0) {
        ++alice.late_rent_months;
    }
}


void alice_mortgage() {
    if (alice.mortgage_debt == 0) {
        return;
    }

    ++alice.mortgage_months;

    // Сначала платим проценты, включая оставшиеся с прошлого месяца.
    RUB interest = mortgage_interest(alice.mortgage_debt);
    interest += alice.overdue_interest;

    RUB paid_interest = alice_pay_housing(interest);
    alice.total_interest += paid_interest;
    alice.deductible_interest += paid_interest;
    alice.overdue_interest = interest - paid_interest;

    // Затем погашаем основной долг.
    RUB principal = mortgage_principal_due();
    RUB paid_principal = alice_pay_housing(principal);

    alice.total_principal += paid_principal;
    alice.mortgage_debt -= paid_principal;

    // Просроченная часть уже входит в остаток долга.
    alice.overdue_principal = principal - paid_principal;

    if (alice.overdue_principal > 0 or alice.overdue_interest > 0) {
        ++alice.late_mortgage_months;
    }

    if (alice.mortgage_debt == 0) {
        alice.payoff_month = alice.months_lived + 1;
    }
}


void alice_housing() {
    if (alice.is_renting) {
        alice_rent();
    }
    else {
        alice_mortgage();
    }
}


// Начисляем проценты на сумму, оставшуюся с прошлого месяца.
// Годовую ставку делим на 12. Проценты остаются на счёте.
void alice_bank_interest() {
    if (alice.savings_balance == 0) {
        return;
    }

    RUB interest = (alice.savings_balance * alice.savings_rate + 600) / 1200;
    alice.savings_balance += interest;
    alice.total_bank_interest += interest;
    alice.income_year += interest;
}


void alice_withdraw_savings(RUB amount) {
    if (amount > alice.savings_balance) {
        amount = alice.savings_balance;
    }

    alice.savings_balance -= amount;
    alice.cash += amount;
    alice.total_withdrawals += amount;
}


void alice_sell_shares(RUB amount) {
    if (amount > alice.investment_balance) {
        amount = alice.investment_balance;
    }
    if (amount == 0) {
        return;
    }

    alice.investment_balance -= amount;
    alice.cash += amount;
    alice.total_sales += amount;
    ++alice.sales_count;
}


// Сначала используем накопления. Продаём акции только на недостающую сумму.
void alice_cover_bills(RUB bills) {
    if (alice.cash < bills) {
        alice_withdraw_savings(bills - alice.cash);
    }

    if (alice.cash < bills) {
        alice_sell_shares(bills - alice.cash);
    }
}


// Для всего портфеля выбираем одно изменение цены на месяц.
void alice_stock_market() {
    if (alice.investment_balance == 0) {
        return;
    }

    int event = get_random_int(1, 100);
    int change = 0;

    if (event <= 50) {
        change = get_random_int(1, 5);
    }
    else if (event <= 85) {
        change = -get_random_int(1, 5);
    }
    else if (event <= 98) {
        return;
    }
    else {
        change = -get_random_int(15, 30);
        ++alice.market_crashes;
    }

    // RUB хранит только неотрицательные суммы.
    if (change > 0) {
        RUB growth = (alice.investment_balance * change + 50) / 100;
        alice.investment_balance += growth;
        alice.investment_income += growth;
    }
    else {
        RUB loss = (alice.investment_balance * (-change) + 50) / 100;
        alice.investment_balance -= loss;
        alice.investment_loss += loss;
    }
}


// Суммы в этой модели задаём в рублях за месяц с учётом НДС.
RUB child_cost(int age_months) {
    if (age_months < 36) {
        return alice.baby_cost;
    }
    if (age_months < 60) {
        return alice.kindergarten_cost;
    }
    return alice.preschool_cost;
}


RUB child_bill() {
    if (!alice.has_child) {
        return 0;
    }
    return child_cost(alice.child_age_months);
}


RUB transport_reserve() {
    if (alice.has_car) {
        return alice.fuel_cost;
    }
    return alice.ticket_price;
}


RUB child_reserve() {
    if (alice.has_child) {
        return child_cost(alice.child_age_months + 1);
    }
    if (alice.expected_birth > 0) {
        return alice.baby_cost;
    }
    return 0;
}


void alice_birth() {
    int current_month = alice.months_lived + 1;
    if (alice.expected_birth != current_month) {
        return;
    }

    alice.expected_birth = 0;
    alice.has_child = true;
    alice.child_birth_month = current_month;

    // В учебной модели пособие фиксируется при рождении ребёнка.
    RUB base = alice.salary;
    if (!alice.has_job) {
        base = alice.starting_salary / 2;
    }
    alice.monthly_benefit = (base * alice.benefit_percent + 50) / 100;
}


void alice_maternity() {
    if (!alice.has_child) {
        return;
    }

    alice.child_age_months = alice.months_lived + 1 - alice.child_birth_month;
    alice.on_maternity_leave = alice.child_age_months < alice.leave_duration;

    if (alice.on_maternity_leave) {
        alice.cash += alice.monthly_benefit;
        alice.income_year += alice.monthly_benefit;
        alice.total_benefit += alice.monthly_benefit;
        ++alice.maternity_months;
    }
}


RUB first_payment(RUB loan) {
    return mortgage_part(loan) + mortgage_interest(loan);
}


// Берём расходы зимнего месяца, чтобы в запас входило отопление.
RUB alice_required_reserve(RUB loan) {
    RUB monthly = living_cost(1);
    monthly += pet_monthly_cost(alice.has_dog, alice.has_cat);
    monthly += first_payment(loan);
    monthly += child_reserve();
    monthly += transport_reserve();
    if (alice.has_chronic_disease) {
        monthly += alice.medicine_cost;
    }

    RUB reserve = monthly * 3;

    // Добавляем осмотры, которые попадут в ближайшие три месяца.
    int last_month = alice.months_lived + 1 + 3;
    if (alice.has_dog and alice.dog_next_visit <= last_month) {
        reserve += pet_price(alice.vet_price);
    }
    if (alice.has_cat and alice.cat_next_visit <= last_month) {
        reserve += pet_price(alice.vet_price);
    }

    return reserve;
}


bool alice_can_buy_flat(RUB deposit, RUB loan) {
    if (!alice.is_renting or !alice.has_job) {
        return false;
    }

    if (alice.rent_debt > 0 or alice.unpaid_bills > alice.unpaid_at_start) {
        return false;
    }

    RUB reserve = alice_required_reserve(loan);
    return alice.cash + alice.savings_balance >= deposit + reserve;
}


// Покупку оформляем в конце последнего оплаченного месяца аренды.
// Первый платёж по ипотеке будет в следующем месяце.
void alice_buy_flat(int year, int month) {
    if (!alice.is_renting) {
        return;
    }

    RUB deposit = (alice.flat_price * alice.deposit_percent + 50) / 100;
    RUB loan = alice.flat_price - deposit;

    if (!alice_can_buy_flat(deposit, loan)) {
        return;
    }

    // Оставляем на руках деньги на ближайший месяц жизни.
    RUB reserve = alice_required_reserve(loan) / 3;
    RUB from_cash = 0;
    if (alice.cash > reserve) {
        from_cash = alice.cash - reserve;
    }
    if (from_cash < deposit) {
        alice.savings_for_flat = deposit - from_cash;
        alice_withdraw_savings(alice.savings_for_flat);
    }
    alice.down_payment = alice_pay_housing(deposit);
    alice.is_renting = false;
    alice.purchase_month = month;
    alice.purchase_year = year;
    alice.purchase_price = alice.flat_price;

    // Банк переводит заём продавцу напрямую.
    alice.original_loan = loan;
    alice.mortgage_debt = loan;
    alice.monthly_principal = mortgage_part(loan);
}


RUB alice_medical_share(RUB price);


RUB alice_current_bills(int month) {
    RUB bills = living_cost(month);
    bills += housing_bill();
    bills += child_bill();
    bills += alice.pending_repair;
    if (!alice.has_car) {
        bills += alice.ticket_price;
    }
    bills += pet_monthly_cost(alice.has_dog, alice.has_cat);

    if (alice.has_dog and alice.months_lived + 1 >= alice.dog_next_visit) {
        bills += pet_price(alice.vet_price);
    }
    if (alice.has_cat and alice.months_lived + 1 >= alice.cat_next_visit) {
        bills += pet_price(alice.vet_price);
    }

    bills += alice_medical_share(alice.treatment_cost);
    if (alice.has_chronic_disease) {
        bills += alice_medical_share(alice.medicine_cost);
    }
    return bills;
}


void alice_side_job(RUB bills) {
    // Подработка длится один месяц. В следующем месяце ищем снова.
    alice.has_side_job = false;
    if (!alice.on_maternity_leave and !alice.is_sick and alice.cash < bills and chance(60)) {
        alice.has_side_job = true;
    }

    if (alice.has_side_job) {
        alice_receive_income(alice.side_salary);
        alice.total_side_income += alice.side_salary;
        ++alice.side_months;
    }
}


// Проверка выполняется после оплаты еды и коммунальных услуг Алисы.
// Проверяем расходы обоих животных, если в доме уже есть питомец.
bool alice_can_adopt(bool dog, bool cat) {
    RUB monthly = pet_monthly_cost(dog, cat);
    RUB reserve = alice.food_expense + alice.utility_expense + alice.heating_expense;
    if (alice.rent_debt > 0 or alice.overdue_principal > 0 or alice.overdue_interest > 0) {
        return false;
    }
    reserve += housing_bill();
    reserve += child_reserve();
    reserve += transport_reserve();
    if (alice.has_chronic_disease) {
        reserve += alice.medicine_cost;
    }
    reserve += alice.treatment_cost;
    reserve += monthly;

    if (dog) {
        reserve += pet_price(alice.vet_price);
    }
    if (cat) {
        reserve += pet_price(alice.vet_price);
    }

    // Покупки этого месяца плюс запас на следующий месяц и осмотры.
    return alice.cash >= monthly + reserve;
}


void alice_adopt_pets() {
    int current_month = alice.months_lived + 1;

    if (!alice.has_dog and alice_can_adopt(true, alice.has_cat) and chance(12)) {
        alice.has_dog = true;
        alice.dog_month = current_month;
        alice.dog_next_visit = current_month + 11;
    }

    if (!alice.has_cat and alice_can_adopt(alice.has_dog, true) and chance(12)) {
        alice.has_cat = true;
        alice.cat_month = current_month;
        alice.cat_next_visit = current_month + 11;
    }
}


// Возвращаем уплаченную сумму, чтобы записать её в нужную категорию.
RUB alice_pay_pet_bill(RUB base) {
    RUB price = pet_price(base);
    if (alice.cash < price) {
        return 0;
    }

    RUB tax = price - base;
    alice.cash -= price;
    alice.expense_year += price;
    alice.nds_year += tax;
    alice.total_pet_nds += tax;
    return price;
}


RUB alice_buy_pet_supplies(RUB base) {
    RUB paid = alice_pay_pet_bill(base);
    if (paid == 0) {
        alice.unpaid_bills += pet_price(base);
    }
    return paid;
}


void alice_feed_pets() {
    if (alice.has_dog) {
        alice.total_dog_food += alice_buy_pet_supplies(alice.dog_food_price);
    }

    if (alice.has_cat) {
        alice.total_cat_food += alice_buy_pet_supplies(alice.cat_food_price);
        alice.total_litter += alice_buy_pet_supplies(alice.litter_price);
    }
}


// Первый осмотр проходит в двенадцатый месяц жизни питомца у Алисы.
// Если денег мало, повторяем попытку в следующем месяце.
void alice_vet_visits() {
    int current_month = alice.months_lived + 1;

    if (alice.has_dog and current_month >= alice.dog_next_visit) {
        RUB paid = alice_pay_pet_bill(alice.vet_price);
        if (paid > 0) {
            alice.total_dog_vet += paid;
            ++alice.dog_visits;
            alice.dog_next_visit = current_month + 12;
        }
    }

    if (alice.has_cat and current_month >= alice.cat_next_visit) {
        RUB paid = alice_pay_pet_bill(alice.vet_price);
        if (paid > 0) {
            alice.total_cat_vet += paid;
            ++alice.cat_visits;
            alice.cat_next_visit = current_month + 12;
        }
    }
}


void alice_food() {
    if (alice.cash >= alice.food_expense) {
        alice.cash -= alice.food_expense;
        alice.expense_year += alice.food_expense;
        alice.total_food += alice.food_expense;

        RUB tax = calculate_nds(alice.food_expense, alice.food_nds);
        alice.nds_year += tax;
    }
    else {
        alice.unpaid_bills += alice.food_expense;
        alice_change_health(-12);
    }
}


void alice_utilities(const int month) {
    RUB utilities = alice.utility_expense;

    // С октября по март Алиса платит за отопление.
    if (month >= 10 or month <= 3) {
        utilities += alice.heating_expense;
    }

    if (alice.cash >= utilities) {
        alice.cash -= utilities;
        alice.expense_year += utilities;
        alice.total_utilities += utilities;

        RUB tax = calculate_nds(utilities, alice.utility_nds);
        alice.nds_year += tax;
    }
    else {
        alice.unpaid_bills += utilities;
        alice_change_health(-4);
    }
}


// Оплачиваем покупку и включаем её стоимость в общие расходы один раз.
// Цены уже включают НДС. Сумму налога выделяем из оплаченной части.
bool alice_pay(RUB price, int nds) {
    if (alice.cash < price) {
        return false;
    }

    alice.cash -= price;
    alice.expense_year += price;
    alice.nds_year += calculate_nds(price, nds);
    return true;
}


RUB alice_medical_share(RUB price) {
    if (!alice.has_insurance) {
        return price;
    }

    RUB covered = (price * alice.coverage + 50) / 100;
    return price - covered;
}


void alice_treatment() {
    if (!alice.is_sick) {
        return;
    }

    // Подводим итоги болезни после начисления больничного.
    int damage = alice.illness_damage;
    RUB price = alice_medical_share(alice.treatment_cost);
    if (alice_pay(price, alice.medical_nds)) {
        alice.total_treatment += price;
        alice.deductible_medical += price;
        alice.total_covered += alice.treatment_cost - price;
    }
    else {
        ++alice.missed_treatments;
        alice.unpaid_bills += price;
        damage += 10;
    }
    alice_change_health(-damage);
}


void alice_medicine() {
    if (!alice.has_chronic_disease) {
        return;
    }

    RUB price = alice_medical_share(alice.medicine_cost);
    if (alice_pay(price, alice.medical_nds)) {
        alice.total_medicine += price;
        alice.deductible_medical += price;
        alice.total_covered += alice.medicine_cost - price;
    }
    else {
        ++alice.missed_medicine;
        alice.unpaid_bills += price;
        alice_change_health(-5);
    }
}


// Эта сумма нужна на следующий месяц после оплаты текущих счетов.
// Лекарства закладываем по полной цене на случай отказа от страховки.
RUB alice_month_reserve() {
    RUB reserve = living_cost(1) + housing_bill();
    reserve += child_reserve();
    reserve += transport_reserve();
    reserve += pet_monthly_cost(alice.has_dog, alice.has_cat);

    if (alice.has_chronic_disease) {
        reserve += alice.medicine_cost;
    }

    if (alice.has_dog and alice.dog_next_visit <= alice.months_lived + 2) {
        reserve += pet_price(alice.vet_price);
    }
    if (alice.has_cat and alice.cat_next_visit <= alice.months_lived + 2) {
        reserve += pet_price(alice.vet_price);
    }

    return reserve;
}


bool alice_has_money_for(RUB price) {
    if (alice.unpaid_bills > alice.unpaid_at_start) {
        return false;
    }

    if (alice.rent_debt > 0 or alice.overdue_principal > 0 or alice.overdue_interest > 0) {
        return false;
    }

    return alice.cash >= price + alice_month_reserve();
}


// Покупка проходит в конце месяца, расходы на бензин начинаются со следующего.
void alice_buy_car(int months_left) {
    if (alice.car_purchase_month > 0 or months_left < 2) {
        return;
    }
    if (alice.age < 21 or !alice.has_job or alice.on_maternity_leave) {
        return;
    }

    RUB reserve = 3 * (alice_month_reserve() - alice.ticket_price + alice.fuel_cost);
    if (!alice_has_money_for(alice.car_price) or alice.cash < alice.car_price + reserve) {
        return;
    }

    if (chance(10)) {
        alice_pay(alice.car_price, alice.service_nds);
        alice.car_paid = alice.car_price;
        alice.car_value = alice.car_paid;
        alice.has_car = true;
        alice.car_purchase_month = alice.months_lived + 1;
        alice.next_service = alice.car_purchase_month + 12;
    }
}


void alice_sell_car(RUB repair) {
    // Покупатель вычитает стоимость предстоящего ремонта из цены машины.
    RUB price = 0;
    if (alice.car_value > repair) {
        price = alice.car_value - repair;
    }

    alice.cash += price;
    alice.income_year += price;
    alice.car_sale_income = price;
    alice.car_sale_month = alice.months_lived + 1;
    alice.car_value = 0;
    alice.has_car = false;
    alice_change_stress(7);
}


void alice_public_transport() {
    if (alice_pay(alice.ticket_price, alice.service_nds)) {
        alice.total_tickets += alice.ticket_price;
    }
    else {
        alice.unpaid_bills += alice.ticket_price;
        alice_change_stress(3);
    }
}


void alice_transport() {
    if (!alice.has_car) {
        alice_public_transport();
        return;
    }

    // За каждый месяц эксплуатации машина теряет один процент стоимости.
    alice.car_value -= (alice.car_value + 50) / 100;

    RUB service = 0;
    if (alice.months_lived + 1 == alice.next_service) {
        service = alice.service_cost;
    }

    RUB repair = 0;
    if (chance(5)) {
        repair = alice.service_cost * get_random_int(1, 4);
    }

    RUB cost = alice.fuel_cost + service + repair;

    // Если содержание автомобиля угрожает бюджету, продаём его
    // и в этом же месяце переходим на общественный транспорт.
    if (!alice_has_money_for(cost)) {
        alice_sell_car(repair + service);
        alice_public_transport();
        return;
    }

    alice_pay(cost, alice.service_nds);
    alice.total_fuel += alice.fuel_cost;
    alice.total_service += service;
    alice.total_repairs += repair;

    if (service > 0) {
        alice.next_service += 12;
    }
    if (repair > 0) {
        ++alice.repairs;
        alice_change_stress(4);
    }
}


// За месяц происходит максимум одно из трёх событий.
// Премия облагается тем же НДФЛ, что и обычная зарплата.
void alice_random_event() {
    int event = get_random_int(1, 100);

    if (event <= 5) {
        if (alice.has_job and !alice.on_maternity_leave and !alice.is_sick) {
            RUB bonus = alice.salary / 4;
            alice_receive_income(bonus);
            alice.total_bonus += bonus;
            ++alice.bonuses;
            alice_change_stress(-5);
        }
    }
    else if (event <= 8) {
        alice.cash += alice.gift_price;
        alice.income_year += alice.gift_price;
        alice.total_gifts += alice.gift_price;
        ++alice.gifts;
        alice_change_stress(-3);
    }
    else if (event <= 12 and alice.pending_repair == 0) {
        // Цена фиксируется при поломке и сохраняется до оплаты.
        alice.pending_repair = alice.appliance_price;
        ++alice.breakdowns;
        alice_change_stress(6);
    }
}


void alice_repair_appliance() {
    if (alice.pending_repair == 0) {
        return;
    }

    if (alice_pay(alice.pending_repair, alice.service_nds)) {
        alice.total_appliances += alice.pending_repair;
        alice.pending_repair = 0;
    }
    else {
        alice_change_stress(2);
    }
}


void alice_child_expenses() {
    if (!alice.has_child) {
        return;
    }

    RUB amount = child_bill();
    if (amount > alice.cash) {
        alice.unpaid_bills += amount - alice.cash;
        ++alice.missed_child_bills;
        alice_change_stress(10);
        amount = alice.cash;
    }

    alice_pay(amount, alice.food_nds);
    alice.total_child += amount;

    if (alice.child_age_months < 12) {
        alice_change_stress(3);
    }
}


void alice_meet_bob() {
    if (alice.has_partner or alice.age < 18 or alice.stress > 70) {
        return;
    }

    if (chance(5)) {
        alice.has_partner = true;
        alice.meeting_month = alice.months_lived + 1;
        alice_change_stress(-5);
    }
}


void alice_date() {
    if (!alice.has_partner or alice.is_married or alice.is_sick) {
        return;
    }

    // Каждый оплачивает свою половину свидания.
    RUB share = alice.date_price / 2;
    if (bob.cash < share or !alice_has_money_for(share)) {
        return;
    }

    if (chance(50)) {
        bob.cash -= share;
        bob.total_dates += share;
        bob.total_expense += share;

        alice_pay(share, alice.service_nds);
        alice.total_dates += share;
        ++alice.dates;
        alice_change_stress(-3);
    }
}


void alice_wedding() {
    if (alice.is_married or alice.partner_months < 24) {
        return;
    }

    // Праздник оплачивают вдвоём. После него у каждого должен
    // остаться запас денег хотя бы на один месяц.
    RUB alice_share = alice.wedding_price / 2;
    RUB bob_share = alice.wedding_price - alice_share;

    if (!alice_has_money_for(alice_share) or bob.cash < bob_share + bob.personal_cost) {
        return;
    }

    if (!chance(10)) {
        return;
    }

    alice_pay(alice_share, alice.service_nds);
    alice.wedding_paid = alice_share;
    bob.cash -= bob_share;
    bob.total_expense += bob_share;
    bob.wedding_paid = bob_share;

    alice.is_married = true;
    alice.wedding_month = alice.months_lived + 1;
    alice_change_stress(-10);
}


void alice_plan_child() {
    if (!alice.is_married or alice.has_child or alice.expected_birth > 0) {
        return;
    }

    if (alice.age < 22 or alice.marriage_months < 12) {
        return;
    }

    if (!alice.has_job or !bob.has_job or alice.health < 60) {
        return;
    }

    // Семья покупает коляску, кроватку и одежду заранее.
    RUB reserve = 3 * (alice_month_reserve() + alice.baby_cost);
    if (!alice_has_money_for(alice.baby_equipment)) {
        return;
    }
    if (alice.cash + alice.savings_balance < alice.baby_equipment + reserve) {
        return;
    }

    if (chance(8)) {
        alice_pay(alice.baby_equipment, alice.service_nds);
        alice.equipment_paid = alice.baby_equipment;
        alice.expected_birth = alice.months_lived + 1 + 9;
    }
}


void alice_family() {
    if (!alice.has_partner) {
        return;
    }

    if (alice.is_married) {
        alice_change_stress(-2);
        alice_plan_child();
    }
    else {
        alice_date();
        alice_wedding();
    }
}


// Полис на следующий месяц покупаем заранее.
// Сегодняшние расходы покрывает полис, оплаченный в прошлом месяце.
void alice_insurance() {
    bool renew = alice.has_insurance;
    alice.has_insurance = false;

    if (!alice_has_money_for(alice.insurance_cost)) {
        return;
    }

    if (!renew and !alice.has_chronic_disease) {
        if (alice.cash < 3 * alice_month_reserve() or !chance(10)) {
            return;
        }
    }

    if (alice_pay(alice.insurance_cost, alice.service_nds)) {
        alice.has_insurance = true;
        alice.total_insurance += alice.insurance_cost;
        ++alice.insurance_months;
    }
}


void alice_financial_stress() {
    if (alice.has_job and alice.has_side_job) {
        alice_change_stress(5);
    }

    if (alice.overdue_principal > 0 or alice.overdue_interest > 0) {
        alice_change_stress(15);
    }
    if (alice.rent_debt > 0) {
        alice_change_stress(10);
    }
    if (alice.unpaid_bills > alice.unpaid_at_start) {
        alice_change_stress(8);
    }

    if (alice.has_dog) {
        alice_change_stress(-2);
    }
    if (alice.has_cat) {
        alice_change_stress(-2);
    }
}


void alice_psychologist() {
    if (alice.stress < 40 or alice.cash < alice.psychologist_cost + alice.food_expense) {
        return;
    }

    if (alice_pay(alice.psychologist_cost, alice.service_nds)) {
        ++alice.psychologist_visits;
        alice.total_psychologist += alice.psychologist_cost;
        alice_change_stress(-15);
    }
}


void alice_vacation(int month) {
    if (alice.took_vacation or alice.is_sick or !alice.has_job or alice.on_maternity_leave) {
        return;
    }

    // Летом шанс поездки выше. При сильном стрессе отдых возможен весь год.
    if (month >= 6 and month <= 8) {
        if (!chance(35)) {
            return;
        }
    }
    else if (alice.stress <= 70 or !chance(20)) {
        return;
    }

    RUB cost = get_random_int(alice.min_vacation_cost, alice.max_vacation_cost);
    // Для поездки оставляем запас на три месяца обязательных расходов.
    if (!alice_has_money_for(cost) or alice.cash < cost + 3 * alice_month_reserve()) {
        return;
    }

    if (alice_pay(cost, alice.service_nds)) {
        alice.took_vacation = true;
        ++alice.vacations;
        alice.total_vacation += cost;
        alice_change_health(10);
        alice_change_stress(-35);
    }
}


void alice_gym() {
    if (alice.is_sick or !alice_has_money_for(alice.gym_expense) or
        alice.cash < 2 * alice_month_reserve() + alice.gym_expense) {
        alice.goes_to_gym = false;
        return;
    }

    if (!alice.goes_to_gym and !chance(12)) {
        return;
    }

    if (alice_pay(alice.gym_expense, alice.service_nds)) {
        alice.goes_to_gym = true;
        ++alice.gym_months;
        alice.total_gym += alice.gym_expense;
        alice_change_health(2);
        alice_change_stress(-3);
    }
}


void alice_smoking() {
    if (alice.is_smoking) {
        int quit_chance = 5;
        if (alice.goes_to_gym) {
            quit_chance = 25;
        }

        if (chance(quit_chance)) {
            alice.is_smoking = false;
            ++alice.times_quit;
            return;
        }
    }
    else if (alice.stress >= 60 and chance(20)) {
        alice.is_smoking = true;
    }

    if (!alice.is_smoking) {
        return;
    }

    if (alice_pay(alice.smoking_expense, alice.service_nds)) {
        ++alice.smoking_months;
        alice.total_smoking += alice.smoking_expense;
        alice_change_health(-3);
    }
}


void alice_recovery() {
    if (alice.stress > 90) {
        ++alice.high_stress_months;
        alice_change_health(-5);
        return;
    }

    if (alice.is_sick or alice.is_smoking or alice.stress > 70) {
        return;
    }

    if (alice.unpaid_bills == alice.unpaid_at_start) {
        alice_change_health(1);
    }
}


void alice_health_and_rest(bool last_month, int month) {
    alice_treatment();
    if (!alice.is_alive) {
        return;
    }

    alice_medicine();
    if (!alice.is_alive) {
        return;
    }

    alice_financial_stress();
    alice_repair_appliance();
    alice_transport();

    if (!last_month) {
        alice_insurance();
    }

    alice_psychologist();
    alice_vacation(month);
    alice_gym();
    alice_smoking();
    alice_recovery();
}


// После успешного экзамена повышаем и текущий оклад, и ставку
// для следующего места работы. Квалификация сохраняется при увольнении.
void alice_exam() {
    alice.is_studying = false;
    alice.education_months = 0;

    if (chance(80)) {
        ++alice.completed_courses;
        alice.salary += (alice.salary * 15 + 50) / 100;
        alice.starting_salary += (alice.starting_salary * 15 + 50) / 100;
    }
    else {
        ++alice.failed_exams;
    }
}


void alice_education(int months_left) {
    if (alice.on_maternity_leave) {
        if (alice.is_studying) {
            ++alice.study_breaks;
        }
        return;
    }

    if (!alice.is_studying) {
        if (alice.completed_courses >= 3 or months_left < 6) {
            return;
        }

        // Для поступления оставляем деньги на весь курс и месяц жизни.
        if (!alice.has_job or alice.is_sick or !alice_has_money_for(6 * alice.education_cost)) {
            return;
        }

        alice.is_studying = true;
        alice.education_months = 0;
    }

    // При нехватке денег учёба временно приостанавливается.
    if (!alice_has_money_for(alice.education_cost)) {
        ++alice.study_breaks;
        return;
    }

    alice.cash -= alice.education_cost;
    alice.expense_year += alice.education_cost;
    alice.total_education += alice.education_cost;
    alice.deductible_education += alice.education_cost;
    ++alice.education_months;

    if (alice.education_months == 6) {
        alice_exam();
    }
}


// Упрощённый вычет за каждые 12 месяцев симуляции.
// Берём фактические расходы Алисы на курсы, лечение и проценты по ипотеке.
void alice_tax_refund() {
    RUB base = alice.deductible_education + alice.deductible_medical;
    base += alice.deductible_interest;

    RUB refund = (base * alice.ndfl + 50) / 100;
    if (refund > alice.ndfl_year) {
        refund = alice.ndfl_year;
    }

    alice.cash += refund;
    alice.income_year += refund;
    alice.total_refund += refund;

    alice.deductible_education = 0;
    alice.deductible_medical = 0;
    alice.deductible_interest = 0;
}


// Перевод между своими счетами меняет только место хранения денег.
void alice_save_money(RUB free_money) {
    if (!alice.has_savings_account) {
        if (alice.cash < 100000) {
            return;
        }

        alice.has_savings_account = true;
        alice.account_month = alice.months_lived + 1;
    }

    RUB deposit = (free_money * 15 + 50) / 100;
    if (deposit == 0 or deposit > alice.cash) {
        return;
    }

    alice.cash -= deposit;
    alice.savings_balance += deposit;
    alice.total_deposits += deposit;
}


void alice_buy_shares(RUB free_money) {
    // Сохраняем три месяца обязательных расходов в доступных деньгах.
    RUB reserve = 3 * alice_month_reserve();
    RUB purchase = (free_money * 10 + 50) / 100;

    if (purchase == 0 or !alice_has_money_for(purchase)) {
        return;
    }

    if (alice.cash + alice.savings_balance < reserve + purchase) {
        return;
    }

    alice.cash -= purchase;
    alice.investment_balance += purchase;
    alice.total_purchases += purchase;
    ++alice.purchase_count;
}


void alice_distribute_money(RUB income_before, RUB expenses_before) {
    RUB received = alice.income_year - income_before;
    RUB paid = alice.expense_year - expenses_before;

    // Если месяц убыточный, откладывать из зарплаты нечего.
    RUB free_money = 0;
    if (received > paid) {
        free_money = received - paid;
    }

    alice_save_money(free_money);
    alice_buy_shares(free_money);
}


// Пункт выдачи заказов (ПВЗ).
RUB pvz_regular_cost() {
    return alice.pvz_rent + alice.pvz_salary + alice.pvz_utilities;
}


void alice_open_pvz() {
    if (alice.owns_pvz or alice.pvz_closed or !alice.has_job) {
        return;
    }

    // Оставляем запас на три месяца жизни и месяц работы пункта.
    RUB reserve = 3 * alice_month_reserve() + pvz_regular_cost();
    if (alice.cash < alice.pvz_setup + reserve) {
        return;
    }

    if (!alice_has_money_for(alice.pvz_setup)) {
        return;
    }

    alice.cash -= alice.pvz_setup;
    alice.expense_year += alice.pvz_setup;
    alice.nds_year += calculate_nds(alice.pvz_setup, alice.service_nds);
    alice.pvz_setup_paid = alice.pvz_setup;
    alice.owns_pvz = true;
    alice.pvz_open_month = alice.months_lived + 1;
}


RUB pvz_revenue(int month) {
    RUB revenue = get_random_int(alice.pvz_min_income, alice.pvz_max_income);

    // В ноябре и декабре количество заказов выше.
    if (month == 11 or month == 12) {
        revenue += (revenue * 25 + 50) / 100;
    }

    return revenue;
}


void alice_close_pvz() {
    alice.owns_pvz = false;
    alice.pvz_closed = true;
    alice.pvz_close_month = alice.months_lived + 1;
    alice_change_stress(10);
}


void alice_pvz(int month) {
    if (!alice.owns_pvz) {
        return;
    }

    // До начала месяца проверяем, хватит ли оборотных денег даже
    // при минимальной выручке и максимальной стоимости ремонта.
    RUB minimum = alice.pvz_min_income;
    RUB minimum_tax = (minimum * alice.pvz_tax_rate + 50) / 100;
    RUB worst_cost = pvz_regular_cost() + alice.pvz_max_repair + minimum_tax;
    if (alice.cash + minimum < worst_cost) {
        alice_close_pvz();
        return;
    }

    RUB revenue = pvz_revenue(month);
    RUB tax = (revenue * alice.pvz_tax_rate + 50) / 100;
    RUB repair = 0;
    if (chance(10)) {
        repair = get_random_int(alice.pvz_min_repair, alice.pvz_max_repair);
        ++alice.pvz_repairs;
    }

    RUB expenses = pvz_regular_cost() + repair + tax;
    alice.cash += revenue;
    alice.cash -= expenses;
    alice.income_year += revenue;
    alice.expense_year += expenses;

    // НДС уже включён в стоимость ремонта и коммунальных услуг.
    alice.nds_year += calculate_nds(repair, alice.service_nds);
    alice.nds_year += calculate_nds(alice.pvz_utilities, alice.utility_nds);

    ++alice.pvz_months;
    alice.pvz_income += revenue;
    alice.pvz_expense += expenses;
    alice.pvz_total_tax += tax;
    alice.pvz_total_repairs += repair;

    alice_change_stress(2);

    if (expenses > revenue) {
        ++alice.unprofitable_months;
        alice_change_stress(5);
    }
    else {
        alice.unprofitable_months = 0;
    }

    if (alice.unprofitable_months == 3) {
        alice_close_pvz();
    }
}


void alice_inflation() {
    // Переводим годовой рост цен и зарплаты в месячный.
    double price_growth = pow(1.0 + alice.inflation, 1.0 / 12);
    double salary_growth = pow(1.0 + alice.salary_growth, 1.0 / 12);

    alice.food_expense = round(alice.food_expense * price_growth);
    alice.utility_expense = round(alice.utility_expense * price_growth);
    alice.heating_expense = round(alice.heating_expense * price_growth);

    alice.dog_food_price = round(alice.dog_food_price * price_growth);
    alice.cat_food_price = round(alice.cat_food_price * price_growth);
    alice.litter_price = round(alice.litter_price * price_growth);
    alice.vet_price = round(alice.vet_price * price_growth);

    alice.cold_cost = round(alice.cold_cost * price_growth);
    alice.serious_cost = round(alice.serious_cost * price_growth);
    alice.medicine_cost = round(alice.medicine_cost * price_growth);
    alice.insurance_cost = round(alice.insurance_cost * price_growth);
    alice.psychologist_cost = round(alice.psychologist_cost * price_growth);
    alice.min_vacation_cost = round(alice.min_vacation_cost * price_growth);
    alice.max_vacation_cost = round(alice.max_vacation_cost * price_growth);
    alice.smoking_expense = round(alice.smoking_expense * price_growth);
    alice.gym_expense = round(alice.gym_expense * price_growth);

    alice.car_price = round(alice.car_price * price_growth);
    alice.ticket_price = round(alice.ticket_price * price_growth);
    alice.fuel_cost = round(alice.fuel_cost * price_growth);
    alice.service_cost = round(alice.service_cost * price_growth);
    alice.appliance_price = round(alice.appliance_price * price_growth);
    alice.gift_price = round(alice.gift_price * price_growth);

    alice.date_price = round(alice.date_price * price_growth);
    alice.wedding_price = round(alice.wedding_price * price_growth);
    alice.baby_equipment = round(alice.baby_equipment * price_growth);
    alice.baby_cost = round(alice.baby_cost * price_growth);
    alice.kindergarten_cost = round(alice.kindergarten_cost * price_growth);
    alice.preschool_cost = round(alice.preschool_cost * price_growth);

    double bob_growth = pow(1.0 + bob.salary_growth, 1.0 / 12);
    bob.starting_salary = round(bob.starting_salary * bob_growth);
    bob.salary = round(bob.salary * bob_growth);
    bob.personal_cost = round(bob.personal_cost * price_growth);

    alice.education_cost = round(alice.education_cost * price_growth);
    alice.pvz_setup = round(alice.pvz_setup * price_growth);
    alice.pvz_rent = round(alice.pvz_rent * price_growth);
    alice.pvz_salary = round(alice.pvz_salary * price_growth);
    alice.pvz_utilities = round(alice.pvz_utilities * price_growth);
    alice.pvz_min_income = round(alice.pvz_min_income * price_growth);
    alice.pvz_max_income = round(alice.pvz_max_income * price_growth);
    alice.pvz_min_repair = round(alice.pvz_min_repair * price_growth);
    alice.pvz_max_repair = round(alice.pvz_max_repair * price_growth);

    if (alice.is_renting) {
        alice.rent = round(alice.rent * price_growth);
        alice.flat_price = round(alice.flat_price * price_growth);
    }

    alice.starting_salary = round(alice.starting_salary * salary_growth);
    alice.side_salary = round(alice.side_salary * salary_growth);
    alice.salary = round(alice.salary * salary_growth);
}


void alice_table_header() {
    cout << "\nAlice's life simulation\n";
    cout << "Initial cash: " << alice.start_cash << " RUB\n\n";
    cout << "Year\tEarned\t\tSpent\t\tHousing\tCash\tBank\tShares\tNDFL\tVAT\tHealth\tStress\tAlive\n";
}


// Итоговые доходы и расходы могут занимать больше восьми цифр.
void print_large_sum(RUB amount) {
    cout << amount << "\t";
    if (amount < 10000000) {
        cout << "\t";
    }
}


void alice_print_status() {
    cout << alice.health << "\t";
    cout << alice.stress << "\t";

    if (alice.is_alive) {
        cout << "Yes\n";
    }
    else {
        cout << "No\n";
    }
}


void alice_year_results(const int year_number) {
    alice.total_income += alice.income_year;
    alice.total_expense += alice.expense_year;
    alice.total_ndfl += alice.ndfl_year;
    alice.total_nds += alice.nds_year;

    cout << year_number << "\t";
    print_large_sum(alice.income_year);
    print_large_sum(alice.expense_year);
    cout << alice.housing_year << "\t";
    cout << alice.cash << "\t";
    cout << alice.savings_balance << "\t";
    cout << alice.investment_balance << "\t";
    cout << alice.ndfl_year << "\t";
    cout << alice.nds_year << "\t";
    alice_print_status();

    // Начинаем считать доходы и расходы следующего года.
    alice.housing_year = 0;
    alice.income_year = 0;
    alice.expense_year = 0;
    alice.ndfl_year = 0;
    alice.nds_year = 0;
}


// Сравниваем суммы до вычитания, так как RUB хранит только положительные числа и ноль.
// При одинаковом результате запоминаем первый такой месяц.
void alice_month_results(int year, int month, RUB income, RUB expenses) {
    if (income > expenses) {
        ++alice.surplus_months;
        RUB surplus = income - expenses;

        if (surplus > alice.largest_surplus) {
            alice.largest_surplus = surplus;
            alice.surplus_year = year;
            alice.surplus_month = month;
        }
    }
    else if (expenses > income) {
        ++alice.deficit_months;
        RUB deficit = expenses - income;

        if (deficit > alice.largest_deficit) {
            alice.largest_deficit = deficit;
            alice.deficit_year = year;
            alice.deficit_month = month;
        }
    }
    else {
        ++alice.balanced_months;
    }
}


void simulation() {
    bob_init();
    int year = 2026;
    int month = 9;
    const int duration = 10 * 12;
    int year_number = 1;

    alice_table_header();

    while (alice.months_lived < duration) {
        int months_left = duration - alice.months_lived;

        if (month == alice.birth_month) {
            alice.age = year - alice.birth_year;
        }

        if (month == 1) {
            alice.took_vacation = false;
        }

        // Проценты входят в доход за месяц, но уже лежат на счёте.
        RUB income_before_interest = alice.income_year;
        alice_bank_interest();
        alice_stock_market();
        RUB income_before = alice.income_year;
        RUB expenses_before = alice.expense_year;
        alice.unpaid_at_start = alice.unpaid_bills;

        alice_pvz(month);
        alice_meet_bob();
        alice_birth();
        alice_maternity();
        bob_month(year, month);

        alice_disease();
        if (!alice.on_maternity_leave) {
            alice_check_job();
            alice_salary();
        }

        alice_random_event();
        RUB bills = alice_current_bills(month);
        alice_side_job(bills);
        alice_cover_bills(bills);
        alice_food();
        if (alice.is_alive) {
            alice_utilities(month);
        }

        if (alice.is_alive) {
            alice_housing();
            alice_child_expenses();
            alice_adopt_pets();
            alice_feed_pets();
            alice_vet_visits();

            bool last_month = months_left == 1;
            alice_health_and_rest(last_month, month);
        }

        if (alice.is_alive) {
            alice_education(months_left);
            alice_family();
            if (alice.months_lived + 1 == year_number * 12) {
                alice_tax_refund();
            }

            alice_buy_flat(year, month);
            if (months_left > 1) {
                alice_open_pvz();
                alice_buy_car(months_left);
            }
            alice_distribute_money(income_before, expenses_before);
        }

        RUB month_income = alice.income_year - income_before_interest;
        RUB month_expenses = alice.expense_year - expenses_before;
        alice_month_results(year, month, month_income, month_expenses);
        ++alice.months_lived;

        // Если Алиса погибла, учитываем и неполный год.
        if (alice.months_lived == year_number * 12 or !alice.is_alive) {
            alice_year_results(year_number);
            ++year_number;
        }

        if (!alice.is_alive or months_left == 1) {
            break;
        }

        alice_inflation();

        ++month;
        if (month == 13) {
            ++year;
            month = 1;
        }
    }
}


void alice_print_work() {
    cout << "\n--- Work ---\n";
    cout << "Months employed: " << alice.months_worked << "\n";
    cout << "Gross pay including sick leave: " << alice.total_salary << " RUB\n";
    cout << "Months unemployed: " << alice.months_unemployed << "\n";
    cout << "Promotions: " << alice.promotions << "\n";
    cout << "Jobs lost: " << alice.dismissals << "\n";
    cout << "Months with side work: " << alice.side_months << "\n";
    cout << "Side income before tax: " << alice.total_side_income << " RUB\n";
}


void alice_print_pets() {
    cout << "\n--- Pets ---\n";
    if (alice.has_dog) {
        cout << "Dog adopted in month " << alice.dog_month << "\n";
        cout << "Dog food: " << alice.total_dog_food << " RUB\n";
        cout << "Dog checkups: " << alice.dog_visits << "\n";
        cout << "Dog checkup costs: " << alice.total_dog_vet << " RUB\n";
    }
    else {
        cout << "No dog\n";
    }

    if (alice.has_cat) {
        cout << "Cat adopted in month " << alice.cat_month << "\n";
        cout << "Cat food: " << alice.total_cat_food << " RUB\n";
        cout << "Cat litter: " << alice.total_litter << " RUB\n";
        cout << "Cat checkups: " << alice.cat_visits << "\n";
        cout << "Cat checkup costs: " << alice.total_cat_vet << " RUB\n";
    }
    else {
        cout << "No cat\n";
    }

    RUB total = alice.total_dog_food + alice.total_cat_food + alice.total_litter;
    total += alice.total_dog_vet + alice.total_cat_vet;
    cout << "Total spent on pets: " << total << " RUB\n";
    cout << "VAT included in pet expenses: " << alice.total_pet_nds << " RUB\n";
}


RUB total_housing_cost() {
    RUB total = alice.total_rent + alice.down_payment;
    total += alice.total_principal + alice.total_interest;
    return total;
}


void alice_print_rent() {
    cout << "\n--- Rent ---\n";
    cout << "Months rented: " << alice.months_rented << "\n";
    cout << "Rent paid: " << alice.total_rent << " RUB\n";
    cout << "Months with rent arrears: " << alice.late_rent_months << "\n";
    cout << "Rent still due: " << alice.rent_debt << " RUB\n";
}


void alice_print_flat() {
    cout << "\n--- Flat ---\n";

    if (alice.is_renting) {
        cout << "Alice is renting a flat.\n";
        return;
    }

    cout << "Purchase date (month/year): ";
    cout << alice.purchase_month << "/" << alice.purchase_year << "\n";
    cout << "Purchase price: " << alice.purchase_price << " RUB\n";
    cout << "Down payment: " << alice.down_payment << " RUB\n";
    cout << "Original loan: " << alice.original_loan << " RUB\n";
}


void alice_print_mortgage() {
    if (alice.is_renting) {
        return;
    }

    cout << "\n--- Mortgage ---\n";
    cout << "Term in months: " << alice.mortgage_term << "\n";
    cout << "Annual rate in percent: " << alice.mortgage_rate << "\n";
    cout << "Months since purchase: " << alice.mortgage_months << "\n";
    cout << "Principal paid: " << alice.total_principal << " RUB\n";
    cout << "Interest paid: " << alice.total_interest << " RUB\n";
    cout << "Months with overdue payments: " << alice.late_mortgage_months << "\n";

    if (alice.mortgage_debt == 0) {
        cout << "Mortgage paid off in simulation month " << alice.payoff_month << "\n";
        return;
    }

    cout << "Remaining principal: " << alice.mortgage_debt << " RUB\n";
    cout << "Overdue part of principal: " << alice.overdue_principal << " RUB\n";
    cout << "Unpaid interest: " << alice.overdue_interest << " RUB\n";

    RUB debt = alice.mortgage_debt + alice.overdue_interest;
    cout << "Total mortgage debt: " << debt << " RUB\n";
    cout << "Next payment including arrears: " << housing_bill() << " RUB\n";
}


void alice_print_housing() {
    alice_print_rent();
    alice_print_flat();
    alice_print_mortgage();

    cout << "\nHousing payments including rent: ";
    cout << total_housing_cost() << " RUB\n";
}


void alice_print_health() {
    cout << "\n--- Health and sick leave ---\n";
    cout << "Colds: " << alice.colds << "\n";
    cout << "Serious illnesses: " << alice.serious_cases << "\n";
    cout << "Paid sick months: " << alice.sick_months << "\n";
    cout << "Sick pay before tax: " << alice.total_sick_pay << " RUB\n";
    cout << "Salary lost before tax: " << alice.lost_salary << " RUB\n";

    if (alice.has_chronic_disease) {
        cout << "Chronic illness: Yes\n";
    }
    else {
        cout << "Chronic illness: No\n";
    }

    cout << "Missed treatments: " << alice.missed_treatments << "\n";
    cout << "Months without required medicine: " << alice.missed_medicine << "\n";
    cout << "Treatment paid by Alice: " << alice.total_treatment << " RUB\n";
    cout << "Medicine paid by Alice: " << alice.total_medicine << " RUB\n";
    cout << "Months of insurance purchased: " << alice.insurance_months << "\n";
    cout << "Insurance premiums: " << alice.total_insurance << " RUB\n";
    cout << "Paid by insurer: " << alice.total_covered << " RUB\n";
}


void alice_print_lifestyle() {
    cout << "\n--- Stress and lifestyle ---\n";
    cout << "Final stress: " << alice.stress << "/100\n";
    cout << "Highest stress: " << alice.max_stress << "/100\n";
    cout << "Months ending above 90: " << alice.high_stress_months << "\n";
    cout << "Psychologist visits: " << alice.psychologist_visits << "\n";
    cout << "Psychologist fees: " << alice.total_psychologist << " RUB\n";
    cout << "Vacations: " << alice.vacations << "\n";
    cout << "Vacation expenses: " << alice.total_vacation << " RUB\n";
    cout << "Gym months: " << alice.gym_months << "\n";
    cout << "Gym fees: " << alice.total_gym << " RUB\n";
    cout << "Months buying cigarettes: " << alice.smoking_months << "\n";
    cout << "Times Alice quit smoking: " << alice.times_quit << "\n";
    cout << "Smoking expenses: " << alice.total_smoking << " RUB\n";
}


void alice_print_education() {
    cout << "\n--- Education ---\n";
    cout << "Completed courses: " << alice.completed_courses << "\n";
    cout << "Failed exams: " << alice.failed_exams << "\n";
    cout << "Months on study break: " << alice.study_breaks << "\n";
    cout << "Tuition paid: " << alice.total_education << " RUB\n";

    if (alice.is_studying) {
        cout << "Current course, months paid: " << alice.education_months << "/6\n";
    }
}


void alice_print_savings() {
    cout << "\n--- Savings account ---\n";
    if (!alice.has_savings_account) {
        cout << "Account not opened.\n";
        return;
    }

    cout << "Opened in month: " << alice.account_month << "\n";
    cout << "Deposits: " << alice.total_deposits << " RUB\n";
    cout << "Withdrawals: " << alice.total_withdrawals << " RUB\n";
    cout << "Used for down payment: " << alice.savings_for_flat << " RUB\n";
    cout << "Interest received: " << alice.total_bank_interest << " RUB\n";
    cout << "Account balance: " << alice.savings_balance << " RUB\n";
}


void alice_print_investments() {
    cout << "\n--- Investments ---\n";
    cout << "Purchases: " << alice.purchase_count << "\n";
    cout << "Shares purchased: " << alice.total_purchases << " RUB\n";
    cout << "Emergency sales: " << alice.sales_count << "\n";
    cout << "Shares sold: " << alice.total_sales << " RUB\n";
    cout << "Market crashes: " << alice.market_crashes << "\n";
    cout << "Increase in value: " << alice.investment_income << " RUB\n";
    cout << "Decrease in value: " << alice.investment_loss << " RUB\n";
    cout << "Portfolio value: " << alice.investment_balance << " RUB\n";
}


void alice_print_pvz() {
    cout << "\n--- Pickup point ---\n";
    if (alice.pvz_open_month == 0) {
        cout << "Pickup point not opened.\n";
        return;
    }

    cout << "Opened in month: " << alice.pvz_open_month << "\n";
    cout << "Months in business: " << alice.pvz_months << "\n";

    if (alice.pvz_closed) {
        cout << "Closed in month: " << alice.pvz_close_month << "\n";
        if (alice.unprofitable_months == 3) {
            cout << "Reason: three consecutive months of losses.\n";
        }
        else {
            cout << "Reason: insufficient working capital.\n";
        }
    }

    cout << "Opening costs: " << alice.pvz_setup_paid << " RUB\n";
    cout << "Revenue: " << alice.pvz_income << " RUB\n";
    cout << "Operating costs including tax: " << alice.pvz_expense << " RUB\n";
    cout << "Revenue tax: " << alice.pvz_total_tax << " RUB\n";
    cout << "Number of repairs: " << alice.pvz_repairs << "\n";
    cout << "Repair costs: " << alice.pvz_total_repairs << " RUB\n";

    RUB expenses = alice.pvz_setup_paid + alice.pvz_expense;
    if (alice.pvz_income >= expenses) {
        cout << "Net profit: " << alice.pvz_income - expenses << " RUB\n";
    }
    else {
        cout << "Net loss: " << expenses - alice.pvz_income << " RUB\n";
    }
}


void alice_print_bob() {
    cout << "\n--- Bob's personal budget ---\n";
    cout << "Age: " << bob.age << "\n";
    cout << "Months employed: " << bob.months_worked << "\n";
    cout << "Months unemployed: " << bob.months_unemployed << "\n";
    cout << "Promotions: " << bob.promotions << "\n";
    cout << "Jobs lost: " << bob.dismissals << "\n";
    cout << "Starting cash: " << bob.start_cash << " RUB\n";
    cout << "Gross salary earned: " << bob.total_income << " RUB\n";
    cout << "NDFL paid by Bob: " << bob.total_ndfl << " RUB\n";
    cout << "Personal expenses: " << bob.total_personal << " RUB\n";
    cout << "Unpaid personal bills: " << bob.unpaid_bills << " RUB\n";
    cout << "Transfers to Alice: " << bob.family_contribution << " RUB\n";
    cout << "Cash left with Bob: " << bob.cash << " RUB\n";
}


void alice_print_family() {
    cout << "\n--- Family ---\n";
    if (!alice.has_partner) {
        cout << "Alice did not meet Bob.\n";
        return;
    }

    cout << "Met Bob in month " << alice.meeting_month << "\n";
    cout << "Months together: " << alice.partner_months << "\n";
    cout << "Dates: " << alice.dates << "\n";
    cout << "Alice paid for dates: " << alice.total_dates << " RUB\n";
    cout << "Bob paid for dates: " << bob.total_dates << " RUB\n";

    if (alice.is_married) {
        cout << "Wedding in month " << alice.wedding_month << "\n";
        cout << "Months of shared expenses: " << alice.marriage_months << "\n";
        cout << "Alice's wedding expenses: " << alice.wedding_paid << " RUB\n";
        cout << "Bob's wedding expenses: " << bob.wedding_paid << " RUB\n";
    }
    else {
        cout << "Alice and Bob are dating.\n";
    }

    alice_print_bob();
}


void alice_print_child() {
    if (!alice.has_child and alice.expected_birth == 0) {
        return;
    }

    cout << "\n--- Child ---\n";
    cout << "Baby equipment: " << alice.equipment_paid << " RUB\n";

    if (alice.expected_birth > 0) {
        cout << "Expected birth in month " << alice.expected_birth << "\n";
        return;
    }

    cout << "Born in month " << alice.child_birth_month << "\n";
    cout << "Age in months: " << alice.child_age_months << "\n";
    cout << "Months on parental leave: " << alice.maternity_months << "\n";
    cout << "Total benefits: " << alice.total_benefit << " RUB\n";
    cout << "Child expenses after birth: " << alice.total_child << " RUB\n";
    cout << "Months with unpaid child expenses: " << alice.missed_child_bills << "\n";
}


void alice_print_transport() {
    cout << "\n--- Transport ---\n";
    cout << "Public transport: " << alice.total_tickets << " RUB\n";

    if (alice.car_purchase_month == 0) {
        cout << "No car purchased.\n";
        return;
    }

    cout << "Car purchased in month " << alice.car_purchase_month << "\n";
    cout << "Purchase price: " << alice.car_paid << " RUB\n";
    cout << "Fuel: " << alice.total_fuel << " RUB\n";
    cout << "Scheduled maintenance: " << alice.total_service << " RUB\n";
    cout << "Repairs: " << alice.repairs << "\n";
    cout << "Repair costs: " << alice.total_repairs << " RUB\n";

    if (alice.has_car) {
        cout << "Estimated resale value: " << alice.car_value << " RUB\n";
    }
    else {
        cout << "Car sold in month " << alice.car_sale_month << "\n";
        cout << "Sale proceeds: " << alice.car_sale_income << " RUB\n";
    }
}


void alice_print_events() {
    cout << "\n--- Unexpected events ---\n";
    cout << "Bonuses: " << alice.bonuses << "\n";
    cout << "Bonuses before tax: " << alice.total_bonus << " RUB\n";
    cout << "Gifts received: " << alice.gifts << "\n";
    cout << "Value of cash gifts: " << alice.total_gifts << " RUB\n";
    cout << "Appliance breakdowns: " << alice.breakdowns << "\n";
    cout << "Repairs paid: " << alice.total_appliances << " RUB\n";
    cout << "Repairs pending: " << alice.pending_repair << " RUB\n";
}


void alice_print_months() {
    cout << "\n--- Monthly budget ---\n";
    cout << "Months with a surplus: " << alice.surplus_months << "\n";
    cout << "Months with a deficit: " << alice.deficit_months << "\n";
    cout << "Months with equal income and expenses: " << alice.balanced_months << "\n";

    if (alice.surplus_months > 0) {
        cout << "Largest surplus: " << alice.largest_surplus << " RUB";
        cout << " in " << alice.surplus_month << "/" << alice.surplus_year << "\n";
    }

    if (alice.deficit_months > 0) {
        cout << "Largest deficit: " << alice.largest_deficit << " RUB";
        cout << " in " << alice.deficit_month << "/" << alice.deficit_year << "\n";
    }
}


void alice_print_balance() {
    RUB available = alice.cash + alice.savings_balance;
    RUB assets = available + alice.investment_balance;

    cout << "\n--- Financial summary ---\n";
    cout << "Cash and savings: " << available << " RUB\n";
    cout << "Cash, savings and shares: " << assets << " RUB\n";
    cout << "NDFL refunded: " << alice.total_refund << " RUB\n";
    cout << "NDFL after refunds: " << alice.total_ndfl - alice.total_refund << " RUB\n";

    if (alice.is_renting) {
        RUB deposit = (alice.flat_price * alice.deposit_percent + 50) / 100;
        cout << "Current flat price: " << alice.flat_price << " RUB\n";
        cout << "Required down payment: " << deposit << " RUB\n";
    }
}


void alice_print_results() {
    cout << "Total" << "\t";
    print_large_sum(alice.total_income);
    print_large_sum(alice.total_expense);
    cout << total_housing_cost() << "\t";
    cout << alice.cash << "\t";
    cout << alice.savings_balance << "\t";
    cout << alice.investment_balance << "\t";
    cout << alice.total_ndfl << "\t";
    cout << alice.total_nds << "\t";
    alice_print_status();

    cout << "\n--- Simulation Results ---\n";
    cout << "Age: " << alice.age << "\n";
    cout << "Months lived: " << alice.months_lived << "\n";
    cout << "Health: " << alice.health << "/100\n";

    cout << "\n--- Expenses ---\n";
    cout << "Food: " << alice.total_food << " RUB\n";
    cout << "Utilities: " << alice.total_utilities << " RUB\n";
    cout << "Income tax (NDFL): " << alice.total_ndfl << " RUB\n";
    cout << "VAT included in prices: " << alice.total_nds << " RUB\n";
    cout << "Unpaid bills excluding housing: " << alice.unpaid_bills << " RUB\n";

    cout << "\n--- Money ---\n";
    cout << "Total income including business revenue: " << alice.total_income << " RUB\n";
    cout << "Total spent: " << alice.total_expense << " RUB\n";
    cout << "Cash left: " << alice.cash << " RUB\n";

    if (alice.is_alive) {
        cout << "Alice survived.\n";
    }
    else {
        cout << "Alice did not survive.\n";
    }
}


// Каждый показатель оцениваем по шкале от 0 до 100.
// Запас на полгода даёт максимальную оценку финансовой устойчивости.
int alice_finance_score() {
    RUB reserve = alice_month_reserve();
    RUB available = alice.cash + alice.savings_balance;

    if (reserve == 0 or available >= 6 * reserve) {
        return 100;
    }

    return available * 100 / (6 * reserve);
}


int alice_career_score() {
    int score = alice.completed_courses * 10;

    if (alice.has_job) {
        score += 30;
    }
    if (alice.owns_pvz) {
        score += 10;
    }

    if (alice.months_worked >= 60) {
        score += 30;
    }
    else {
        score += alice.months_worked / 2;
    }

    return score;
}


int alice_housing_score() {
    if (alice.rent_debt > 0 or alice.overdue_interest > 0 or alice.overdue_principal > 0) {
        return 20;
    }

    if (alice.is_renting) {
        return 60;
    }
    if (alice.mortgage_debt > 0) {
        return 80;
    }
    return 100;
}


void alice_life_quality() {
    cout << "\n--- Quality of life ---\n";

    if (!alice.is_alive) {
        cout << "Alice did not survive. Final score: 0/100\n";
        return;
    }

    int calm = 100 - alice.stress;
    int finance = alice_finance_score();
    int career = alice_career_score();
    int housing = alice_housing_score();

    // У всех пяти показателей одинаковый вес.
    int score = (alice.health + calm + finance + career + housing) / 5;

    cout << "Health: " << alice.health << "/100\n";
    cout << "Freedom from stress: " << calm << "/100\n";
    cout << "Financial reserve: " << finance << "/100\n";
    cout << "Career and education: " << career << "/100\n";
    cout << "Housing security: " << housing << "/100\n";
    cout << "Final score: " << score << "/100\n";
}


// Алису учитываем с начала симуляции, Боба с месяца знакомства.
// Взнос Боба уже записан и в его расходы, и в доходы Алисы.
// При сложении двух бюджетов убираем этот внутренний перевод.
void alice_print_combined_budget() {
    if (!alice.is_married) {
        return;
    }

    RUB income = alice.total_income + bob.total_income - bob.family_contribution;
    RUB expenses = alice.total_expense + bob.total_expense - bob.family_contribution;
    RUB available = alice.cash + bob.cash + alice.savings_balance;
    RUB assets = available + alice.investment_balance;

    cout << "\n--- Combined budget (Bob counted since meeting Alice) ---\n";
    cout << "Starting money: " << alice.start_cash + bob.start_cash << " RUB\n";
    cout << "Income from outside the family: " << income << " RUB\n";
    cout << "Paid outside the family: " << expenses << " RUB\n";
    cout << "Portfolio gains: " << alice.investment_income << " RUB\n";
    cout << "Portfolio losses: " << alice.investment_loss << " RUB\n";
    cout << "Cash and savings: " << available << " RUB\n";
    cout << "Cash, savings and shares: " << assets << " RUB\n";
}


int main()
{
    alice_init();
    simulation();
    alice_print_results();
    alice_print_work();
    alice_print_family();
    alice_print_child();
    alice_print_transport();
    alice_print_events();
    alice_print_pets();
    alice_print_housing();
    alice_print_health();
    alice_print_lifestyle();
    alice_print_education();
    alice_print_savings();
    alice_print_investments();
    alice_print_pvz();
    alice_print_months();
    alice_print_balance();
    alice_print_combined_budget();
    alice_life_quality();
    return 0;
}
