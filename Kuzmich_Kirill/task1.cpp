#include <iostream>
#include <string>
#include <iomanip>
#include <cmath>
#include <algorithm>
#include <random>

using RUB = unsigned long long int; // пишем суммы в рубля, но считаем на деле в копейках для избежания ошибок округления

namespace fnl { // fnl = financial
    constexpr RUB kopecks_per_ruble = 100;

    RUB rubles_to_kopecks(double rubles) {
        return rubles * kopecks_per_ruble;
    }
    double calculate_percentage(RUB value, double percent) {
        return value * percent / 100;
    }
    RUB round_to_ruble(double value) {
    return std::round(value / 100.0) * kopecks_per_ruble;
    }
    RUB math_round(double value) {
        return std::round(value);
    }
    RUB bank_round(double value) {
        if (std::fmod(value, 1.0) < 0.5) {
            return std::floor(value);
        }
        if (std::fmod(value, 1.0) > 0.5) {
            return std::ceil(value);
        }
        else {
            if (std::fmod(std::floor(value), 2.0) == 0) {
                return std::floor(value);
            }
            else {
                return std::ceil(value);
            }
        }
    }
}

struct Work {
    bool is_working;
    RUB salary;
    RUB bonus;
    double salary_indexation = 0.1;
};

struct Bank {
    RUB balance;
    RUB deposit;
    RUB savings_account;
};

struct Loan {
    RUB debt = 0;
    RUB payment = 0;
    RUB interest_paid = 0;

    double rate = 0.0;
    int months = 0;
};

using Credit = Loan;
using Mortgage = Loan;

struct Bank_rates {
    int deposit_rate = 11;
    int credit_rate = 20;
    int savings_account_rate = 6;
};

struct Tax {
    RUB income_month; // все доходы за месяц
    RUB income_year; // все доходы за год
    RUB income_last_year;

    RUB income_tax = 0;
    RUB income_tax_year = 0;
    RUB car_tax = 0;
    RUB property_tax = 0;

    RUB deduction_tax_medicine;
    RUB deduction_tax_education;
    RUB deduction_tax_mortgage;
};

struct Inflation {
    double food_inflation = 0.0855;
    double clothing_inflation = 0.0566;
    double medicine_inflation = 0.0790;
    double education_inflation = 0.0800;
    double internet_inflation = 0.0500;
    double mobile_communication_inflation = 0.0600;
    double entertainment_inflation = 0.0750;

    double electricity_inflation = 0.0889;
    double hot_water_inflation = 0.0982;
    double cold_water_inflation = 0.0982;
    double another_utilities_inflation = 0.0800;

    double car_inflation = 0.0500;
    double gasoline_inflation = 0.0600;
    double public_transport_inflation = 0.0550;

    double rent_inflation = 0.0700;
    double apartment_inflation = 0.0650;

    double veterinary_inflation = 0.0550;
};

struct Expenses {
    RUB food;
    RUB clothing;
    RUB education;
    RUB internet;
    RUB mobile_communication;
    RUB entertainment;

    RUB electricity;
    RUB hot_water;
    RUB cold_water;
    RUB another_utilities;

    RUB public_transport;

    RUB rent;
};

struct Medicine {
    bool is_healhy;
    RUB medical_tests_cost;
    RUB medical_procedures_cost;
    RUB medicine_cost;
};

struct Car {
    bool is_car = false;
    bool is_car_insured = false;
    RUB car_price;
    RUB gasoline_price;
    RUB car_insurance_price;
    RUB car_year_maintenance_price; // ТО
    RUB car_tires_cange_price;
};

struct Flat {
    bool is_flat = false;
    RUB flat_price;
    RUB cadastral_price;
    double flat_price_inflation;
    int flat_area;
};

struct Person {
    std::string name;

    Work work;
    Tax tax;
    Bank bank;
    Expenses expenses;
    Medicine medicine;
    Car car;
    Flat flat;
    Credit credit;
    Mortgage mortgage;
};

struct Person kirill;
struct Person bob;

int global_tension = 60;

int random_tension_change(std::mt19937& generator) {
    std::discrete_distribution<int> distribution{
        9,  // вероятность снижения на 5
        10, // вероятность снижения на 4
        10, // вероятность снижения на 3
        9,  // вероятность снижения на 2
        8,  // вероятность снижения на 1
        7,  // вероятность изменения на 0
        6,  // вероятность повышения на 1
        5,  // вероятность повышения на 2
        4,  // вероятность повышения на 3
        3,  // вероятность повышения на 4
        2   // вероятность повышения на 5
    };
    return distribution(generator) - 5; // смещаем диапазон на -5
}
void global_tension_update(std::mt19937& generator, int month) {
    if (month == 1) {

        int change = random_tension_change(generator);

        int new_tension = global_tension + change;

        if (new_tension > 100) {
            global_tension = 100;
        }
        else if (new_tension < 0) {
            global_tension = 0;
        }
        else {
            global_tension = new_tension;
        }
    }
}

void inflation_update(Inflation& inflation) {

    double tension = (global_tension - 51) / 50.0;

    inflation.food_inflation += tension * 0.07;
    inflation.clothing_inflation += tension * 0.04;
    inflation.medicine_inflation += tension * 0.07;
    inflation.education_inflation += tension * 0.05;
    inflation.internet_inflation += tension * 0.03;
    inflation.mobile_communication_inflation += tension * 0.04;
    inflation.entertainment_inflation += tension * 0.06;

    inflation.electricity_inflation += tension * 0.04;
    inflation.hot_water_inflation += tension * 0.04;
    inflation.cold_water_inflation += tension * 0.04;
    inflation.another_utilities_inflation += tension * 0.05;

    inflation.car_inflation += tension * 0.12;
    inflation.gasoline_inflation += tension * 0.06;
    inflation.public_transport_inflation += tension * 0.05;

    inflation.rent_inflation += tension * 0.08;
    inflation.apartment_inflation += tension * 0.13;

    inflation.veterinary_inflation += tension * 0.07;
}

RUB work_income_month_value (Person& person) {
    random_bonus(person);
    if (person.work.is_working == true) {
        return person.work.salary + person.work.bonus;
    }
    else {
        return 0;
    }
}

void income_month_value (Person& person) {
    person.tax.income_month = work_income_month_value(person);
}

void income_year_value (Person& person, int month) {
    if (month == 1) {
        person.tax.income_year = person.tax.income_month;
    }
    if (month > 1 and month < 13) {
        person.tax.income_year += person.tax.income_month;
    }
    if (month == 12) {
        person.tax.income_last_year = person.tax.income_year;
    }
}

RUB ndfl_tax_value(Person& person) {
    if (person.tax.income_year <= fnl::rubles_to_kopecks(2'400'000)) {
        person.tax.income_tax = fnl::round_to_ruble(
            fnl::calculate_percentage(person.tax.income_year, 13)
        );
    }
    else if (person.tax.income_year <= fnl::rubles_to_kopecks(5'000'000)) {
        person.tax.income_tax = fnl::round_to_ruble(
            fnl::rubles_to_kopecks(312'000) +
            fnl::calculate_percentage(person.tax.income_year - fnl::rubles_to_kopecks(2'400'000), 15)
        );
    }
    else if (person.tax.income_year <= fnl::rubles_to_kopecks(20'000'000)) {
        person.tax.income_tax = fnl::round_to_ruble(
            fnl::rubles_to_kopecks(702'000) +
            fnl::calculate_percentage(person.tax.income_year - fnl::rubles_to_kopecks(5'000'000), 18)
        );
    }
    else if (person.tax.income_year <= fnl::rubles_to_kopecks(50'000'000)) {
        person.tax.income_tax = fnl::round_to_ruble(
            fnl::rubles_to_kopecks(3'402'000) +
            fnl::calculate_percentage(person.tax.income_year - fnl::rubles_to_kopecks(20'000'000), 20)
        );
    }
    else {
        person.tax.income_tax = fnl::round_to_ruble(
            fnl::rubles_to_kopecks(9'402'000) +
            fnl::calculate_percentage(person.tax.income_year - fnl::rubles_to_kopecks(50'000'000), 22)
        );
    }
    person.tax.income_tax -= person.tax.income_tax_year;
    person.tax.income_tax_year += person.tax.income_tax;
    return person.tax.income_tax;
}

double property_tax_rate(RUB cadastral) {
    if (cadastral <= fnl::rubles_to_kopecks(7'000'000)) {
        return 0.001;
    }
    if (cadastral <= fnl::rubles_to_kopecks(20'000'000)) {
        return 0.0015;
    }
    if (cadastral <= fnl::rubles_to_kopecks(300'000'000)) {
        return 0.02;
    }
    if (cadastral > fnl::rubles_to_kopecks(300'000'000)){
        return 0.02
    }
}

RUB property_tax(const Flat& flat, int months_owned) {
    if (months_owned == 0 || flat.flat_area <= 20) {
        return 0;
    }
    double rate = property_tax_rate(flat.cadastral);
    int taxable_area = flat.flat_area - 20;
    double taxable_value = static_cast<long double>(flat.cadastral) * taxable_area / flat.flat_area;
    double tax = taxable_value * rate * months_owned / 12.0L;
    RUB full_rubles = std::llround(tax / 100.0);
    return fnl::rubles_to_kopecks(full_rubles);
}

int car_tax_rate(double hp) {
    if (hp <= 100) {
        return 24;
    }
    if (hp <= 150) {
        return 35;
    }
    if (hp <= 200) {
        return 50;
    }
    if (hp <= 250) {
        return 75;
    }
    return 150;
}

RUB car_tax(double hp, int months_owned) {
    int rate = car_tax_rate(hp);
    double tax = hp * rate * months_owned / 12.0;
    return fnl::rubles_to_kopecks(std::llround(tax));
}

bool payment_attempt(Person& person, RUB price) {
    if (person.bank.balance >= price) {
        return true;
    }
    else {
        return false;
    }
}

void food_expense(Person& person) {
    if (payment_attempt(person, person.expenses.food)) {
        person.bank.balance -= person.expenses.food;
    }
}

void clothing_expense(Person& person) {
    if (payment_attempt(person, person.expenses.clothing)) {
        person.bank.balance -= person.expenses.clothing;
    }
}

void education_expense(Person& person) {
    if (payment_attempt(person, person.expenses.education)) {
        person.bank.balance -= person.expenses.education;
    }
}

void internet_expense(Person& person) {
    if (payment_attempt(person, person.expenses.internet)) {
        person.bank.balance -= person.expenses.internet;
    }
}

void expense_month_value(Person& person, RUB price) {
    if (payment_attempt(person, price)) {
        person.bank.balance -= price;
    }
}

void mobile_communication_expense(Person& person) {
    if (payment_attempt(person, person.expenses.mobile_communication)) {
        person.bank.balance -= person.expenses.mobile_communication;
    }
}

void entertainment_expense(Person& person) {
    if (payment_attempt(person, person.expenses.entertainment)) {
        person.bank.balance -= person.expenses.entertainment;
    }
}

void utilities_expense(Person& person) {
    RUB total_utilities = person.expenses.electricity + person.expenses.hot_water + person.expenses.cold_water + person.expenses.another_utilities;
    if (payment_attempt(person, total_utilities)) {
        person.bank.balance -= total_utilities;
    }
}

void total_car_expenses(Person& person, int month) {
    RUB total_car_expenses = 0;

    if (month == 11 or month == 4) {
        total_car_expenses = person.car.car_tires_cange_price;
    }
    if (person.car.is_car_insured) {
        total_car_expenses += person.car.car_insurance_price;
    }
    if (month == 7) {
        total_car_expenses += person.car.car_year_maintenance_price;
    }
    total_car_expenses += person.car.gasoline_price;
    if (payment_attempt(person, total_car_expenses)) {
        person.bank.balance -= total_car_expenses;
    }
}

void transport_expense(Person& person) {
    if (person.car.is_car and person.car.is_car_insured) {
        total_car_expenses(person, month);
        }
    }
    else {
        if (payment_attempt(person, person.expenses.public_transport)) {
            person.bank.balance -= person.expenses.public_transport;
     }
}

void rent_expense(Person& person) {

    if (!person.flat.is_flat) {
         payment_attempt(person, person.expenses.rent);
    }
}

void kirill_initialization() { // пишем начальные значеия в рублях
    kirill.name = "Kirill";
    kirill.bank.balance = fnl::rubles_to_kopecks(300'000);

    kirill.work.is_working = true;
    kirill.work.salary = fnl::rubles_to_kopecks(100'000);
    kirill.work.bonus = fnl::rubles_to_kopecks(10'000);

    kirill.expenses.food = fnl::rubles_to_kopecks(25'000);
    kirill.expenses.clothing = fnl::rubles_to_kopecks(5'000);
    kirill.medicine.medicine = fnl::rubles_to_kopecks(2'000);
    kirill.expenses.education = fnl::rubles_to_kopecks(0);
    kirill.expenses.internet = fnl::rubles_to_kopecks(700);
    kirill.expenses.mobile_communication = fnl::rubles_to_kopecks(600);
    kirill.expenses.entertainment = fnl::rubles_to_kopecks(5'000);

    kirill.expenses.electricity = fnl::rubles_to_kopecks(1'500);
    kirill.expenses.hot_water = fnl::rubles_to_kopecks(1'000);
    kirill.expenses.cold_water = fnl::rubles_to_kopecks(500);
    kirill.expenses.another_utilities = fnl::rubles_to_kopecks(1'000);

    kirill.expenses.public_transport = fnl::rubles_to_kopecks(2'000);

    kirill.expenses.rent = fnl::rubles_to_kopecks(20'000);
}

void bob_initialization() { // пишем начальные значеия в рублях
    bob.name = "bob";
    bob.bank.balance = fnl::rubles_to_kopecks(250'000);

    bob.work.is_working = true;
    bob.work.salary = fnl::rubles_to_kopecks(90'000);
    bob.work.bonus = fnl::rubles_to_kopecks(9'000);

    bob.expenses.food = fnl::rubles_to_kopecks(20'000);
    bob.expenses.clothing = fnl::rubles_to_kopecks(4'000);
    bob.medicine.medicine = fnl::rubles_to_kopecks(1'500);
    bob.expenses.education = fnl::rubles_to_kopecks(0);
    bob.expenses.internet = fnl::rubles_to_kopecks(600);
    bob.expenses.mobile_communication = fnl::rubles_to_kopecks(500);
    bob.expenses.entertainment = fnl::rubles_to_kopecks(4'000);

    bob.expenses.electricity = fnl::rubles_to_kopecks(1'200);
    bob.expenses.hot_water = fnl::rubles_to_kopecks(800);
    bob.expenses.cold_water = fnl::rubles_to_kopecks(400);
    bob.expenses.another_utilities = fnl::rubles_to_kopecks(800);

    bob.expenses.public_transport = fnl::rubles_to_kopecks(1'500);
    bob.expenses.rent = fnl::rubles_to_kopecks(18'000);
}

void kirill_live_one_month() {
    income_month_value(kirill);
}

void bob_live_one_month() {
    income_month_value(bob);
}

void simulation() {
    int simulation_year = 2026;
    int simulation_month = 9;
    const int simulation_end_year = 2036;
    const int simulation_end_month = 9;
    while ( not ( simulation_year == simulation_end_year and simulation_month == simulation_end_month ) )
    {
        kirill_live_one_month();
        bob_live_one_month();
        ++simulation_month;
        if (simulation_month == 13) {
            simulation_month = 1;
            ++simulation_year;
        }
    }
}

void print_person (const Person& person) {
    std::cout << person.name << '\n';
    std::cout << person.bank.balance << '\n';
}

int main() {

    kirill_initialization();

    bob_initialization();

    simulation();

    print_person(kirill);

    print_person(bob);
}
