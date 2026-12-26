#include <iostream>
#include <string>
#include <iomanip>
#include <cmath>
#include <random>
#include <initializer_list>

using RUB = unsigned long long int; // пишем суммы в рубля, но считаем на деле в копейках для избежания ошибок округления

namespace fnl { // fnl = financial
    constexpr RUB kop_per_rub = 100;

    constexpr RUB rub_to_kop(RUB rubles) {
        return rubles * kop_per_rub;
    }
    RUB round_to_rub(double value) {
    return std::round(value / 100.0) * kop_per_rub;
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

class Random_events {

private:

    std::mt19937 generator;

public:

    bool chance(double probability);

    int number(int minimum, int maximum);

    double real_number(double minimum, double maximum);

    int multiple(std::initializer_list<double> weights);
};

struct Work {

    bool is_working;

    RUB salary = 0;
    RUB bonus = 0;

    double salary_indexation = 0.1;

    RUB bonus();

    RUB income_value();
};

class Bank {

private:

    RUB balance = 0;

    RUB reserve = fnl::rub_to_kop(20'000);

public:

    RUB deposit = 0;
    RUB savings_account = 0;

    RUB get_balance() const;

    void add_money(RUB amount);

    bool can_pay(RUB price) const;

    bool payment_attempt(RUB price);

    bool mandatory_payment_attemt(RUB price);
};

struct Bank_rates {

    int deposit_rate = 11;
    int credit_rate = 20;
    int savings_account_rate = 6;
};

struct Loan {

    RUB initial_debt = 0;
    RUB debt = 0;
    RUB payment = 0;
    RUB interest_paid = 0;
    RUB total_paid = 0;

    double rate = 0.0;
    double monthly_rate = 0.0;

    int initial_months = 0;
    int months = 0;

    int missed_payments = 0;

    bool is_active() const;

    bool initialization(RUB amount, double annual_rate, int term);

    RUB calculate_payment() const;

    RUB calculate_interest() const;

    bool monthly_payment(Bank& bank);

};

using Credit = Loan;
using Mortgage = Loan;

struct Tax {

    RUB income_month = 0; // все доходы за месяц
    RUB income_year = 0; // накопленный годовой доход 
    RUB paid_tax_year = 0; // уже уплаченный налог за год
    RUB income_last_year = 0;

    RUB income_tax = 0;
    RUB car_tax = 0;
    RUB property_tax = 0;

    RUB deduction_tax_medicine = 0;
    RUB deduction_tax_education = 0;
    RUB deduction_tax_mortgage = 0;

    RUB calculated_ndfl_year() const;

    RUB ndfl_tax_value();
};

struct Tax_rules {

    static constexpr RUB ndfl_limit_1 = fnl::rub_to_kop(2'400'000);
    static constexpr RUB ndfl_limit_2 = fnl::rub_to_kop(5'000'000);
    static constexpr RUB ndfl_limit_3 = fnl::rub_to_kop(20'000'000);
    static constexpr RUB ndfl_limit_4 = fnl::rub_to_kop(50'000'000);

    static constexpr double ndfl_rate_1 = 0.13;
    static constexpr double ndfl_rate_2 = 0.15;
    static constexpr double ndfl_rate_3 = 0.18;
    static constexpr double ndfl_rate_4 = 0.20;
    static constexpr double ndfl_rate_5 = 0.22;

    static constexpr RUB property_limit_1 = fnl::rub_to_kop(7'000'000);
    static constexpr RUB property_limit_2 = fnl::rub_to_kop(20'000'000);
    static constexpr RUB property_limit_3 = fnl::rub_to_kop(300'000'000);
    static constexpr RUB property_limit_4 = fnl::rub_to_kop(10'000'000'000);

    static constexpr double property_rate_1 = 0.001;
    static constexpr double property_rate_2 = 0.0015;
    static constexpr double property_rate_3 = 0.002;
    static constexpr double property_rate_4 = 0.02;
    static constexpr double property_rate_5 = 0.025;

    static constexpr int car_hp_limit_1 = 100;
    static constexpr int car_hp_limit_2 = 150;
    static constexpr int car_hp_limit_3 = 200;
    static constexpr int car_hp_limit_4 = 250;

    static constexpr RUB car_hp_rate_1 = fnl::rub_to_kop(24);
    static constexpr RUB car_hp_rate_2 = fnl::rub_to_kop(35);
    static constexpr RUB car_hp_rate_3 = fnl::rub_to_kop(50);
    static constexpr RUB car_hp_rate_4 = fnl::rub_to_kop(75);
    static constexpr RUB car_hp_rate_5 = fnl::rub_to_kop(150);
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

    RUB food = 0;
    RUB clothing = 0;
    RUB education = 0;
    RUB internet = 0;
    RUB mobile_communication = 0;
    RUB entertainment = 0;

    RUB electricity = 0;
    RUB hot_water = 0;
    RUB cold_water = 0;
    RUB another_utilities = 0;

    RUB public_transport = 0;

    RUB rent = 0;
};

struct Medicine {

    bool is_healthy;

    RUB medical_tests_cost = 0;
    RUB medical_procedures_cost = 0;
    RUB medicine_cost = 0;
};

struct Car {

    bool is_car = false;
    bool is_car_insured = false;

    int hp = 0;
    int month_owned_year = 0;

    RUB car_price = 0;
    RUB gasoline_price = 0;
    RUB car_insurance_price = 0;
    RUB car_year_maintenance_price = 0; // ТО
    RUB car_tires_change_price = 0;

    void update_car_ownership();

    RUB car_tax_value();

};

struct Flat {

    bool is_flat = false;

    RUB price_flat = 0;
    RUB cadastral_price = 0;

    int area = 0;
    int month_owned_year = 0;

    void update_flat_ownership();

    RUB property_tax_value();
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
// глобальные объекты
struct Person kirill;
struct Person bob;

Random_events events;
Inflation world_inflation;

int global_tension = 60;

int simulation_year = 2026;
int simulation_month = 9;
const int simulation_end_year = 2036;
const int simulation_end_month = 9;

bool Random_events::chance(double probability) {

    std::bernoulli_distribution distribution(probability);
    return distribution(generator);
}

int Random_events::number(int minimum, int maximum) {

    std::uniform_int_distribution<int> distribution(minimum, maximum);
    return distribution(generator);
}

double Random_events::real_number(double minimum, double maximum) {

    std::uniform_real_distribution<double> distribution(minimum, maximum);
    return distribution(generator);
}

int Random_events::multiple(std::initializer_list<double> weights) {
    
    std::discrete_distribution<int> distribution(weights);
    return distribution(generator);
}

int random_tension_change() {
    return events.multiple({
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
    }) - 5; // смещаем диапазон на -5
}
void global_tension_update(int month) {
    if (month == 1) {

        int change = random_tension_change();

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

    double tension = (global_tension - 55) / 50.0;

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

RUB Work::bonus() {

    int result = events.multiple({
        1, // нет премии
        2, // половина премии
        7  // полная премия
    })

    double factor = result / 2.0;
    return bonus * factor;
}

RUB Work::income_value() {
    
    if (is_working == true) {
        return salary + bonus();
    }
    else {
        return 0;
    }
}

RUB Bank::get_balance() const {

    return balance;
}

void Bank::add_money(RUB amount) {

    balance += amount;
}

bool Bank::can_pay(RUB price) const {

    return balance >= price;
}

bool Bank::mandatory_payment_attemt(RUB price) {

    if (can_pay(price)) {

        balance -= price;
        return true;
    }
    return false;
}

bool Bank::payment_attempt(RUB price) {

    if (can_pay(price) and balance - price >= reserve) {

        balance -= price;
        return true;
    }
    return false;
}

bool Loan::initialization(RUB amount, double annual_rate, int term) {

    if (amount == 0 or annual_rate < 0 or term <= 0) {
        return false;
    }

    if (is_active()) {
        return false;
    }

    initial_debt = amount;
    debt = amount;
    rate = annual_rate;
    initial_months = term;
    months = term;

    interest_paid = 0;
    total_paid = 0;
    missed_payments = 0;
    payment = calculate_payment();

    return true;
}

RUB Loan::calculate_payment() {

    if (debt == 0) {

        return 0;
    }

    monthly_payment =  = debt * monthly_rate * std::pow(1.0 + monthly_rate, months) / (std::pow(1.0 + monthly_rate, months) - 1)
    return fnl::math_round(monthly_payment);
}

RUB Loan::calculate_interest() {

    double interest = debt * monthly_rate;
    return fnl::math_round(interest);
}

bool Loan::monthly_payment(Bank& bank) {

    if (!is_active()) {
        return true;
    }

    RUB interest = calculate_interest();
    RUB actual_payment = payment;

    if (months == 1 || actual_payment > debt + interest) {

        actual_payment = debt + interest;
    }

    if (actual_payment <= interest) {

        return false;
    }

    if (!bank.mandatory_payment_attempt(actual_payment)) {

        ++missed_payments;
        return false;
    }

    RUB principal_payment = actual_payment - interest;
    debt -= principal_payment;
    interest_paid += interest;
    total_paid += actual_payment;
    --months;

    if (debt == 0) {

        months = 0;
    }

    return true;
}

void income_month_value(Person& person) {
    person.tax.income_month = person.work.income_value();
}

void income_year_value(Person& person, int month) {
    if (month == 1) {
        person.tax.income_year = person.tax.income_month;
        person.tax.paid_tax_year = 0;
    }
    if (month > 1 and month < 13) {
        person.tax.income_year += person.tax.income_month;
    }
    if (month == 12) {
        person.tax.income_last_year = person.tax.income_year;
    }
}

RUB Tax::calculated_ndfl_year() const {

    if (income_year < Tax_rules::ndfl_limit_1) {
        return fnl::round_to_rub(income_year * Tax_rules::ndfl_rate_1);
    }
    else if (income_year < Tax_rules::ndfl_limit_2) {
        return fnl::round_to_rub(Tax_rules::ndfl_limit_1 * Tax_rules::ndfl_rate_1
        + (income_year - Tax_rules::ndfl_limit_1) * Tax_rules::ndfl_rate_2);
    }
    else if (income_year < Tax_rules::ndfl_limit_3) {
        return fnl::round_to_rub(Tax_rules::ndfl_limit_1 * Tax_rules::ndfl_rate_1
        + (Tax_rules::ndfl_limit_2 - Tax_rules::ndfl_limit_1) * Tax_rules::ndfl_rate_2
        + (income_year - Tax_rules::ndfl_limit_2) *Tax_rules::ndfl_rate_3);
    }
    else if (income_year < Tax_rules::ndfl_limit_4) {
        return fnl::round_to_rub(Tax_rules::ndfl_limit_1 * Tax_rules::ndfl_rate_1
        + (Tax_rules::ndfl_limit_2 - Tax_rules::ndfl_limit_1) * Tax_rules::ndfl_rate_2
        + (Tax_rules::ndfl_limit_3 - Tax_rules::ndfl_limit_2) * Tax_rules::ndfl_rate_3
        + (income_year - Tax_rules::ndfl_limit_3) * Tax_rules::ndfl_rate_4);
    }
    else {
    return fnl::round_to_rub(Tax_rules::ndfl_limit_1 * Tax_rules::ndfl_rate_1
        + (Tax_rules::ndfl_limit_2 - Tax_rules::ndfl_limit_1) * Tax_rules::ndfl_rate_2
        + (Tax_rules::ndfl_limit_3 - Tax_rules::ndfl_limit_2) * Tax_rules::ndfl_rate_3
        + (Tax_rules::ndfl_limit_4 - Tax_rules::ndfl_limit_3) * Tax_rules::ndfl_rate_4
        + (income_year - Tax_rules::ndfl_limit_4) * Tax_rules::ndfl_rate_5);
    }
}

RUB Tax::ndfl_tax_value() {

    RUB total_tax = calculated_ndfl_year();

    income_tax = total_tax - paid_tax_year;
    paid_tax_year = total_tax;
    return income_tax;
}

RUB Flat::property_tax_value() {
    if (month_owned_year > 0 and area > 20) {

        double time_own_coef;

        if (month_owned_year < 12) {

            time_own_coef = month_owned_year / 12.0;
        }
        else {

            time_own_coef = 1.0;
        }

        double tax_base = cadastral_price * (1.0 - 20.0 / area);
        double rate;

        if (cadastral_price <= Tax_rules::property_limit_1) {

            rate = Tax_rules::property_rate_1;
        }
        else if (cadastral_price <= Tax_rules::property_limit_2) {

            rate = Tax_rules::property_rate_2;
        }
        else if (cadastral_price <= Tax_rules::property_limit_3) {

            rate = Tax_rules::property_rate_3;
        }
        else if (cadastral_price <= Tax_rules::property_limit_4) {

            rate = Tax_rules::property_rate_4;
        }
        else {

            rate = Tax_rules::property_rate_5;
        }

        return fnl::round_to_rub(tax_base * rate * time_own_coef);
    }
    else {

        return 0;
    }
}

RUB Car::car_tax_value() {

    if (month_owned_year > 0) {

        double time_own_coef;

        if (month_owned_year < 12) {

            time_own_coef = month_owned_year / 12.0;
        }
        else {

            time_own_coef = 1.0;
        }

        RUB rate;

        if (hp <= Tax_rules::car_hp_limit_1) {

            rate = Tax_rules::car_hp_rate_1;
        }

        else if (hp <= Tax_rules::car_hp_limit_2) {

            rate = Tax_rules::car_hp_rate_2;
        }

        else if (hp <= Tax_rules::car_hp_limit_3) {

            rate = Tax_rules::car_hp_rate_3;
        }

        else if (hp <= Tax_rules::car_hp_limit_4) {

            rate = Tax_rules::car_hp_rate_4;
        }

        else {

            rate = Tax_rules::car_hp_rate_5;
        }

        return fnl::round_to_rub(hp * rate * time_own_coef);
        }
    else {

        return 0
    }
}

void Car::update_car_ownership() {

    if (is_car == true) {
        ++month_owned_year;
    }
}

void Flat::update_flat_ownership() {
    
    if (is_flat == true) {
        ++month_owned_year;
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
    kirill.bank.balance = fnl::rub_to_kop(300'000);

    kirill.work.is_working = true;
    kirill.work.salary = fnl::rub_to_kop(100'000);
    kirill.work.bonus = fnl::rub_to_kop(10'000);

    kirill.expenses.food = fnl::rub_to_kop(25'000);
    kirill.expenses.clothing = fnl::rub_to_kop(5'000);
    kirill.medicine.medicine = fnl::rub_to_kop(2'000);
    kirill.expenses.education = fnl::rub_to_kop(0);
    kirill.expenses.internet = fnl::rub_to_kop(700);
    kirill.expenses.mobile_communication = fnl::rub_to_kop(600);
    kirill.expenses.entertainment = fnl::rub_to_kop(5'000);

    kirill.expenses.electricity = fnl::rub_to_kop(1'500);
    kirill.expenses.hot_water = fnl::rub_to_kop(1'000);
    kirill.expenses.cold_water = fnl::rub_to_kop(500);
    kirill.expenses.another_utilities = fnl::rub_to_kop(1'000);

    kirill.expenses.public_transport = fnl::rub_to_kop(2'000);

    kirill.expenses.rent = fnl::rub_to_kop(20'000);
}

void bob_initialization() { // пишем начальные значеия в рублях

    bob.name = "bob";
    bob.bank.balance = fnl::rub_to_kop(250'000);

    bob.work.is_working = true;
    bob.work.salary = fnl::rub_to_kop(90'000);
    bob.work.bonus = fnl::rub_to_kop(9'000);

    bob.expenses.food = fnl::rub_to_kop(20'000);
    bob.expenses.clothing = fnl::rub_to_kop(4'000);
    bob.medicine.medicine = fnl::rub_to_kop(1'500);
    bob.expenses.education = fnl::rub_to_kop(0);
    bob.expenses.internet = fnl::rub_to_kop(600);
    bob.expenses.mobile_communication = fnl::rub_to_kop(500);
    bob.expenses.entertainment = fnl::rub_to_kop(4'000);

    bob.expenses.electricity = fnl::rub_to_kop(1'200);
    bob.expenses.hot_water = fnl::rub_to_kop(800);
    bob.expenses.cold_water = fnl::rub_to_kop(400);
    bob.expenses.another_utilities = fnl::rub_to_kop(800);

    bob.expenses.public_transport = fnl::rub_to_kop(1'500);
    bob.expenses.rent = fnl::rub_to_kop(18'000);
}

void kirill_live_one_month() {

    income_month_value(kirill);
    income_year_value(kirill, simulation_month)

    ndfl_tax_value(kirill, simulation_month);

}

void bob_live_one_month() {

    income_month_value(bob);
}

void simulation() {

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
