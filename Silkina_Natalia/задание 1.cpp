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
    bool pet;
    bool live;
    bool have_children;
    bool deposit_done;
    bool have_car;
    int already_sick;
    bool new_computer;
    bool get_job;
    int job_month;
    RUB save_salary;
};

struct Flat {
    RUB start_cost;
    double inflation;
    RUB first_pay;
    RUB month_pay;
    int count_month;
    double percent;
    double down_payment_percent; // Доля первоначального взноса
};

struct Education {
    int current_course;          // Номер текущего курса
    int months_in_course;        // Сколько месяцев учится на текущем курсе
    int courses_completed;       // Количество завершённых курсов
    int programming_skill;       // Навык программирования от 0 до 100
    RUB course_expenses;         // Все расходы на обучение
    bool portfolio_ready;       // Готово ли портфолио
};

struct Freelance {
    bool opened;                 // Начала ли Алиса фрилансить
    int orders;                  // Всего выполнено заказов
    int clients;                 // Количество клиентов
    int reputation;              // Репутация
    RUB revenue;                 // Общая выручка
    RUB expenses;                // Общие расходы
    RUB total_profit;            // Общая прибыль
};


struct Person alice;
struct Person bob;
struct Family family;

struct Bank alice_bank;
struct Bank bob_bank;

struct Flat flat;

struct Education alice_education;
struct Freelance alice_freelance;

void bob_salary(const int year, const int month)
{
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
    RUB food = 10000;

    if (month == 1) {
        food *= 1.04;
    }

    alice.cash -= food;
}


void bob_food(const int month)
{
    RUB food = 15000;

    if (month == 1) {
        food *= 1.04;
    }

    bob.cash -= food;
}


void alice_home_bills(const int month)
{
    RUB bills = 10000.0;

    if (month == 1) {
        bills *= 1.04;
    }

    if (!family.marriage_done) {
        alice.cash -= bills;
    }
}


void bob_home_bills(const int month)
{
    RUB bills = 10000.0;

    if (month == 1) {
        bills *= 1.04;
    }

    if (!family.marriage_done) {

        bob.cash -= bills;

    }
}


void alice_rent(const int month)
{
    RUB rent = 40000.0;

    if (month == 1) {
        rent *= 1.04;
    }

    if (!family.marriage_done) {
        if (month >= 4 and month <= 8) {
            alice.cash -= rent * 0.98;
        }
        else {
            alice.cash -= rent;
        }
    }
}


void bob_rent(const int month)
{
    RUB rent = 50000.0;

    if (month == 1) {
        rent *= 1.04;
    }
    if (!family.marriage_done) {
        if (month >= 4 and month <= 9) {
            bob.cash -= rent * 0.98;
        }
        else {
            bob.cash -= rent;
        }
    }

}


void alice_car(const int year)
{
    if (alice.cash > 500000.0 && !alice.have_car) {
        alice.cash -= 500000.0;
        alice.have_car = true;
    }

    if (alice.have_car) {
        alice.cash -= 15000.0;
    }
}


void alice_car_broken()
{
    if (alice.have_car) {
        double car_broken_chance = distrib(gen);
        if (car_broken_chance < 0.3) {
            alice.cash -= 10000;
        }

        if (car_broken_chance > 0.8) {
            alice.cash -= 50000;
        }
    }
}


void bob_car_broken()
{
    if (bob.have_car) {
        double car_broken_chance = distrib(gen);
        if (car_broken_chance < 0.3) {
            bob.cash -= 10000;
        }

        if (car_broken_chance > 0.8) {
            bob.cash -= 50000;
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

    sick_chance = distrib(gen);

    if (sick_chance < 0.4 and alice.already_sick > 3) {
        alice.cash -= 5000.0;
        alice.already_sick = 0;
    }
    else {
        alice.already_sick++;
    }
}


void bob_sick()
{
    double sick_chance;

    sick_chance = distrib(gen);

    if (sick_chance < 0.4 and bob.already_sick > 3) {
        bob.cash -= 5000.0;
        bob.already_sick = 0;
    }
    else {
        bob.already_sick++;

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
    double lost_job_chance = distrib(gen);

    if (lost_job_chance < 0.2 and bob.get_job and bob.job_month >=3) {
        bob.get_job = false;
        bob.save_salary = bob.salary;
        bob.salary = 0;
        bob.job_month = 0;
    }
    else {
        ++alice.job_month;
    }
}


void alice_find_job() {
    if (!alice.get_job) {
        alice.get_job = true;
        alice.salary = alice.save_salary;
    }
}

void bob_find_job() {
    if (!bob.get_job) {
        bob.get_job = true;
        bob.salary = bob.save_salary;
    }
}


void alice_accidental_spending_of_money()
{
    RUB random_spending = distrib(gen) * 5000.0;
    alice.cash -= random_spending;
}


void bob_accidental_spending_of_money()
{
    RUB random_spending = distrib(gen) * 10000.0;
    bob.cash -= random_spending;
}


void alice_get_cat(const int year)
{
    if (year >= 2030 and !alice.pet) {
        alice.pet = true;
    }
}


void alice_cat(const int year)
{
    if (alice.pet) {
        alice.cash -= 15000.0;
    }
}


void bob_dog()
{
    bob.cash -= 15000.0;
}


void alice_nails(const int month)
{
    RUB nails = 1800.0;

    if (month == 1) {
        nails += 100.0;
    }

    alice.cash -= nails;
}


void alice_haire(const int month)
{
    RUB haire = 2100.0;

    if (month == 1) {
        haire += 200.0;
    }

    if (month % 3 == 0) {
        alice.cash -= haire;
    }
}


void alice_get_computer(const int year)
{
    if (year >= 2028 and alice.cash - 80000.00 > 50000.0 and !alice.new_computer) {
        alice.new_computer = true;
        alice.cash -= 80000;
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
    RUB fitnes = 1800;

    if (month == 1) {
        fitnes += 200;
    }

    alice.cash -= fitnes;

}


void bob_fitnes(const int month)
{
    RUB fitnes = 2500;

    if (month == 1) {
        fitnes += 200;
    }

    bob.cash -= fitnes;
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

    RUB cost = course_cost(alice_education.current_course);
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

    RUB monthly_expenses = 1500;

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
                order_cost = 8000 + distrib(gen) * 7000;
            }
            else if (alice_education.programming_skill < 80) {
                order_cost = 20000 + distrib(gen) * 15000;
            }
            else {
                order_cost = 40000 + distrib(gen) * 20000;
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

    RUB monthly_profit = monthly_revenue - monthly_expenses;

    alice.cash += monthly_profit;

    alice_freelance.revenue += monthly_revenue;
    alice_freelance.expenses += monthly_expenses;
    alice_freelance.total_profit += monthly_profit;
}


void wedding(const int year, const int month)
{
    if (year >= 2030 and !family.marriage_done) {
        if (bob.bank_bill + alice.bank_bill >= 1500000) {
            family.marriage_done = true;
            family.wedding_month = month;
            alice.bank_bill -= 500000;
            bob.bank_bill -= 1000000;
            printf("Alice and Bob get married at  %d", month);
            printf(". %d\n", year);
        }
        else if (bob.bank_bill + bob.deposit + alice.bank_bill + alice.deposit >= 1500000) {
            bob.bank_bill += bob.deposit;
            bob.deposit = 0;
            alice.bank_bill += alice.deposit;
            alice.deposit = 0;
            bob.bank_bill -= 1000000;
            alice.bank_bill -= 500000;
            family.marriage_done = true;
            family.wedding_month = month;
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
        family.cash -= 100000;
        if (family.children) {
            family.cash -= 30000;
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


void mortgage_process(const int year, const int month)
{
    if (!family.marriage_done or family.mortgage_done) return;

    // Пока первоначального взноса нет, семья продолжает снимать жильё.
    if (!family.mortgage_started) {
        const RUB available = alice.bank_bill + bob.bank_bill;
        flat.first_pay = flat.start_cost * flat.down_payment_percent;

        if (available < flat.first_pay) {
            family.cash -= family.rent;
            family.rent_paid_mortgage += family.rent;
            return;
        }

        // Первоначальный взнос списывается пропорционально накоплениям.
        const RUB alice_share = flat.first_pay * alice.bank_bill / available;
        const RUB bob_share = flat.first_pay - alice_share;
        alice.bank_bill -= alice_share;
        bob.bank_bill -= bob_share;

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
        family.cash -= 15000 * distrib(gen);
    }
}

void housing_result()
{
    printf("\n========== ЖИЛЬЁ: ИТОГИ СЦЕНАРИЕВ ==========\n");
    printf("Ежемесячный платёж по оформленной ипотеке: %.2d руб.\n", family.mortgage_payment);
    printf("Проценты банку за весь период: %.2d руб.\n", family.mortgage_interest_paid);
    printf("Остаток ипотечного долга: %.2d руб.\n", family.mortgage_debt);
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

        flat_cost(month);
        family_rent_inflation(month);

        family.monthly_family_income = 0.0;

        alice_salary(year, month);
        alice_food(month);
        alice_rent(month);
        alice_poverty();
        alice_sick();
        alice_car(year);
        alice_home_bills(month);
        alice_accidental_spending_of_money();
        alice_get_cat(year);
        alice_cat(year);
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
        bob_dog();
        bob_sick();
        bob_car_broken();
        bob_bank_bill();
        bob_fitnes(month);
        bob_second_job();
        bob_lost_job();
        bob_find_job();

        alice_get_bank();

        wedding(year, month);
        count_marrige(month);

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
    simulation();
    alice_print();
    bob_print();
    flat_print();
    housing_result();
    freelance_result();
    education_result();
    
}
