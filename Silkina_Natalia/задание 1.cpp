#include <stdio.h>
#include <random>
#include <cmath>
#include <windows.h>


std::random_device rd;
std::mt19937 gen(rd());
std::uniform_real_distribution<> distrib(0.0, 1.0);

//typedef double RUB;
using RUB = long long int;

struct Family {
    RUB cash;
    bool children;
    bool mortgage_done;
    bool marriage_done;
    int marriage_years;
    int wedding_year;
    int wedding_month;
    RUB mortgage_bills;
    RUB monthly_family_income; // Семейная доля зарплат за текущий месяц

    // Общая аренда после свадьбы
    RUB rent;
    RUB rent_paid_mortgage;
    RUB rent_paid_saving;

    // Параллельный сценарий покупки без ипотеки
    RUB saving_budget;
    RUB saving_cash;
    bool saving_done;
    int saving_purchase_year;
    int saving_purchase_month;

    // Ипотечный сценарий
    RUB mortgage_debt;
    RUB mortgage_payment;
    RUB mortgage_interest_paid;

    // Ребёнок и материнский капитал
    int child_age_months;
    int child_birth_year;
    int child_birth_month;
    RUB child_monthly_expenses;
    RUB maternity_capital;
    RUB maternity_capital_used;

    RUB holiday_cost;
    RUB holiday_child_cost;
    RUB appliance_repair_cost;
    RUB wedding_cost;

    int mortgage_years;
    int mortgage_months_paid;
    bool mortgage_started;
    int mortgage_purchase_year;
    int mortgage_purchase_month;
};

struct Bank {
    int bank_calss;
    int bank_month;
};

struct Person {
    RUB cash;
    RUB salary;
    RUB deposit;
    RUB bank_bill;
    bool pet;                       // Питомец жив
    bool get_pet;                   // Питомец когда-либо заводился
    int pet_age_months;             // Возраст питомца в месяцах
    int pet_birth_year;
    int pet_birth_month;
    int pet_death_checked_year;     // Чтобы проверять риск только раз в год
    RUB pet_monthly_expenses;       // Текущие ежемесячные расходы
    RUB pet_total_expenses;         // Все расходы за жизнь питомца
    bool live;
    bool have_children;
    bool deposit_done;
    bool have_car;
    int already_sick;
    bool new_computer;
    bool get_job;
    int job_month;
    RUB save_salary;
    RUB medical_expenses;
    RUB medical_tax_refund;

    // Постоянные цены расходов, индексируемые раз в год.
    RUB food_cost;
    RUB home_bills_cost;
    RUB rent_cost;
    RUB car_monthly_cost;
    RUB car_small_repair_cost;
    RUB car_large_repair_cost;
    RUB accidental_spending_limit;
    RUB medical_spending_limit;
    RUB nails_cost;
    RUB hair_cost;
    RUB fitness_cost;
    RUB computer_cost;
    RUB car_purchase_cost;

    bool business_owner;
};

struct Flat {
    RUB start_cost;
    double inflation;
    RUB first_pay;
    RUB month_pay;
    int count_month;
    double percent;
    double down_payment_percent; 
};

struct Education {
    int current_course;         
    int months_in_course;        
    int courses_completed;       
    int programming_skill;       
    RUB course_expenses;         
    bool portfolio_ready;       
};

struct Freelance {
    bool opened;
    int orders;
    int clients;
    int reputation;
    RUB revenue;
    RUB expenses;
    RUB total_profit;
    RUB taxes_paid;
    RUB tax_bonus_remaining; 
    double tax_rate;
};

struct CarWash {
    bool opened;
    RUB cash;
    RUB credit_amount;
    RUB credit_debt;
    RUB credit_payment;
    RUB revenue_total;
    RUB expenses_total;
    RUB taxes_paid;
    RUB total_profit;
    RUB annual_taxable_profit;
    RUB annual_tax_accrued;
    RUB annual_revenue;
    RUB annual_expenses;
    RUB monthly_tax;
    RUB last_repair_cost;
    RUB monthly_revenue;
    RUB monthly_fixed_costs;
    RUB monthly_supplies;
    RUB monthly_payroll;
    RUB monthly_insurance;
    RUB monthly_repair;
    RUB monthly_loan_interest;
    RUB monthly_loan_payment;
    RUB monthly_depreciation;
    RUB average_service_price;
    RUB equipment_cost;
    RUB employee_salary;
    RUB manager_salary;
    RUB fixed_costs_base;
    RUB supplies_per_client;
    RUB repair_min;
    RUB repair_range;
    int costs_inflated_year;
    RUB monthly_taxable_profit;
    RUB monthly_cash_expenses;
    RUB monthly_profit;
    int tax_year;
    int clients;
    int reputation;
    int employees;             // мойщики, без учёта Боба
    int months_high_revenue;
    int months_operating;
    bool manager_hired;
};


struct Person alice;
struct Person bob;
struct Family family;

struct Bank alice_bank;
struct Bank bob_bank;

struct Flat flat;

struct Education alice_education;
struct Freelance alice_freelance;

struct CarWash car_wash;

// Индексация регулярных расходов: вызывается один раз в январе.
void inflate_person_expenses(Person& person)
{
    const double inflation = 1.04;
    person.food_cost = static_cast<RUB>(person.food_cost * inflation + 0.5);
    person.home_bills_cost = static_cast<RUB>(person.home_bills_cost * inflation + 0.5);
    person.rent_cost = static_cast<RUB>(person.rent_cost * inflation + 0.5);
    person.car_monthly_cost = static_cast<RUB>(person.car_monthly_cost * inflation + 0.5);
    person.car_small_repair_cost = static_cast<RUB>(person.car_small_repair_cost * inflation + 0.5);
    person.car_large_repair_cost = static_cast<RUB>(person.car_large_repair_cost * inflation + 0.5);
    person.accidental_spending_limit = static_cast<RUB>(person.accidental_spending_limit * inflation + 0.5);
    person.medical_spending_limit = static_cast<RUB>(person.medical_spending_limit * inflation + 0.5);
    person.nails_cost = static_cast<RUB>(person.nails_cost * inflation + 0.5);
    person.hair_cost = static_cast<RUB>(person.hair_cost * inflation + 0.5);
    person.fitness_cost = static_cast<RUB>(person.fitness_cost * inflation + 0.5);
    person.computer_cost = static_cast<RUB>(person.computer_cost * inflation + 0.5);
    person.car_purchase_cost = static_cast<RUB>(person.car_purchase_cost * inflation + 0.5);
}

void update_inflation(const int month)
{
    if (month != 1) return;

    inflate_person_expenses(alice);
    inflate_person_expenses(bob);

    family.holiday_cost = static_cast<RUB>(family.holiday_cost * 1.04 + 0.5);
    family.holiday_child_cost = static_cast<RUB>(family.holiday_child_cost * 1.04 + 0.5);
    family.appliance_repair_cost = static_cast<RUB>(family.appliance_repair_cost * 1.04 + 0.5);
    family.wedding_cost = static_cast<RUB>(family.wedding_cost * 1.04 + 0.5);
}

void bob_salary(const int year, const int month)
{
    if (bob.business_owner) return;

    if (month == 1) {
        bob.salary *= 1.10;
    }
    if (family.marriage_done) {
        const RUB family_part = bob.salary * 0.5;
        family.cash += family_part;
        family.monthly_family_income += family_part;
        bob.cash += bob.salary * 0.5;
    }
    else {
        bob.cash += bob.salary;
    }
}


void alice_salary(const int year, const int month)
{
    if (month == 1) {  // Promotion
        alice.salary *= 1.10;
    }
    if (family.marriage_done) {
        const RUB family_part = alice.salary * 0.5;
        family.cash += family_part;
        family.monthly_family_income += family_part;
        alice.cash += alice.salary * 0.5;
    }
    else {
        alice.cash += alice.salary;
    }
}


void alice_food(const int month)
{
    alice.cash -= alice.food_cost;
}


void bob_food(const int month)
{
    bob.cash -= bob.food_cost;
}


void alice_home_bills(const int month)
{
    if (!family.marriage_done) {
        alice.cash -= alice.home_bills_cost;
    }
}


void bob_home_bills(const int month)
{
    if (!family.marriage_done) {
        bob.cash -= bob.home_bills_cost;
    }
}


void alice_rent(const int month)
{
    if (!family.marriage_done) {
        if (month >= 4 and month <= 8) {
            alice.cash -= static_cast<RUB>(alice.rent_cost * 0.98);
        }
        else {
            alice.cash -= alice.rent_cost;
        }
    }
}


void bob_rent(const int month)
{
    if (!family.marriage_done) {
        if (month >= 4 and month <= 9) {
            bob.cash -= static_cast<RUB>(bob.rent_cost * 0.98);
        }
        else {
            bob.cash -= bob.rent_cost;
        }
    }
}


void alice_car(const int year)
{
    if (alice.cash > alice.car_purchase_cost && !alice.have_car) {
        alice.cash -= alice.car_purchase_cost;
        alice.have_car = true;
    }

    if (alice.have_car) {
        alice.cash -= alice.car_monthly_cost;
    }
}


void alice_car_broken()
{
    if (alice.have_car) {
        double car_broken_chance = distrib(gen);
        if (car_broken_chance < 0.3) {
            alice.cash -= alice.car_small_repair_cost;
        }

        if (car_broken_chance > 0.8) {
            alice.cash -= alice.car_large_repair_cost;
        }
    }
}


void bob_car_broken()
{
    if (bob.have_car) {
        double car_broken_chance = distrib(gen);
        if (car_broken_chance < 0.3) {
            bob.cash -= bob.car_small_repair_cost;
        }

        if (car_broken_chance > 0.8) {
            bob.cash -= bob.car_large_repair_cost;
        }
    }
}


void alice_get_bank() // вклад
{
    if (!alice.deposit_done and alice.cash - 100000.0 >= 50000.0) {
        alice.deposit = 100000.0;
        alice.cash -= 100000.0;

        alice.deposit_done = true;
        printf("Bob opened a bank deposit. \n");
    }

    if (alice.deposit_done and alice_bank.bank_calss < alice_bank.bank_month) {
        ++alice_bank.bank_calss;
        alice.deposit *= 1.1;
    }
    if (alice_bank.bank_calss == alice_bank.bank_month) {
        alice.cash += alice.deposit;
        alice.deposit = 0.0;
    }
}


void bob_get_bank() // вклад
{
    if (!bob.deposit_done and bob.cash - 150000.0 >= 50000.0) {
        bob.deposit = 150000.0;
        bob.cash -= 150000.0;

        bob.deposit_done = true;
        printf("Bob opened a bank deposit. \n");
    }

    if (bob.deposit_done and bob_bank.bank_calss < bob_bank.bank_month) {
        ++bob_bank.bank_calss;
        bob.deposit *= 1.1;
    }
    if (bob_bank.bank_calss == bob_bank.bank_month) {
        bob.cash += bob.deposit;
        bob.deposit = 0.0;
    }
}


void alice_sick()
{
    double sick_chance;
    double pr_spending;

    sick_chance = distrib(gen);
    pr_spending = alice.medical_spending_limit * distrib(gen);

    if (sick_chance < 0.4 and alice.already_sick > 3) {
        alice.cash -= pr_spending;
        alice.medical_expenses += pr_spending;
        alice.already_sick = 0;
    }
    else {
        alice.already_sick++;
    }
}


void bob_sick()
{
    double sick_chance;
    double pr_spending;

    sick_chance = distrib(gen);
    pr_spending = bob.medical_spending_limit * distrib(gen);

    if (sick_chance < 0.4 and bob.already_sick > 3) {
        bob.cash -= pr_spending;
        bob.medical_expenses += pr_spending;
        bob.already_sick = 0;
    }
    else {
        bob.already_sick++;

    }
}


void alice_medical_tax_deduction(const int month)
{
    if (month == 1) {
        RUB deduction_limit = 150000;
        RUB eligible_expenses = alice.medical_expenses;

        if (eligible_expenses > deduction_limit) {
            eligible_expenses = deduction_limit;
        }

        RUB refund = eligible_expenses * 0.13;

        alice.cash += refund;
        alice.medical_tax_refund += refund;

        alice.medical_expenses = 0;
    }
}


void bob_medical_tax_deduction(const int month)
{
    if (month == 1) {
        RUB deduction_limit = 150000;
        RUB eligible_expenses = bob.medical_expenses;

        if (eligible_expenses > deduction_limit) {
            eligible_expenses = deduction_limit;
        }

        RUB refund = eligible_expenses * 0.13;

        bob.cash += refund;
        bob.medical_tax_refund += refund;

        printf("Bob received medical tax deduction: %lld rub.\n", refund);

        bob.medical_expenses = 0;
    }
}


void alice_lost_job()
{
    double lost_job_chance = distrib(gen);

    if (lost_job_chance < 0.2 and alice.get_job and alice.job_month >=3) {
        alice.get_job = false;
        alice.save_salary = alice.salary;
        alice.salary = 0;
        alice.job_month = 0;
    }
    else {
        ++alice.job_month;
    }
}


void bob_lost_job()
{
    if (bob.business_owner) return;

    double lost_job_chance = distrib(gen);

    if (lost_job_chance < 0.2 and bob.get_job and bob.job_month >=3) {
        bob.get_job = false;
        bob.save_salary = bob.salary;
        bob.salary = 0;
        bob.job_month = 0;
    }
    else {
        ++bob.job_month;
    }
}


void alice_find_job() {

    if (!alice.get_job) {
        alice.get_job = true;
        alice.salary = alice.save_salary;
    }
}

void bob_find_job() {

    if (bob.business_owner) return;

    if (!bob.get_job) {
        bob.get_job = true;
        bob.salary = bob.save_salary;
    }
}


void alice_accidental_spending_of_money()
{
    RUB random_spending = static_cast<RUB>(distrib(gen) * alice.accidental_spending_limit);
    alice.cash -= random_spending;
}


void bob_accidental_spending_of_money()
{
    RUB random_spending = static_cast<RUB>(distrib(gen) * bob.accidental_spending_limit);
    bob.cash -= random_spending;
}


// Вероятность смерти за год зависит от возраста питомца.
// Это условная игровая модель, а не ветеринарная статистика.
double pet_death_probability(const int age_months, const bool is_dog)
{
    const double age = age_months / 12.0;

    if (is_dog) {
        if (age < 8) return 0.001;
        if (age < 10) return 0.02;
        if (age < 12) return 0.05;
        if (age < 14) return 0.12;
        return 0.25;
    }

    if (age < 10) return 0.001;
    if (age < 12) return 0.02;
    if (age < 15) return 0.06;
    if (age < 18) return 0.12;
    return 0.25;
}


void pet_death_check(Person& person, const char* owner,
    const bool is_dog, const int year, const int month)
{
    if (!person.pet || month != 1) return;
    if (person.pet_death_checked_year == year) return;

    person.pet_death_checked_year = year;
    const double probability = pet_death_probability(
        person.pet_age_months, is_dog);

    if (distrib(gen) < probability) {
        person.pet = false;
        printf("\n%s: питомец умер в %d году, возраст: %d лет и %d месяцев.\n",
            owner, year, person.pet_age_months / 12,
            person.pet_age_months % 12);
    }
}


void pet_process(Person& person, const char* owner,
    const bool is_dog, const int year, const int month)
{
    if (!person.pet) return;

    // Не увеличиваем возраст в месяц появления питомца.
    if (year != person.pet_birth_year || month != person.pet_birth_month) {
        ++person.pet_age_months;
    }

    // Содержание дорожает вместе с инфляцией.
    if (month == 1 &&
        (year != person.pet_birth_year || month != person.pet_birth_month)) {
        person.pet_monthly_expenses =
            static_cast<RUB>(person.pet_monthly_expenses * 1.04);
    }

    person.cash -= person.pet_monthly_expenses;
    person.pet_total_expenses += person.pet_monthly_expenses;

    pet_death_check(person, owner, is_dog, year, month);
}


void alice_get_cat(const int year)
{
    if (year >= 2030 && !alice.get_pet) {
        alice.get_pet = true;
        alice.pet = true;
        alice.pet_age_months = 0;
        alice.pet_birth_year = year;
        alice.pet_birth_month = 1;
        alice.pet_death_checked_year = year;
        alice.pet_monthly_expenses = 15000;
        alice.pet_total_expenses = 0;
        printf("\nВ %d году Алиса завела кошку!\n", year);
    }
}


void alice_cat(const int year, const int month)
{
    pet_process(alice, "Алиса", false, year, month);
}


void bob_dog(const int year, const int month)
{
    pet_process(bob, "Боб", true, year, month);
}


void pet_result(const Person& person, const char* owner, const char* pet_name)
{
    printf("\n--- Питомец %s (%s) ---\n", pet_name, owner);
    if (!person.get_pet) {
        printf("Питомец не заводился.\n");
        return;
    }

    printf("Возраст: %d лет и %d месяцев\n",
        person.pet_age_months / 12, person.pet_age_months % 12);
    printf("Состояние: %s\n", person.pet ? "жив" : "умер");
    printf("Всего потрачено на питомца: %lld руб.\n",
        person.pet_total_expenses);
}


void alice_nails(const int month)
{
    alice.cash -= alice.nails_cost;
}


void alice_haire(const int month)
{
    if (month % 3 == 0) {
        alice.cash -= alice.hair_cost;
    }
}


void alice_get_computer(const int year)
{
    if (year >= 2028 and alice.cash - alice.computer_cost > 50000.0 and !alice.new_computer) {
        alice.new_computer = true;
        alice.cash -= alice.computer_cost;
    }
    else return;
}


void alice_poverty()
{
    if (alice.cash <= 0.0) {

        if (alice.bank_bill > 0.0) {
            alice.cash += alice.bank_bill;
            alice.bank_bill = 0.0;
        }

        if (alice.cash <= 0.0 && alice.deposit > 0.0) {
            alice.cash += alice.deposit;
            alice.deposit = 0.0;
        }
    }
    else return;
}


void bob_poverty()
{
    if (bob.cash <= 0.0) {

        if (bob.bank_bill > 0.0) {
            bob.cash += bob.bank_bill;
            bob.bank_bill = 0.0;
        }

        if (bob.cash <= 0.0 && bob.deposit > 0.0) {
            bob.cash += bob.deposit;
            bob.deposit = 0.0;
        }
    }
    else return;
}


void alice_casino()
{
    double casino_chance = distrib(gen);
    double win_chance = distrib(gen);
    double bet = 0.0;

    if (casino_chance == 0.5) {
        bet = alice.cash;
        alice.cash = 0;
    }
    else return;

    if (win_chance == 0.00001) {
        alice.cash = bet * 1000;
    }
    else {
        printf("Alice dead");
        alice.live = false;
    }
}


void alice_fitnes(const int month)
{
    alice.cash -= alice.fitness_cost;

}


void bob_fitnes(const int month)
{
    bob.cash -= bob.fitness_cost;
}


void alice_second_job()
{
    if (alice.cash < 50000) {
        alice.cash += 20000;
    }
    else return;
}


void bob_second_job()
{
    if (bob.cash < 50000) {
        bob.cash += 20000;
    }
    else return;
}


void alice_bank_bill() 
{
    RUB contribution = alice.salary * 0.10;
    if (contribution > alice.cash) contribution = (alice.cash > 0.0 ? alice.cash : 0.0);
    alice.cash -= contribution;
    alice.bank_bill += contribution;
    alice.bank_bill *= (1.0 + 0.06 / 12.0);
}


void bob_bank_bill() 
{
    RUB contribution = bob.salary * 0.10;
    if (contribution > bob.cash) contribution = (bob.cash > 0.0 ? bob.cash : 0.0);
    bob.cash -= contribution;
    bob.bank_bill += contribution;
    bob.bank_bill *= (1 + 0.06 / 12);
}


const char* course_name(const int course)
{
    switch (course) {
    case 0: return "Основы программирования";
    case 1: return "Веб-разработка";
    case 2: return "Python и автоматизация";
    default: return "Обучение завершено";
    }
}


RUB course_cost(const int course)
{
    switch (course) {
    case 0: return 25000;
    case 1: return 45000;
    case 2: return 35000;
    default: return 0;
    }
}


int course_duration(const int course)
{
    switch (course) {
    case 0: return 3;
    case 1: return 5;
    case 2: return 4;
    default: return 0;
    }
}


void education_process(const int year, const int month)
{
    if (year < 2030 || alice_education.courses_completed >= 3) {
        return;
    }

    RUB cost = static_cast<RUB>(course_cost(alice_education.current_course) * pow(1.04, year - 2026) + 0.5);
    int duration = course_duration(alice_education.current_course);

    RUB monthly_cost = (cost + duration - 1) / duration;

    if (alice.cash - 50000 < monthly_cost) {
        return;
    }

    alice.cash -= monthly_cost;
    alice_education.course_expenses += monthly_cost;
    alice_education.months_in_course++;

    if (alice_education.months_in_course >= duration) {
        alice_education.courses_completed++;
        alice_education.programming_skill += 25;

        alice_education.current_course++;
        alice_education.months_in_course = 0;
    }

    if (alice_education.courses_completed == 3) {
        alice_education.portfolio_ready = true;
    }
}


void freelance_process(const int year, const int month)
{
    if (year < 2032 || !alice_education.portfolio_ready) {
        return;
    }

    if (!alice_freelance.opened) {
        alice_freelance.opened = true;
    }

    RUB monthly_expenses = static_cast<RUB>(1500 * pow(1.04, year - 2026) + 0.5);

    double order_chance = 0.3
        + alice_education.programming_skill * 0.004
        + alice_freelance.reputation * 0.002;

    if (order_chance > 0.90) {
        order_chance = 0.90;
    }

    RUB monthly_revenue = 0;
    int monthly_orders = 0;

    if (distrib(gen) < order_chance) {

        monthly_orders = 1;

        if (distrib(gen) < 0.20) {
            monthly_orders = 2;
        }

        for (int i = 0; i < monthly_orders; i++) {

            RUB order_cost = 0;

            if (alice_education.programming_skill < 40) {
                order_cost = static_cast<RUB>((8000 + distrib(gen) * 7000) * pow(1.04, year - 2026));
            }
            else if (alice_education.programming_skill < 80) {
                order_cost = static_cast<RUB>((20000 + distrib(gen) * 15000) * pow(1.04, year - 2026));
            }
            else {
                order_cost = static_cast<RUB>((40000 + distrib(gen) * 20000) * pow(1.04, year - 2026));
            }

            monthly_revenue += order_cost;

            alice_freelance.orders++;

            if (alice_freelance.orders % 3 == 1) {
                alice_freelance.clients++;
            }

            if (alice_education.programming_skill < 100) {
                alice_education.programming_skill++;
            }

            alice_freelance.reputation += 2;
        }
    }

    RUB regular_tax = static_cast<RUB>(
        monthly_revenue * 0.06 + 0.5
        );

    RUB tax_discount = static_cast<RUB>(
        monthly_revenue * 0.02 + 0.5
        );

    if (tax_discount > alice_freelance.tax_bonus_remaining) {
        tax_discount = alice_freelance.tax_bonus_remaining;
    }

    RUB monthly_tax = regular_tax - tax_discount;

    alice_freelance.tax_bonus_remaining -= tax_discount;

    RUB monthly_profit = monthly_revenue
        - monthly_expenses
        - monthly_tax;

    alice.cash += monthly_profit;

    alice_freelance.revenue += monthly_revenue;
    alice_freelance.expenses += monthly_expenses;
    alice_freelance.taxes_paid += monthly_tax;
    alice_freelance.total_profit += monthly_profit;

}


RUB car_wash_calculate_credit_payment(const RUB loan, const double annual_rate,
    const int years)
{
    const int months = years * 12;
    const double monthly_rate = annual_rate / 12.0;
    if (months <= 0) return 0;
    const double factor = pow(1.0 + monthly_rate, months);
    const double payment = loan * monthly_rate * factor / (factor - 1.0);
    return static_cast<RUB>(payment + 0.5);
}


RUB car_wash_progressive_tax(const RUB annual_profit)
{
    if (annual_profit <= 0) return 0;

    RUB tax = 0;
    RUB remaining = annual_profit;
    const RUB bracket_1 = 2400000;
    const RUB bracket_2 = 5000000;
    const RUB bracket_3 = 20000000;
    const RUB bracket_4 = 50000000;

    RUB part = (remaining < bracket_1 ? remaining : bracket_1);
    tax += static_cast<RUB>(part * 0.13 + 0.5);
    remaining -= part;

    if (remaining > 0) {
        part = (remaining < bracket_2 - bracket_1 ? remaining : bracket_2 - bracket_1);
        tax += static_cast<RUB>(part * 0.15 + 0.5);
        remaining -= part;
    }
    if (remaining > 0) {
        part = (remaining < bracket_3 - bracket_2 ? remaining : bracket_3 - bracket_2);
        tax += static_cast<RUB>(part * 0.18 + 0.5);
        remaining -= part;
    }
    if (remaining > 0) {
        part = (remaining < bracket_4 - bracket_3 ? remaining : bracket_4 - bracket_3);
        tax += static_cast<RUB>(part * 0.20 + 0.5);
        remaining -= part;
    }
    if (remaining > 0) {
        tax += static_cast<RUB>(remaining * 0.22 + 0.5);
    }
    return tax;
}


void car_wash_open(const int year, const int month)
{
    if (year != 2050 or month != 1 or car_wash.opened) return;

    const double price_factor = pow(1.04, year - 2026);
    car_wash.credit_amount = static_cast<RUB>(1500000 * price_factor + 0.5);
    car_wash.equipment_cost = static_cast<RUB>(1250000 * price_factor + 0.5);
    car_wash.credit_debt = car_wash.credit_amount;
    car_wash.credit_payment = car_wash_calculate_credit_payment(
        car_wash.credit_amount, 0.18, 5);
    car_wash.cash = car_wash.credit_amount - car_wash.equipment_cost; // оборудование и запуск
    car_wash.opened = true;
    car_wash.tax_year = year;

    bob.business_owner = true;
    bob.save_salary = bob.salary;
    bob.salary = 0;
    bob.get_job = false;
    bob.job_month = 0;

    printf("\n========== БОБ ОТКРЫЛ АВТОМОЙКУ =========="
        "\nГод открытия: %d\nКредит: %lld руб."
        "\nЕжемесячный платёж по кредиту: %lld руб.\n",
        year, car_wash.credit_amount, car_wash.credit_payment);
}

void car_wash_hiring(const RUB revenue)
{
    if (revenue > static_cast<RUB>(250000 * pow(1.04, 2050 - 2026)) and car_wash.employees == 0) {
        ++car_wash.months_high_revenue;
        if (car_wash.months_high_revenue >= 3) {
            car_wash.employees = 1;
            car_wash.months_high_revenue = 0;
            printf("Автомойка: Боб нанял первого мойщика.\n");
        }
    }
    else if (revenue > static_cast<RUB>(400000 * pow(1.04, 2050 - 2026)) and car_wash.employees == 1) {
        ++car_wash.months_high_revenue;
        if (car_wash.months_high_revenue >= 3) {
            car_wash.employees = 2;
            car_wash.months_high_revenue = 0;
            printf("Автомойка: Боб нанял второго мойщика.\n");
        }
    }
    else if (revenue > static_cast<RUB>(650000 * pow(1.04, 2050 - 2026)) and car_wash.employees >= 2 and !car_wash.manager_hired) {
        ++car_wash.months_high_revenue;
        if (car_wash.months_high_revenue >= 3) {
            car_wash.manager_hired = true;
            car_wash.months_high_revenue = 0;
            printf("Автомойка: Боб нанял управляющего. Теперь он не обязан работать на мойке лично.\n");
        }
    }
    else {
        car_wash.months_high_revenue = 0;
    }
}

void car_wash_reset_year(const int year)
{
    if (car_wash.tax_year == year)
        return;

    car_wash.tax_year = year;
    car_wash.annual_taxable_profit = 0;
    car_wash.annual_tax_accrued = 0;
    car_wash.annual_revenue = 0;
    car_wash.annual_expenses = 0;
}


void car_wash_inflate_prices(const int year, const int month)
{
    if (month != 1 || car_wash.costs_inflated_year >= year) return;

    if (car_wash.costs_inflated_year == 0) {
        const double factor = pow(1.04, year - 2026);
        car_wash.average_service_price = static_cast<RUB>(5000 * factor + 0.5);
        car_wash.employee_salary = static_cast<RUB>(60000 * factor + 0.5);
        car_wash.manager_salary = static_cast<RUB>(80000 * factor + 0.5);
        car_wash.fixed_costs_base = static_cast<RUB>(70000 * factor + 0.5);
        car_wash.supplies_per_client = static_cast<RUB>(650 * factor + 0.5);
        car_wash.repair_min = static_cast<RUB>(25000 * factor + 0.5);
        car_wash.repair_range = static_cast<RUB>(75000 * factor + 0.5);
    }
    else {
        car_wash.average_service_price = static_cast<RUB>(car_wash.average_service_price * 1.04 + 0.5);
        car_wash.employee_salary = static_cast<RUB>(car_wash.employee_salary * 1.04 + 0.5);
        car_wash.manager_salary = static_cast<RUB>(car_wash.manager_salary * 1.04 + 0.5);
        car_wash.fixed_costs_base = static_cast<RUB>(car_wash.fixed_costs_base * 1.04 + 0.5);
        car_wash.supplies_per_client = static_cast<RUB>(car_wash.supplies_per_client * 1.04 + 0.5);
        car_wash.repair_min = static_cast<RUB>(car_wash.repair_min * 1.04 + 0.5);
        car_wash.repair_range = static_cast<RUB>(car_wash.repair_range * 1.04 + 0.5);
    }

    car_wash.costs_inflated_year = year;
}

void car_wash_calculate_demand(const int month)
{
    double seasonal_factor = 1.0;

    if (month == 12 || month <= 2)
        seasonal_factor = 0.75;
    else if (month >= 5 && month <= 8)
        seasonal_factor = 1.10;

    int capacity = 100;

    if (car_wash.employees == 1)
        capacity = 200;
    else if (car_wash.employees >= 2)
        capacity = 300;

    int demand = static_cast<int>(
        (75 + car_wash.reputation / 2 + distrib(gen) * 35)
        * seasonal_factor
        );

    if (demand > capacity)
        demand = capacity;

    if (demand < 0)
        demand = 0;

    car_wash.clients = demand;
}


void car_wash_calculate_revenue()
{
    car_wash.monthly_revenue =
        car_wash.clients * car_wash.average_service_price;
}


void car_wash_calculate_expenses()
{
    car_wash.monthly_payroll =
        car_wash.employees * car_wash.employee_salary;

    if (car_wash.manager_hired)
        car_wash.monthly_payroll += car_wash.manager_salary;

    car_wash.monthly_insurance =
        static_cast<RUB>(
            car_wash.monthly_payroll * 0.30 + 0.5
            );

    car_wash.monthly_fixed_costs = car_wash.fixed_costs_base;

    car_wash.monthly_supplies =
        car_wash.clients * car_wash.supplies_per_client;

    // Внеплановый ремонт
    car_wash.monthly_repair = 0;

    if (distrib(gen) < 0.025) {
        car_wash.monthly_repair =
            car_wash.repair_min + static_cast<RUB>(distrib(gen) * car_wash.repair_range);

        printf("Автомойка: внеплановый ремонт на %lld руб.\n",
            car_wash.monthly_repair);
    }

    car_wash.last_repair_cost =
        car_wash.monthly_repair;
}


void car_wash_pay_credit()
{
    car_wash.monthly_loan_interest = 0;
    car_wash.monthly_loan_payment = 0;

    if (car_wash.credit_debt <= 0)
        return;

    car_wash.monthly_loan_interest =
        static_cast<RUB>(
            car_wash.credit_debt * 0.18 / 12.0 + 0.5
            );

    car_wash.monthly_loan_payment =
        car_wash.credit_payment;

    if (car_wash.monthly_loan_payment >
        car_wash.credit_debt + car_wash.monthly_loan_interest) {

        car_wash.monthly_loan_payment =
            car_wash.credit_debt + car_wash.monthly_loan_interest;
    }

    car_wash.credit_debt +=
        car_wash.monthly_loan_interest;

    car_wash.credit_debt -=
        car_wash.monthly_loan_payment;

    if (car_wash.credit_debt < 0)
        car_wash.credit_debt = 0;
}


void car_wash_calculate_tax()
{
    car_wash.monthly_depreciation = car_wash.equipment_cost / 60;

    car_wash.monthly_taxable_profit =
        car_wash.monthly_revenue
        - car_wash.monthly_fixed_costs
        - car_wash.monthly_supplies
        - car_wash.monthly_payroll
        - car_wash.monthly_insurance
        - car_wash.monthly_repair
        - car_wash.monthly_loan_interest
        - car_wash.monthly_depreciation;

    car_wash.annual_taxable_profit +=
        car_wash.monthly_taxable_profit;

    RUB new_tax = car_wash_progressive_tax(
        car_wash.annual_taxable_profit
    );

    car_wash.monthly_tax =
        new_tax - car_wash.annual_tax_accrued;

    car_wash.annual_tax_accrued = new_tax;
}


void car_wash_update_finances()
{
    car_wash.monthly_cash_expenses =
        car_wash.monthly_fixed_costs
        + car_wash.monthly_supplies
        + car_wash.monthly_payroll
        + car_wash.monthly_insurance
        + car_wash.monthly_repair
        + car_wash.monthly_loan_payment;

    car_wash.monthly_profit =
        car_wash.monthly_revenue
        - car_wash.monthly_cash_expenses
        - car_wash.monthly_tax;

    car_wash.cash += car_wash.monthly_profit;

    car_wash.revenue_total += car_wash.monthly_revenue;

    car_wash.expenses_total +=
        car_wash.monthly_cash_expenses + car_wash.monthly_tax;

    car_wash.taxes_paid += car_wash.monthly_tax;
    car_wash.total_profit += car_wash.monthly_profit;

    car_wash.annual_revenue += car_wash.monthly_revenue;

    car_wash.annual_expenses +=
        car_wash.monthly_cash_expenses + car_wash.monthly_tax;

    ++car_wash.months_operating;
}


void car_wash_owner_draw()
{
    const RUB owner_draw =
        (car_wash.cash > 200000 ? 50000 : 0);

    if (owner_draw == 0)
        return;

    car_wash.cash -= owner_draw;

    if (family.marriage_done) {
        const RUB family_part = owner_draw / 2;

        family.cash += family_part;
        family.monthly_family_income += family_part;

        bob.cash += owner_draw - family_part;
    }
    else {
        bob.cash += owner_draw;
    }
}


void car_wash_print_year_report(const int year)
{
    printf("\n========== АВТОМОЙКА: ИТОГИ %d ГОДА ==========\n",
        year);

    printf("Выручка: %lld руб.\n",
        car_wash.annual_revenue);

    printf("Расходы: %lld руб.\n",
        car_wash.annual_expenses);

    printf("Налогооблагаемая прибыль: %lld руб.\n",
        car_wash.annual_taxable_profit);

    printf("Начисленный налог: %lld руб.\n",
        car_wash.annual_tax_accrued);

    printf("Остаток денег в кассе: %lld руб.\n",
        car_wash.cash);

    printf("Остаток кредита: %lld руб.\n",
        car_wash.credit_debt);

    printf("==============================================\n");
}


void car_wash_process(const int year, const int month)
{
    if (!car_wash.opened)
        return;

    car_wash_reset_year(year);
    car_wash_inflate_prices(year, month);

    car_wash_calculate_demand(month);
    car_wash_calculate_revenue();

    car_wash_calculate_expenses();
    car_wash_pay_credit();

    car_wash_calculate_tax();

    car_wash_update_finances();

    car_wash.reputation += 2;

    car_wash_hiring(car_wash.monthly_revenue);

    car_wash_owner_draw();

    if (month == 12)
        car_wash_print_year_report(year);
}


void wedding(const int year, const int month)
{
    if (year >= 2030 and !family.marriage_done) {
        if (bob.bank_bill + alice.bank_bill >= family.wedding_cost) {
            family.marriage_done = true;
            family.wedding_month = month;
            family.wedding_year = year;
            alice.bank_bill -= family.wedding_cost / 3;
            bob.bank_bill -= family.wedding_cost - family.wedding_cost / 3;
            printf("Alice and Bob get married at  %d", month);
            printf(". %d\n", year);
        }
        else if (bob.bank_bill + bob.deposit + alice.bank_bill + alice.deposit >= family.wedding_cost) {
            bob.bank_bill += bob.deposit;
            bob.deposit = 0;
            alice.bank_bill += alice.deposit;
            alice.deposit = 0;
            bob.bank_bill -= family.wedding_cost - family.wedding_cost / 3;
            alice.bank_bill -= family.wedding_cost / 3;
            family.marriage_done = true;
            family.wedding_month = month;
            family.wedding_year = year;
            printf("Alice and Bob get married at  %d", month);
            printf(". %d\n", year);
        }
        else return;
    }
    else return;
    if (family.marriage_done and family.saving_cash == 0) {
        family.saving_cash = alice.bank_bill + bob.bank_bill;
    }
}

void family_holiday(const int year, const int month)
{
    if (year % 5 == 0 and family.marriage_done and month == 7) {
        family.cash -= family.holiday_cost;
        if (family.children) {
            family.cash -= family.holiday_child_cost;
        }
    }
}


void count_marrige(const int month)
{
    if (family.marriage_done) {
        if (month == family.wedding_month) {
            ++family.marriage_years;
        }
    }
    else return;
}


void flat_cost(const int month)
{
    if (month == 1) {
        flat.start_cost *= flat.inflation;
    }
}


void family_rent_inflation(const int month)
{
    if (family.marriage_done and month == 1) {
        family.rent *= 1.04;
    }
}


RUB calculate_mortgage_payment(const RUB loan, const double annual_rate,
    const int years)
{
    const int months = years * 12;
    const double monthly_rate = annual_rate / 12;

    if (months <= 0) return 0.0;
    if (monthly_rate == 0.0) return loan / months;

    const double factor = pow(1.0 + monthly_rate, months);
    return loan * monthly_rate * factor / (factor - 1);
}


void child_process(const int year, const int month)
{
    if (!family.marriage_done) return;

    // Ребёнок рождается ровно через год после свадьбы.
    if (!family.children
        and year == family.wedding_year + 1
        and month == family.wedding_month) {

        family.children = true;
        alice.have_children = true;
        bob.have_children = true;
        family.child_age_months = 0;
        family.child_birth_year = year;
        family.child_birth_month = month;
        family.child_monthly_expenses = 30000;
        family.maternity_capital = 728922; // 728 921,90 руб., округлено до целого рубля

        printf("\nУ Алисы и Боба родился ребёнок в %d.%d!\n", month, year);
        printf("Семья получила материнский капитал: %lld руб.\n",
            family.maternity_capital);
    }

    if (!family.children) return;

    // Ежемесячные расходы на ребёнка. Раз в год учитываем инфляцию.
    if (month == 1
        and !(year == family.child_birth_year && month == family.child_birth_month)) {
        family.child_monthly_expenses =
            static_cast<RUB>(family.child_monthly_expenses * 1.04 + 0.5);
    }

    family.cash -= family.child_monthly_expenses;
    ++family.child_age_months;

    // Если ипотека уже оформлена, капитал идёт на досрочное погашение.
    // Если ипотека ещё не оформлена, капитал сохраняется для первоначального взноса.
    if (family.mortgage_started and family.maternity_capital > 0
        and family.mortgage_debt > 0) {
        const RUB repayment =
            (family.maternity_capital < family.mortgage_debt)
            ? family.maternity_capital : family.mortgage_debt;

        family.mortgage_debt -= repayment;
        family.maternity_capital -= repayment;
        family.maternity_capital_used += repayment;

        printf("Материнский капитал направлен на досрочное погашение: %lld руб.\n",
            repayment);
    }
}

void mortgage_process(const int year, const int month)
{
    if (!family.marriage_done or family.mortgage_done) return;

    // Пока первоначального взноса нет, семья продолжает снимать жильё.
    if (!family.mortgage_started) {
        const RUB available = alice.bank_bill + bob.bank_bill;
        flat.first_pay = flat.start_cost * flat.down_payment_percent;

        // Материнский капитал покрывает часть первоначального взноса.
        const RUB capital_for_down_payment =
            (family.maternity_capital < flat.first_pay)
            ? family.maternity_capital : flat.first_pay;
        const RUB personal_part = flat.first_pay - capital_for_down_payment;

        if (available < personal_part) {
            family.cash -= family.rent;
            family.rent_paid_mortgage += family.rent;
            return;
        }

        // Личные накопления Алисы и Боба расходуются пропорционально.
        if (personal_part > 0 and available > 0) {
            const RUB alice_share = personal_part * alice.bank_bill / available;
            const RUB bob_share = personal_part - alice_share;
            alice.bank_bill -= alice_share;
            bob.bank_bill -= bob_share;
        }

        family.maternity_capital -= capital_for_down_payment;
        family.maternity_capital_used += capital_for_down_payment;

        if (capital_for_down_payment > 0) {
            printf("Материнский капитал включён в первоначальный взнос: %lld руб.\n",
                capital_for_down_payment);
        }

        family.mortgage_debt = flat.start_cost - flat.first_pay;
        family.mortgage_payment = calculate_mortgage_payment(
            family.mortgage_debt, flat.percent, family.mortgage_years);
        family.mortgage_started = true;
        family.mortgage_purchase_year = year;
        family.mortgage_purchase_month = month;

        printf("\nКвартира куплена в ипотеку: %d.%d\n", month, year);
        printf("Стоимость квартиры: %.2d руб.\n", flat.start_cost);
        printf("Первоначальный взнос: %.2d руб.\n", flat.first_pay);
    }

    if (family.mortgage_started and !family.mortgage_done) {
        const RUB interest = family.mortgage_debt * flat.percent / 12.0;
        RUB payment = family.mortgage_payment;

        if (payment > family.mortgage_debt + interest) {
            payment = family.mortgage_debt + interest;
        }

        family.cash -= payment;
        family.mortgage_interest_paid += interest;
        family.mortgage_debt += interest;
        family.mortgage_debt -= payment;
        ++family.mortgage_months_paid;

        if (family.mortgage_debt <= 0.01) {
            family.mortgage_debt = 0.0;
            family.mortgage_done = true;
            printf("Ипотека полностью выплачена в %d.%d\n", month, year);
        }
    }
}


void saving_process(const int year, const int month)
{
    if (!family.marriage_done or family.saving_done) return;

    family.saving_budget += family.monthly_family_income;

    if (family.children) {
        family.saving_budget -= family.child_monthly_expenses;
    }

    family.saving_budget -= family.rent;
    family.rent_paid_saving += family.rent;

    if (family.saving_budget > 0) {
        family.saving_cash += family.saving_budget;
        family.saving_budget = 0;
    }
    family.saving_cash *= (1.0 + 0.06 / 12.0);

    if (family.saving_cash >= flat.start_cost) {
        family.saving_done = true;
        family.saving_purchase_year = year;
        family.saving_purchase_month = month;
        printf("\nКвартира без ипотеки куплена в %d.%d\n", month, year);
        printf("Накоплено: %.2d руб.; стоимость: %.2d руб.\n",
            family.saving_cash, flat.start_cost);
    }
}


void broken_appliances()
{
    double broken_appliances_chance = distrib(gen);
    if (broken_appliances_chance < 0.3) {
        family.cash -= static_cast<RUB>(family.appliance_repair_cost * distrib(gen));
    }
}

void housing_result()
{
    printf("\n========== ЖИЛЬЁ: ИТОГИ СЦЕНАРИЕВ ==========\n");
    printf("Ежемесячный платёж по оформленной ипотеке: %.2d руб.\n", family.mortgage_payment);
    printf("Проценты банку за весь период: %.2d руб.\n", family.mortgage_interest_paid);
    printf("Остаток ипотечного долга: %.2d руб.\n", family.mortgage_debt);
    printf("Материнский капитал использован: %lld руб.\n",
        family.maternity_capital_used);
    printf("Остаток материнского капитала: %lld руб.\n",
        family.maternity_capital);
    if (family.children) {
        printf("Возраст ребёнка на конец моделирования: %d лет и %d месяцев\n",
            family.child_age_months / 12, family.child_age_months % 12);
    }
    printf("Аренда в ипотечном сценарии: %.2d руб.\n", family.rent_paid_mortgage);
    printf("Потрачено на ипотеку %.2d руб.\n", family.rent_paid_mortgage + family.mortgage_payment*20*12);

    if (family.mortgage_started)
        printf("Покупка в ипотеку: %d.%d\n",
            family.mortgage_purchase_month, family.mortgage_purchase_year);
    else
        printf("Ипотека не оформлена: не хватило первоначального взноса.\n");

    printf("\nСценарий накопления без ипотеки:\n");
    printf("Накоплено: %.2d руб.\n", family.saving_cash);
    printf("Аренда: %.2d руб.\n", family.rent_paid_saving);
    printf("Остаток семейного бюджета в сценарии накопления: %.2d руб.\n",
        family.saving_budget);
    if (family.saving_done)
        printf("Покупка без ипотеки: %d.%d\n",
            family.saving_purchase_month, family.saving_purchase_year);
    else
        printf("За период моделирования накопить на квартиру не удалось.\n");
    printf("============================================\n");
}


void year_result(const int month)
{
    if ((month == 12)) {
        printf("Alice salary at the end of year = %d\n", alice.salary);
        printf("Alice cash at the end of year = %d\n", alice.cash);
        printf("================= \n");
        printf("Bob salary at the end of year = %d\n", bob.salary);
        printf("Bob cash at the end of year = %d\n", bob.cash);
        printf("\n");
    }
}


void simulation()
{
    int year = 2026;
    int month = 9;

    while (not (year == 2067 and month == 9) and alice.live) {

        update_inflation(month);
        flat_cost(month);
        family_rent_inflation(month);

        family.monthly_family_income = 0.0;

        alice_salary(year, month);
        alice_food(month);
        alice_rent(month);
        alice_poverty();
        alice_sick();
        alice_medical_tax_deduction(month);
        alice_car(year);
        alice_home_bills(month);
        alice_accidental_spending_of_money();
        alice_get_cat(year);
        alice_cat(year, month);
        alice_nails(month);
        alice_haire(month);
        alice_fitnes(month);
        alice_get_computer(year);
        alice_car_broken();
        alice_casino();
        alice_second_job();
        alice_bank_bill();
        alice_lost_job();
        alice_find_job();
        education_process(year, month);
        freelance_process(year, month);

        bob_salary(year, month);
        bob_food(month);
        bob_home_bills(month);
        bob_rent(month);
        bob_poverty();
        bob_accidental_spending_of_money();
        bob_dog(year, month);
        bob_sick();
        bob_medical_tax_deduction(month);
        bob_car_broken();
        bob_bank_bill();
        bob_fitnes(month);
        bob_second_job();
        bob_lost_job();
        bob_find_job();
        car_wash_open(year, month);
        car_wash_process(year, month);

        alice_get_bank();

        wedding(year, month);
        count_marrige(month);
        child_process(year, month);

        mortgage_process(year, month);
        saving_process(year, month);
        family_holiday(year, month);
        broken_appliances();

        alice_poverty();
        bob_poverty();

        year_result(month);

        ++month;
        if (month == 13) {
            ++year;
            month = 1;
        }
    }
}


void alice_init()
{
    alice.cash = 50000.0;
    alice.salary = 70000.0;
    alice.deposit = 0.0;
    alice.pet = false;
    alice.get_pet = false;
    alice.pet_age_months = 0;
    alice.pet_birth_year = 0;
    alice.pet_birth_month = 0;
    alice.pet_death_checked_year = 0;
    alice.pet_monthly_expenses = 0;
    alice.pet_total_expenses = 0;
    alice.live = true;
    alice.bank_bill = 30000;
    alice.have_children = false;
    alice.deposit_done = false;
    alice.have_car = false;
    alice.already_sick = 0;
    alice.new_computer = false;
    alice.get_job = true;
    alice.job_month = 0;
    alice.save_salary = 0;
    alice.food_cost = 10000;
    alice.home_bills_cost = 10000;
    alice.rent_cost = 40000;
    alice.car_monthly_cost = 15000;
    alice.car_small_repair_cost = 10000;
    alice.car_large_repair_cost = 50000;
    alice.accidental_spending_limit = 5000;
    alice.medical_spending_limit = 10000;
    alice.nails_cost = 1800;
    alice.hair_cost = 2100;
    alice.fitness_cost = 1800;
    alice.computer_cost = 80000;
    alice.car_purchase_cost = 500000;
}


void alice_bank_init()
{
    alice_bank.bank_calss = 0;
    alice_bank.bank_month = 12;
}


void education_init()
{
    alice_education.current_course = 0;
    alice_education.months_in_course = 0;
    alice_education.courses_completed = 0;
    alice_education.programming_skill = 0;
    alice_education.course_expenses = 0;
    alice_education.portfolio_ready = false;
}


void alice_print()
{
    printf("Alice salary = %d\n", alice.salary);
    printf("Alice cash = %d\n", alice.cash);
    printf("Alice deposit = %d\n", alice.deposit);
    printf("Alice bank's bill = %d\n", alice.bank_bill);
}


void bob_init()
{
    bob.cash = 30000;
    bob.salary = 80000;
    bob.deposit = 100000;
    bob.pet = true;
    bob.get_pet = true;
    bob.pet_age_months = 3 * 12; // На старте симуляции собаке 3 года
    bob.pet_birth_year = 2023;
    bob.pet_birth_month = 9;
    bob.pet_death_checked_year = 2026;
    bob.pet_monthly_expenses = 15000;
    bob.pet_total_expenses = 0;
    bob.live = true;
    bob.bank_bill = 20000;
    bob.have_children = false;
    bob.deposit_done = false;
    bob.have_car = true;
    bob.already_sick = 0;
    bob.new_computer = true;
    bob.get_job = true;
    bob.job_month = 0;
    bob.save_salary = 0;
    bob.business_owner = false;
    bob.food_cost = 15000;
    bob.home_bills_cost = 10000;
    bob.rent_cost = 50000;
    bob.car_monthly_cost = 0;
    bob.car_small_repair_cost = 10000;
    bob.car_large_repair_cost = 50000;
    bob.accidental_spending_limit = 10000;
    bob.medical_spending_limit = 10000;
    bob.nails_cost = 0;
    bob.hair_cost = 0;
    bob.fitness_cost = 2500;
    bob.computer_cost = 0;
    bob.car_purchase_cost = 0;
}


void bob_bank_init()
{
    bob_bank.bank_calss = 0;
    bob_bank.bank_month = 24;
}


void bob_print()
{
    printf("Bob salary = %d\n", bob.salary);
    printf("Bob cash = %d\n", bob.cash);
    printf("Bob deposit = %d\n", bob.deposit);
    printf("Bob bank's bill = %d\n", bob.bank_bill);
}


void flat_print()
{
    printf("Flat cost = %d\n", flat.start_cost);
    printf("wedding mont = %d\n", family.wedding_month);
}


void family_init()
{
    family.cash = 0.0;
    family.children = false;
    family.mortgage_done = false;
    family.mortgage_bills = 0.0;
    family.monthly_family_income = 0.0;
    family.marriage_done = false;
    family.marriage_years = 0;
    family.wedding_year = 0;
    family.wedding_month = 0;

    family.rent = 70000.0;
    family.rent_paid_mortgage = 0.0;
    family.rent_paid_saving = 0.0;

    family.saving_budget = 0.0;
    family.saving_cash = 0.0;
    family.saving_done = false;
    family.saving_purchase_year = 0;
    family.saving_purchase_month = 0;

    family.mortgage_debt = 0.0;
    family.mortgage_payment = 0.0;
    family.mortgage_interest_paid = 0.0;
    family.child_age_months = 0;
    family.child_birth_year = 0;
    family.child_birth_month = 0;
    family.child_monthly_expenses = 30000;
    family.maternity_capital = 0;
    family.maternity_capital_used = 0;
    family.holiday_cost = 100000;
    family.holiday_child_cost = 30000;
    family.appliance_repair_cost = 15000;
    family.wedding_cost = 1500000;
    family.mortgage_years = 20;
    family.mortgage_months_paid = 0;
    family.mortgage_started = false;
    family.mortgage_purchase_year = 0;
    family.mortgage_purchase_month = 0;

}


void flat_init()
{
    flat.start_cost = 20000000;
    flat.inflation = 1.04;
    flat.percent = 0.13; // 13% годовых — предполагаемая ставка с 2030 года
    flat.down_payment_percent = 0.15; // Первоначальный взнос 15%
}


void freelance_init()
{
    alice_freelance.opened = false;
    alice_freelance.orders = 0;
    alice_freelance.clients = 0;
    alice_freelance.reputation = 0;
    alice_freelance.revenue = 0;
    alice_freelance.expenses = 0;
    alice_freelance.total_profit = 0;
    alice_freelance.taxes_paid = 0;
    alice_freelance.tax_rate = 0.06;
    alice_freelance.tax_bonus_remaining = 10000;
}


void freelance_result()
{
    printf("\n========== ФРИЛАНС АЛИСЫ ==========\n");

    if (!alice_freelance.opened) {
        printf("Алиса не начала заниматься фрилансом.\n");
        printf("===================================\n");
        return;
    }

    printf("Выполнено заказов: %d\n",
        alice_freelance.orders);

    printf("Количество клиентов: %d\n",
        alice_freelance.clients);

    printf("Репутация: %d\n",
        alice_freelance.reputation);

    printf("Общая выручка: %lld руб.\n",
        alice_freelance.revenue);

    printf("Расходы на бизнес: %lld руб.\n",
        alice_freelance.expenses);

    printf("Общая прибыль: %lld руб.\n",
        alice_freelance.total_profit);

    printf("===================================\n");
}


void education_result()
{
    printf("\n========== ОБУЧЕНИЕ АЛИСЫ ==========\n");

    printf("Пройдено курсов: %d из 3\n",
        alice_education.courses_completed);

    printf("Навык программирования: %d/100\n",
        alice_education.programming_skill);

    printf("Потрачено на обучение: %lld руб.\n",
        alice_education.course_expenses);

    if (alice_education.portfolio_ready) {
        printf("Портфолио подготовлено.\n");
    }
    else {
        printf("Обучение не завершено.\n");
    }

    printf("====================================\n");
}


void car_wash_init()
{
    car_wash = {};

    car_wash.opened = false;
    car_wash.cash = 0;
    car_wash.reputation = 0;
    car_wash.tax_year = 0;
    car_wash.average_service_price = 5000;
    car_wash.equipment_cost = 0;
    car_wash.employee_salary = 60000;
    car_wash.manager_salary = 80000;
    car_wash.fixed_costs_base = 70000;
    car_wash.supplies_per_client = 650;
    car_wash.repair_min = 25000;
    car_wash.repair_range = 75000;
    car_wash.costs_inflated_year = 0;
}


int main()
{
    SetConsoleOutputCP(CP_UTF8);
    alice_init();
    alice_bank_init();
    education_init();
    freelance_init();
    bob_init();
    bob_bank_init();
    flat_init();
    family_init();
    car_wash_init();
    simulation();
    alice_print();
    bob_print();
    flat_print();
    housing_result();
    pet_result(alice, "Алиса", "кошка");
    pet_result(bob, "Боб", "собака");
    education_result();
    freelance_result();
    
}
