#include <stdio.h>
#include <random>
#include <cmath>

std::random_device rd;
std::mt19937 gen(rd());
std::uniform_real_distribution<> distrib(0.0, 1.0);

//typedef double RUB;
using RUB = double;

struct Family {
    RUB cash;
    bool children;
    bool mortgage_done;
    bool marriage_done;
    int marriage_years;
    int wedding_month;
    RUB mortgage_bills;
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
};

struct Flat {
    RUB start_cost;
    double inflation;
    RUB first_pay;
    RUB month_pay;
    int count_month;
    double percent;
};

struct Person alice;
struct Person bob;
struct Family family;

struct Bank alice_bank;
struct Bank bob_bank;

struct Flat flat;

void bob_salary(const int year, const int month)
{
    if (month == 1) {
        bob.salary *= 1.10;
    }
    if (family.marriage_done) {
        family.cash += bob.salary * 0.5;
        bob.cash += bob.salary * 0.5;
    }
    else {
        bob.cash += bob.salary;
    }
}

void alice_salary(const int year, const int month)
{
    if(month == 1) {  // Promotion
        alice.salary *= 1.10;
    }
    if (family.marriage_done) {
        family.cash += 0.5 * alice.salary;
        alice.cash += 0.5 * alice.salary;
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
    else return;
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
    else return;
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

    else return;
    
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
    else return;

}

void alice_car(const int year)
{
    if (alice.cash > 500000.0 && !alice.have_car) {
        alice.cash -= 500000.0;
        alice.have_car = true;
    }
    else return;

    if (alice.have_car) {
        alice.cash -= 15000.0;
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
        alice.deposit  *= 1.1;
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
        printf("Alice sick at this month %f\n", alice.cash);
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
        printf("Bob sick at this month \n");
    }
    else {
        bob.already_sick++;

    }
}

void alice_accidental_spending_of_money()
{
    double random_spending = distrib(gen)*5000.0;
    alice.cash -= random_spending;
}

void bob_accidental_spending_of_money()
{
    double random_spending = distrib(gen) * 10000.0;
    bob.cash -= random_spending;
}

void alice_get_cat(const int year)
{
    if (year >= 2030 and !alice.pet){
        alice.pet = true;
    }
    else return;
}

void alice_cat(const int year)
{
    if (alice.pet) {
        alice.cash -= 15000.0;
    }
    else return;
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
    else return;
}

void alice_get_computer(const int year)
{
    if (year >=2028 and alice.cash - 80000.00 > 50000.0 and !alice.new_computer) {
        alice.new_computer = true;
        alice.cash -= 80000;
    }
    else return;
}

void alice_poverty()
{
    if (alice.cash <= 0.0 ) {
        if (alice.bank_bill > 40000.0) {
            alice.cash += alice.bank_bill * 0.5;
            alice.bank_bill *= 0.5;
        }
        else {
            alice.cash += alice.bank_bill;
            alice.bank_bill = 0;
        }

     }
    else if (alice.cash <= 0 and alice.bank_bill == 0) {
        alice.cash = alice.deposit;
        alice.deposit = 0;
    }
    else return;
}   

void bob_poverty()
{
    if (bob.cash <= 0) {
        if (bob.bank_bill > 40000.0) {
            bob.cash += bob.bank_bill * 0.5;
            bob.bank_bill *= 0.5;
        }
        else {
            bob.cash += bob.bank_bill;
            bob.bank_bill = 0;
        }

    }
    else if (bob.cash <= 0 and bob.bank_bill == 0) {
        bob.cash = bob.deposit;
        bob.deposit = 0;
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
    RUB fitnes = 1800.0;

    if (month == 1) {
        fitnes += 200.0;
    }

    alice.cash -= fitnes;

}

void bob_fitnes(const int month)
{
    RUB fitnes = 2500.0;

    if (month == 1) {
        fitnes += 200.0;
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

void alice_bank_bill() // накопительный счет
{
    alice.bank_bill += alice.salary * 0.10;
    alice.bank_bill *= (1+0.06/12.0);
}

void bob_bank_bill() // накопительный счет
{
    bob.bank_bill += bob.salary * 0.10;
    bob.bank_bill *= (1 + 0.06 / 12.0);
}

void wedding(const int year, const int month)
{
    if (year >= 2030 and !family.marriage_done) {
        if (bob.bank_bill + alice.bank_bill >= 1500000.0) {
            family.marriage_done = true;
            family.wedding_month = month;
            alice.bank_bill -= 500000.0;
            bob.bank_bill -= 1000000.0;
            printf("Alice and Bob get married at  %d", month);
            printf(". %d\n", year);
        }
        else if (bob.bank_bill + bob.deposit + alice.bank_bill + alice.deposit >= 1500000) {
            bob.bank_bill += bob.deposit;
            bob.deposit = 0.0;
            alice.bank_bill += alice.deposit;
            alice.deposit = 0.0;
            bob.bank_bill -= 1000000.0;
            alice.bank_bill -= 500000.0;
            family.marriage_done = true;
            family.wedding_month = month;
            printf("Alice and Bob get married at  %d", month);
            printf(". %d\n", year);
        }
        else return;
    }
    else return;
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
    if (!family.marriage_done and month == 1) {
        flat.start_cost *= 1.04;
        //printf("flat cost %f\n", flat.start_cost);
    }
    else return;
}

void mortgage()
{
    if (family.marriage_done) {
        flat.first_pay = 0.5 * flat.start_cost;

    }
}

void year_result(const int month)
{
    if ((month == 12)) {
        printf("Alice salary at the end of year = %f\n", alice.salary);
        printf("Alice cash at the end of year = %f\n", alice.cash);
        printf("================= \n");
        printf("Bob salary at the end of year = %f\n", bob.salary);
        printf("Bob cash at the end of year = %f\n", bob.cash);
        printf("\n");
    }
}

void simulation()
{
    int year = 2026;
    int month = 9;

    while (not (year == 2036 and month == 9) and alice.live) {
        alice_poverty();
        alice_salary(year, month);
        alice_food(month);
        alice_rent(month);
        alice_sick();
        alice_car(year);
        alice_home_bills(month);
        alice_accidental_spending_of_money();
        alice_cat(year);
        alice_nails(month);
        alice_haire(month);
        alice_get_computer(year);
        
        alice_casino();
        alice_second_job();
        alice_bank_bill();

        bob_salary(year, month);
        bob_accidental_spending_of_money();
        bob_dog();
        bob_food(month);
        bob_home_bills(month);
        bob_rent(month);
        bob_sick();
        bob_poverty();
        bob_bank_bill();

        alice_get_bank();

        wedding(year, month);
        count_marrige(month);

        flat_cost(month);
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
    alice.bank_bill = 30000.0;
    alice.have_children = false;
    alice.deposit_done = false;
    alice.have_car = false;
    alice.already_sick = 0;
    alice.new_computer = false;
}

void alice_bank_init() 
{
    alice_bank.bank_calss = 0;
    alice_bank.bank_month = 12;
}

void alice_print()
{
    printf("Alice salary = %f\n", alice.salary);
    printf("Alice cash = %f\n", alice.cash);
    printf("Alice deposit = %f\n", alice.deposit);
    printf("Alice bank's bill = %f\n", alice.bank_bill);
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
}

void bob_bank_init()
{
    bob_bank.bank_calss = 0;
    bob_bank.bank_month = 24;
}

void bob_print()
{
    printf("Bob salary = %f\n", bob.salary);
    printf("Bob cash = %f\n", bob.cash);
    printf("Bob deposit = %f\n", bob.deposit);
    printf("Bob bank's bill = %f\n", bob.bank_bill);
}

void flat_print()
{
    printf("Flat cost = %f\n", flat.start_cost);
    printf("wedding mont = %d\n", family.wedding_month);
}

void family_init()
{
    family.cash = 0.0;
    family.children = false;
    family.mortgage_done = false;
    family.mortgage_bills = 0.0;
    family.marriage_done = false;
    family.marriage_years = 0;
    family.wedding_month = 0;

}

void flat_init()
{
    flat.start_cost = 20000000;
    flat.inflation = 1.04;
    flat.percent = 0.2;
}

int main()
{
    alice_init();

    alice_bank_init();

    bob_init();

    bob_bank_init();

    flat_init();

    family_init();
    
    simulation();

    alice_print();

    bob_print();

    flat_print();
}