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

    double to_rubles(RUB amount) {
        return amount / double(kop_per_rub);
    }

    RUB round_to_rub(double value) { // используется в налогах
    return std::round(value / 100.0) * kop_per_rub;
    }

    RUB math_round(double value) { // используется +- везде
        return std::round(value);
    }

    RUB bank_round(double value) { // используется в банковских операциях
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

    void index_price(RUB& price, double rate) {

        price = math_round(price * (1.0 + rate));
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

class Bank;
struct Tax;
struct Loan;

struct Work {

    bool is_working = false;

    RUB salary = 0;
    RUB bonus = 0;

    double salary_indexation = 0.1;

    RUB bonus_value();

    RUB income_value();

    void receive_salary(Bank& bank, Tax& tax, int month);
};

class Bank {

private:

    RUB balance = 0;

public:

    RUB reserve = 0;
    RUB deposit = 0;
    RUB savings_account = 0;

    RUB bills = 0;
    RUB taxes = 0;
    RUB medical = 0;
    RUB insurance = 0;

    int deposit_months = 0;
    double deposit_rate = 0.0;

    RUB available_money() const;

    void savings_interest(double annual_rate);

    void save_salary(RUB salary);

    void open_deposit(RUB amount, double annual_rate);

    void update_deposit();

    void close_deposit();

    RUB take_money(RUB amount);

    RUB overdue_amount() const;

    RUB get_balance() const;

    void pay_bill(RUB amount);

    void pay_old_debts(Tax& tax, int month);

    bool purchase_attempt(Loan& loan, RUB price, double share, double annual_rate, int term);

    void add_money(RUB amount);

    bool can_pay(RUB price) const;

    bool payment_attempt(RUB price);

    bool mandatory_payment_attempt(RUB price);
};

struct Bank_rates {

    static constexpr double deposit_rate = 0.1175;
    static constexpr double credit_rate = 0.20;
    static constexpr double mortgage_rate = 0.14;
    static constexpr double savings_account_rate = 0.065;
};

struct Loan {

    bool is_active = false;

    RUB initial_debt = 0;
    RUB debt = 0;
    RUB payment = 0;
    RUB interest_paid = 0;
    RUB total_paid = 0;

    RUB principal_due = 0;
    RUB interest_due = 0;
    RUB penalty = 0;

    double rate = 0.0;
    double monthly_rate = 0.0;

    int initial_months = 0;
    int months = 0;

    int missed_payments = 0;

    bool initialization(RUB amount, double annual_rate, int term);

    bool monthly_payment(Bank& bank);

    RUB overdue_amount() const;

    RUB calculate_payment() const;

    RUB calculate_interest() const;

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
    RUB deduction_tax_flat = 0;

    RUB refund = 0;

    RUB calculated_ndfl_year(RUB taxable_income) const;

    RUB ndfl_tax_value();

    RUB deduction_tax_value(RUB interest_paid);

    void receive_refund(Bank& bank, int month);

    void income_month_value(RUB amount);

    void income_year_value(int month);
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

    static constexpr RUB deduction_social_limit = fnl::rub_to_kop(150'000);
    static constexpr RUB deduction_flat_limit = fnl::rub_to_kop(2'000'000);
    static constexpr RUB deduction_mortgage_limit = fnl::rub_to_kop(3'000'000);
};

struct Person;

struct Inflation {

    double meat_inflation = 0.0800;
    double fruits_inflation = 0.0950;
    double vegetables_inflation = 0.1000;
    double groats_inflation = 0.0750;
    double drink_inflation = 0.0775;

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

    void limit_inflation(double& rate) const;

    void inflation_update(int level);

    void index_person(Person& person) const;
};

struct Medicine {

    bool is_healthy = true;
    bool food_bought = false;

    int health = 75;

    RUB medical_tests_cost = 0;
    RUB medical_procedures_cost = 0;
    RUB medicine_cost = 0;

    void update_health(bool stress);

    double seasonal_risk(int month) const;
};

struct Car {

    int insurance_months = 0;

    bool is_car = false;
    bool is_car_insured = false;

    int hp = 0;
    int month_owned_year = 0;

    RUB car_price = 0;

    RUB desired_car_price = 0;
    int desired_hp = 0;

    double car_share = 1.0;
    int credit_term = 60;

    void buy_car(Bank& bank, Credit& credit);

    void update_car_ownership(Tax& tax, int month);

    RUB car_tax_value();

};

struct Flat {

    bool is_flat = false;

    RUB price_flat = 0;
    RUB cadastral_price = 0;

    int area = 0;
    int month_owned_year = 0;

    RUB desired_flat_price = 0;
    int desired_area = 0;

    double flat_share = 1.0;
    int mortgage_term = 120;

    void buy_flat(Bank& bank, Mortgage& mortgage, Tax& tax);

    void update_flat_ownership(Tax& tax, int month);

    RUB property_tax_value();
};

struct Pet {

    std::string name;

    int lifetime_years = 0;
    int age_months = 0;

    RUB monthly_cost = 0;

    bool is_alive() const;

    void monthly_payment(Bank& bank);
};

struct Expenses {

    int months_to_courses = 0;

    RUB meat = 0;
    RUB fruits = 0;
    RUB vegetables = 0;
    RUB groats = 0;
    RUB drink = 0;

    RUB clothing = 0;
    RUB education = 0;

    RUB internet = 0;
    RUB mobile_communication = 0;

    RUB entertainment = 0;
    RUB hockey = 0;
    RUB football = 0;

    RUB electricity = 0;
    RUB hot_water = 0;
    RUB cold_water = 0;
    RUB heater = 0;
    RUB another_utilities = 0;

    RUB public_transport = 0;
    RUB taxi = 0;

    RUB gasoline_price = 0;
    RUB car_insurance_price = 0;
    RUB car_year_maintenance_price = 0;
    RUB car_tires_change_price = 0;

    RUB rent = 0;

    void food_expense(Person& person, int month);

    void utilities_expense(Person& person, int month);

    void entertainment_expense(Person& person, int month);

    void clothing_expense(Person& person);

    void education_expense(Person& person);

    void medicine_expenses(Person& person, int month);

    void insurance_expense(Person& person);

    void maintenance_expense(Person& person, int month);

    void car_expenses(Person& person, int month);

    void flat_expenses(Person& person, int month);

    void monthly_expenses(Person& person, int month);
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
    Pet pet;

    RUB annual_deposit = 0;

    int bad_months = 0;

    RUB overdue_amount() const;
};

struct Print {

    static std::string yes_no(bool value);

    static double net_capital(const Person& person);

    static void print_person(const Person& person);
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

void Inflation::limit_inflation(double& rate) const {

    if (rate > 0.15) {

        rate = 0.15;
    }
    else if (rate < 0.01) {

        rate = 0.01;
    }
}

void Inflation::inflation_update(int level) {

    double tension = (level - 55) / 500.0;

    meat_inflation += tension * 0.07;
    limit_inflation(meat_inflation);

    fruits_inflation += tension * 0.09;
    limit_inflation(fruits_inflation);

    vegetables_inflation += tension * 0.10;
    limit_inflation(vegetables_inflation);

    groats_inflation += tension * 0.05;
    limit_inflation(groats_inflation);

    drink_inflation += tension * 0.04;
    limit_inflation(drink_inflation);

    clothing_inflation += tension * 0.04;
    limit_inflation(clothing_inflation);

    medicine_inflation += tension * 0.07;
    limit_inflation(medicine_inflation);

    education_inflation += tension * 0.05;
    limit_inflation(education_inflation);

    internet_inflation += tension * 0.03;
    limit_inflation(internet_inflation);

    mobile_communication_inflation += tension * 0.04;
    limit_inflation(mobile_communication_inflation);

    entertainment_inflation += tension * 0.06;
    limit_inflation(entertainment_inflation);

    electricity_inflation += tension * 0.04;
    limit_inflation(electricity_inflation);

    hot_water_inflation += tension * 0.04;
    limit_inflation(hot_water_inflation);

    cold_water_inflation += tension * 0.04;
    limit_inflation(cold_water_inflation);

    another_utilities_inflation += tension * 0.05;
    limit_inflation(another_utilities_inflation);

    car_inflation += tension * 0.12;
    limit_inflation(car_inflation);

    gasoline_inflation += tension * 0.06;
    limit_inflation(gasoline_inflation);

    public_transport_inflation += tension * 0.05;
    limit_inflation(public_transport_inflation);

    rent_inflation += tension * 0.08;
    limit_inflation(rent_inflation);

    apartment_inflation += tension * 0.13;
    limit_inflation(apartment_inflation);

    veterinary_inflation += tension * 0.07;
    limit_inflation(veterinary_inflation);
}

RUB Work::bonus_value() {

    int result = events.multiple({
        1, // нет премии
        2, // половина премии
        7  // полная премия
    });

    double factor = result / 2.0;
    return fnl::math_round(bonus * factor);
}

RUB Work::income_value() {
    
    if (is_working == true) {
        return salary + bonus_value();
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

RUB Bank::available_money() const {

    return balance + savings_account;
}

bool Bank::can_pay(RUB price) const {

    if (available_money() < reserve) {

        return false;
    }

    return available_money() - reserve >= price;
}

void Bank::savings_interest(double annual_rate) {

    RUB interest = fnl::bank_round(savings_account * annual_rate / 12.0);

    savings_account += interest;
}

void Bank::save_salary(RUB salary) {

    RUB amount = fnl::math_round(salary * 0.10);

    if (amount <= balance) {

        balance -= amount;
        savings_account += amount;
    }
}

void Bank::open_deposit(RUB amount, double annual_rate) {

    if (deposit_months > 0 or amount == 0 or annual_rate < 0.0) {

        return;
    }

    if (balance >= amount and balance - amount >= reserve) {

        balance -= amount;
        deposit = amount;
        deposit_rate = annual_rate;
        deposit_months = 12;
    }
}

void Bank::close_deposit() {

    balance += deposit;
    deposit = 0;
    deposit_months = 0;
    deposit_rate = 0.0;
}

void Bank::update_deposit() {

    if (deposit_months == 0) {

        return;
    }

    --deposit_months;

    if (deposit_months == 0) {

        RUB interest = fnl::bank_round(deposit * deposit_rate);

        balance += deposit + interest;
        deposit = 0;
        deposit_rate = 0.0;
    }
}

RUB Bank::take_money(RUB amount) {

    RUB paid_balance = std::min(amount, balance);
    balance -= paid_balance;

    RUB remaining = amount - paid_balance;
    RUB paid_savings = std::min(remaining, savings_account);
    savings_account -= paid_savings;

    RUB paid = paid_balance + paid_savings;

    if (paid < amount and deposit > 0) {

        close_deposit();

        RUB paid_deposit = std::min(amount - paid, balance);

        balance -= paid_deposit;
        paid += paid_deposit;
    }

    return paid;
}

bool Bank::payment_attempt(RUB price) {

    if (can_pay(price) == false) {

        return false;
    }

    take_money(price);

    return true;
}

bool Bank::mandatory_payment_attempt(RUB price) {

    if (available_money() + deposit < price) {

        return false;
    }

    take_money(price);

    return true;
}

void Bank::pay_bill(RUB amount) {

    RUB paid = take_money(amount);
    bills += amount - paid;
}

RUB Bank::overdue_amount() const {

    return bills
         + taxes
         + medical
         + insurance;
}

bool Loan::initialization(RUB amount, double annual_rate, int term) {

    if (is_active == true or amount == 0 or annual_rate < 0.0 or term <= 0) {

        return false;
    }

    initial_debt = amount;
    debt = amount;

    rate = annual_rate;
    monthly_rate = rate / 12.0;

    initial_months = term;
    months = term;

    interest_paid = 0;
    total_paid = 0;

    missed_payments = 0;
    principal_due = 0;
    interest_due = 0;
    penalty = 0;

    payment = calculate_payment();

    is_active = true;

    return true;
}

RUB Loan::overdue_amount() const {

    return principal_due
         + interest_due
         + penalty;
}

RUB Loan::calculate_payment() const {

    if (debt == 0) {

        return 0;
    }
    if (monthly_rate == 0.0) {

        return fnl::math_round(double(debt) / months);
    }

    double factor = std::pow(1.0 + monthly_rate, months);
    double payment_amount = debt * monthly_rate * factor / (factor - 1.0);

    return fnl::math_round(payment_amount);
}

RUB Loan::calculate_interest() const {

    RUB current_debt = debt - principal_due;

    return fnl::bank_round(current_debt * monthly_rate);
}

bool Loan::monthly_payment(Bank& bank) {

    if (is_active == false) {

        return false;
    }

    penalty += fnl::math_round((principal_due + interest_due) * 0.005);

    if (months > 0) {

        RUB interest = calculate_interest();
        RUB part = 0;

        if (payment > interest) {

            part = payment - interest;
        }
        if (months == 1) {

            part = debt - principal_due;
        }

        principal_due += std::min(part, debt - principal_due);
        interest_due += interest;
        --months;
    }

    RUB paid = bank.take_money(interest_due);

    interest_paid += paid;
    interest_due -= paid;

    RUB principal = bank.take_money(principal_due);

    principal_due -= principal;
    debt -= principal;

    RUB fine = bank.take_money(penalty);

    penalty -= fine;
    total_paid += paid + principal + fine;

    if (overdue_amount() > 0) {

        ++missed_payments;
        return false;
    }

    if (debt == 0) {

        is_active = false;
        months = 0;
    }
    return true;
}

void Tax::receive_refund(Bank& bank, int month) {

    if (month == 4) {

        bank.add_money(refund);

        refund = 0;
    }
}

void Tax::income_month_value(RUB amount) {

    income_month = amount;
}

void Tax::income_year_value(int month) {

    if (month == 1) {

        income_year = 0;
        paid_tax_year = 0;
    }
    income_year += income_month;

    if (month == 12) {

        income_last_year = income_year;
    }
}

RUB Tax::calculated_ndfl_year(RUB taxable_income) const {

    if (taxable_income < Tax_rules::ndfl_limit_1) {
        return fnl::round_to_rub(taxable_income * Tax_rules::ndfl_rate_1);
    }
    else if (taxable_income < Tax_rules::ndfl_limit_2) {
        return fnl::round_to_rub(Tax_rules::ndfl_limit_1 * Tax_rules::ndfl_rate_1
        + (taxable_income - Tax_rules::ndfl_limit_1) * Tax_rules::ndfl_rate_2);
    }
    else if (taxable_income < Tax_rules::ndfl_limit_3) {
        return fnl::round_to_rub(Tax_rules::ndfl_limit_1 * Tax_rules::ndfl_rate_1
        + (Tax_rules::ndfl_limit_2 - Tax_rules::ndfl_limit_1) * Tax_rules::ndfl_rate_2
        + (taxable_income - Tax_rules::ndfl_limit_2) * Tax_rules::ndfl_rate_3);
    }
    else if (taxable_income < Tax_rules::ndfl_limit_4) {
        return fnl::round_to_rub(Tax_rules::ndfl_limit_1 * Tax_rules::ndfl_rate_1
        + (Tax_rules::ndfl_limit_2 - Tax_rules::ndfl_limit_1) * Tax_rules::ndfl_rate_2
        + (Tax_rules::ndfl_limit_3 - Tax_rules::ndfl_limit_2) * Tax_rules::ndfl_rate_3
        + (taxable_income - Tax_rules::ndfl_limit_3) * Tax_rules::ndfl_rate_4);
    }
    else {
        return fnl::round_to_rub(Tax_rules::ndfl_limit_1 * Tax_rules::ndfl_rate_1
        + (Tax_rules::ndfl_limit_2 - Tax_rules::ndfl_limit_1) * Tax_rules::ndfl_rate_2
        + (Tax_rules::ndfl_limit_3 - Tax_rules::ndfl_limit_2) * Tax_rules::ndfl_rate_3
        + (Tax_rules::ndfl_limit_4 - Tax_rules::ndfl_limit_3) * Tax_rules::ndfl_rate_4
        + (taxable_income - Tax_rules::ndfl_limit_4) * Tax_rules::ndfl_rate_5);
    }
}

RUB Tax::ndfl_tax_value() {

    RUB total_tax = calculated_ndfl_year(income_year);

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

RUB Tax::deduction_tax_value(RUB interest_paid) {

    RUB taxable_income = income_year;
    RUB social = deduction_tax_medicine + deduction_tax_education;

    if (social > Tax_rules::deduction_social_limit) {

        social = Tax_rules::deduction_social_limit;
    }
    if (social > taxable_income) {

        social = taxable_income;
    }

    taxable_income -= social;

    RUB flat = deduction_tax_flat;

    if (flat > taxable_income) {

        flat = taxable_income;
    }

    taxable_income -= flat;
    deduction_tax_flat -= flat;

    if (interest_paid > Tax_rules::deduction_mortgage_limit) {

        interest_paid = Tax_rules::deduction_mortgage_limit;
    }
    if (interest_paid > deduction_tax_mortgage) {

        RUB interest = interest_paid - deduction_tax_mortgage;

        if (interest > taxable_income) {

            interest = taxable_income;
        }
        taxable_income -= interest;
        deduction_tax_mortgage += interest;
    }

    deduction_tax_medicine = 0;
    deduction_tax_education = 0;

    RUB new_tax = calculated_ndfl_year(taxable_income);

    if (paid_tax_year > new_tax) {

        return paid_tax_year - new_tax;
    }
    else {
        return 0;
    }
}

void Medicine::update_health(bool stress) {

    int delta = 0;

    if (food_bought == true) {

        delta += 1;
    }
    else {

        delta -= 6;
    }
    if (stress == true) {

        delta -= 4;
    }
    if (is_healthy == false) {

        delta -= 5;
    }
    if (health >= 85) {

        delta -= 2;
    }

    int new_health = health + delta;

    if (new_health > 100) {

        health = 100;
    }
    else if (new_health < 0) {

        health = 0;
    }
    else {

        health = new_health;
    }
}

double Medicine::seasonal_risk(int month) const {

    double base_probability;

    if (month >= 10 or month <= 3) {

        base_probability = 0.18;
    }
    else {

        base_probability = 0.06;
    }

    double health_factor = 1.75 - health / 100.0;
    double probability = base_probability * health_factor;

    if (probability < 0.02) {

        return 0.02;
    }
    else if (probability > 0.45) {

        return 0.45;
    }

    return probability;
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

        return 0;
    }
}

void Car::update_car_ownership(Tax& tax, int month) {

    if (is_car == true) {

        ++month_owned_year;
    }

    if (month == 12) {

        tax.car_tax = car_tax_value();
        month_owned_year = 0;
    }
}

void Flat::update_flat_ownership(Tax& tax, int month) {
    
    if (is_flat == true) {

        ++month_owned_year;
    }

    if (month == 12) {

        tax.property_tax = property_tax_value();
        month_owned_year = 0;
    }
}

bool Pet::is_alive() const {

    int lifetime_months = lifetime_years * 12;

    return age_months < lifetime_months;
}

void Pet::monthly_payment(Bank& bank) {

    if (is_alive() == true) {

        bank.pay_bill(monthly_cost);

        ++age_months;
    }
}

void Expenses::food_expense(Person& person, int month) {

    RUB total_food;

    int summer_coef = 1;
    int winter_coef = 1;

    if (month > 5 and month < 10) {

        summer_coef = 2;
    }
    else if (month > 11 or month < 4) {

        winter_coef = 2;
    }

    total_food = meat * winter_coef
                + fruits * summer_coef
                + vegetables * summer_coef
                + groats * summer_coef
                + drink;

    RUB old_bills = person.bank.bills;

    person.bank.pay_bill(total_food);

    if (person.bank.bills == old_bills) {

        person.medicine.food_bought = true;
    }
    else {

        person.medicine.food_bought = false;
    }
}

void Expenses::utilities_expense(Person& person, int month) {

    RUB season_heater;
    RUB total_utilities;

    if (month > 4 and month < 11) {

        season_heater = 0;
    }
    else {

        season_heater = heater;
    }
    total_utilities = electricity
                    + hot_water
                    + cold_water
                    + season_heater
                    + another_utilities;

    person.bank.pay_bill(total_utilities);
}

void Expenses::medicine_expenses(Person& person, int month) {

    double probability = person.medicine.seasonal_risk(month);

    person.medicine.is_healthy = !events.chance(probability);

    if (person.medicine.is_healthy == false) {

        RUB price = person.medicine.medicine_cost;

        if (events.chance(0.40) == true) {

            price += person.medicine.medical_tests_cost;
        }
        if (events.chance(0.20) == true) {

            price += person.medicine.medical_procedures_cost;
        }

        person.bank.medical += price;

        RUB paid = person.bank.take_money(person.bank.medical);

        person.bank.medical -= paid;
        person.tax.deduction_tax_medicine += paid;
    }
}

void Expenses::entertainment_expense(Person& person, int month) {

    RUB total_entertainment = entertainment;

    if (month > 8 or month < 5) {

        total_entertainment += hockey;
    }

    if (month > 6 or month < 6) {

        total_entertainment += football;
    }

    if (total_entertainment > 0) {

        person.bank.payment_attempt(total_entertainment);
    }
}

void Expenses::clothing_expense(Person& person) {

    if (events.chance(0.25) == true) {

        double factor = events.real_number(0.5, 1.5);
        RUB price = fnl::math_round(clothing * factor);

        person.bank.payment_attempt(price);
    }
}

void Expenses::education_expense(Person& person) {

    if (months_to_courses == 0) {

        months_to_courses = 36;

        if (events.chance(0.60) == true) {

            if (person.bank.payment_attempt(education)) {

                person.tax.deduction_tax_education += education;
            }
        }
    }
    --months_to_courses;
}

void Expenses::insurance_expense(Person& person) {

    if (person.car.insurance_months == 0) {

        person.bank.insurance += car_insurance_price;
        person.car.insurance_months = 12;
    }

    --person.car.insurance_months;

    RUB paid = person.bank.take_money(person.bank.insurance);

    person.bank.insurance -= paid;

    if (person.bank.insurance == 0) {

        person.car.is_car_insured = true;
    }
    else {

        person.car.is_car_insured = false;
    }
}

void Expenses::maintenance_expense(Person& person, int month) {

    if (month == 4 or month == 11) {

        person.bank.pay_bill(car_tires_change_price);
    }
    if (month == 7) {

        person.bank.pay_bill(car_year_maintenance_price);
    }
}

void Expenses::car_expenses(Person& person, int month) {

    if (person.car.is_car == true) {

        insurance_expense(person);

        maintenance_expense(person, month);

        if (person.car.is_car_insured == true) {

            person.bank.pay_bill(gasoline_price);
            return;
        }
    }
    person.bank.pay_bill(public_transport);
}

void Expenses::flat_expenses(Person& person, int month) {

    if (person.flat.is_flat == false) {

        person.bank.pay_bill(rent);
    }

    utilities_expense(person, month);
}

void Expenses::monthly_expenses(Person& person, int month) {

    person.mortgage.monthly_payment(person.bank);

    person.credit.monthly_payment(person.bank);

    food_expense(person, month);

    flat_expenses(person, month);

    medicine_expenses(person, month);

    car_expenses(person, month);

    person.pet.monthly_payment(person.bank);

    person.bank.pay_bill(internet);

    person.bank.pay_bill(mobile_communication);

    if (person.overdue_amount() > 0) {

        return;
    }

    education_expense(person);

    clothing_expense(person);

    if (events.chance(0.05) == true) {

        person.bank.payment_attempt(taxi);
    }

    entertainment_expense(person, month);
}

RUB Person::overdue_amount() const {

    return bank.overdue_amount()
         + mortgage.overdue_amount()
         + credit.overdue_amount();
}

void kirill_initialization() {

    kirill.name = "Kirill";

    kirill.bank.add_money(fnl::rub_to_kop(400'000));
    kirill.bank.reserve = fnl::rub_to_kop(250'000);

    kirill.work.is_working = true;
    kirill.work.salary = fnl::rub_to_kop(180'000);
    kirill.work.bonus = fnl::rub_to_kop(20'000);
    kirill.work.salary_indexation = 0.075;

    kirill.expenses.meat = fnl::rub_to_kop(6'500);
    kirill.expenses.fruits = fnl::rub_to_kop(2'800);
    kirill.expenses.vegetables = fnl::rub_to_kop(2'500);
    kirill.expenses.groats = fnl::rub_to_kop(1'600);
    kirill.expenses.drink = fnl::rub_to_kop(1'800);

    kirill.expenses.clothing = fnl::rub_to_kop(7'500);
    kirill.expenses.education = fnl::rub_to_kop(45'000);

    kirill.expenses.internet = fnl::rub_to_kop(800);
    kirill.expenses.mobile_communication = fnl::rub_to_kop(750);

    kirill.expenses.entertainment = fnl::rub_to_kop(4'500);
    kirill.expenses.hockey = fnl::rub_to_kop(2'200);
    kirill.expenses.football = fnl::rub_to_kop(0);

    kirill.expenses.electricity = fnl::rub_to_kop(1'400);
    kirill.expenses.hot_water = fnl::rub_to_kop(900);
    kirill.expenses.cold_water = fnl::rub_to_kop(500);
    kirill.expenses.heater = fnl::rub_to_kop(2'800);
    kirill.expenses.another_utilities = fnl::rub_to_kop(1'800);

    kirill.expenses.public_transport = fnl::rub_to_kop(3'500);
    kirill.expenses.taxi = fnl::rub_to_kop(1'100);

    kirill.expenses.gasoline_price = fnl::rub_to_kop(7'500);
    kirill.expenses.car_insurance_price = fnl::rub_to_kop(16'000);
    kirill.expenses.car_year_maintenance_price = fnl::rub_to_kop(25'000);
    kirill.expenses.car_tires_change_price = fnl::rub_to_kop(3'600);

    kirill.expenses.rent = fnl::rub_to_kop(40'000);

    kirill.medicine.health = 75;
    kirill.medicine.medicine_cost = fnl::rub_to_kop(2'300);
    kirill.medicine.medical_tests_cost = fnl::rub_to_kop(2'600);
    kirill.medicine.medical_procedures_cost = fnl::rub_to_kop(4'500);

    kirill.flat.desired_flat_price = fnl::rub_to_kop(6'500'000);
    kirill.flat.desired_area = 40;

    kirill.car.desired_car_price = fnl::rub_to_kop(1'200'000);
    kirill.car.desired_hp = 130;

    // Доля цены, которую покупатель оплачивает из своих денег.
    kirill.flat.flat_share = 0.30;
    kirill.car.car_share = 0.25;

    kirill.annual_deposit = fnl::rub_to_kop(100'000);

    kirill.pet.name = "Барсик"; // кот
    kirill.pet.lifetime_years = 8;
    kirill.pet.monthly_cost = fnl::rub_to_kop(3'500);
}

void bob_initialization() {

    bob.name = "Bob";

    bob.bank.add_money(fnl::rub_to_kop(400'000));
    bob.bank.reserve = fnl::rub_to_kop(250'000);

    bob.work.is_working = true;
    bob.work.salary = fnl::rub_to_kop(180'000);
    bob.work.bonus = fnl::rub_to_kop(20'000);
    bob.work.salary_indexation = 0.075;

    bob.expenses.meat = fnl::rub_to_kop(5'200);
    bob.expenses.fruits = fnl::rub_to_kop(2'300);
    bob.expenses.vegetables = fnl::rub_to_kop(2'100);
    bob.expenses.groats = fnl::rub_to_kop(1'400);
    bob.expenses.drink = fnl::rub_to_kop(1'300);

    bob.expenses.clothing = fnl::rub_to_kop(5'000);
    bob.expenses.education = fnl::rub_to_kop(35'000);

    bob.expenses.internet = fnl::rub_to_kop(650);
    bob.expenses.mobile_communication = fnl::rub_to_kop(550);

    bob.expenses.entertainment = fnl::rub_to_kop(3'500);
    bob.expenses.hockey = fnl::rub_to_kop(0);
    bob.expenses.football = fnl::rub_to_kop(1'800);

    bob.expenses.electricity = fnl::rub_to_kop(1'200);
    bob.expenses.hot_water = fnl::rub_to_kop(750);
    bob.expenses.cold_water = fnl::rub_to_kop(450);
    bob.expenses.heater = fnl::rub_to_kop(2'400);
    bob.expenses.another_utilities = fnl::rub_to_kop(1'400);

    bob.expenses.public_transport = fnl::rub_to_kop(3'300);
    bob.expenses.taxi = fnl::rub_to_kop(900);

    bob.expenses.gasoline_price = fnl::rub_to_kop(5'700);
    bob.expenses.car_insurance_price = fnl::rub_to_kop(13'500);
    bob.expenses.car_year_maintenance_price = fnl::rub_to_kop(20'000);
    bob.expenses.car_tires_change_price = fnl::rub_to_kop(3'200);

    bob.expenses.rent = fnl::rub_to_kop(37'000);

    bob.medicine.health = 75;
    bob.medicine.medicine_cost = fnl::rub_to_kop(1'800);
    bob.medicine.medical_tests_cost = fnl::rub_to_kop(2'200);
    bob.medicine.medical_procedures_cost = fnl::rub_to_kop(4'000);

    bob.flat.desired_flat_price = fnl::rub_to_kop(6'500'000);
    bob.flat.desired_area = 42;

    bob.car.desired_car_price = fnl::rub_to_kop(1'200'000);
    bob.car.desired_hp = 110;

    // Доля цены, которую покупатель оплачивает из своих денег.
    bob.flat.flat_share = 1.0;
    bob.car.car_share = 1.0;

    bob.annual_deposit = fnl::rub_to_kop(120'000);

    bob.pet.name = "Рекс"; // собака
    bob.pet.lifetime_years = 11;
    bob.pet.monthly_cost = fnl::rub_to_kop(6'000);
}

void Inflation::index_person(Person& person) const {

    fnl::index_price(person.expenses.meat, meat_inflation);
    fnl::index_price(person.expenses.fruits, fruits_inflation);
    fnl::index_price(person.expenses.vegetables, vegetables_inflation);
    fnl::index_price(person.expenses.groats, groats_inflation);
    fnl::index_price(person.expenses.drink, drink_inflation);

    fnl::index_price(person.expenses.clothing, clothing_inflation);
    fnl::index_price(person.expenses.education, education_inflation);
    fnl::index_price(person.expenses.internet, internet_inflation);
    fnl::index_price(person.expenses.mobile_communication, mobile_communication_inflation);
    fnl::index_price(person.expenses.entertainment, entertainment_inflation);
    fnl::index_price(person.expenses.hockey, entertainment_inflation);
    fnl::index_price(person.expenses.football, entertainment_inflation);

    fnl::index_price(person.expenses.electricity, electricity_inflation);
    fnl::index_price(person.expenses.hot_water, hot_water_inflation);
    fnl::index_price(person.expenses.cold_water, cold_water_inflation);
    fnl::index_price(person.expenses.heater, another_utilities_inflation);
    fnl::index_price(person.expenses.another_utilities, another_utilities_inflation);

    fnl::index_price(person.expenses.taxi, public_transport_inflation);
    fnl::index_price(person.expenses.public_transport, public_transport_inflation);

    fnl::index_price(person.expenses.gasoline_price, gasoline_inflation);
    fnl::index_price(person.expenses.car_insurance_price, car_inflation);
    fnl::index_price(person.expenses.car_year_maintenance_price, car_inflation);
    fnl::index_price(person.expenses.car_tires_change_price, car_inflation);

    fnl::index_price(person.expenses.rent, rent_inflation);
    fnl::index_price(person.pet.monthly_cost, veterinary_inflation);

    fnl::index_price(person.medicine.medicine_cost, medicine_inflation);
    fnl::index_price(person.medicine.medical_tests_cost, medicine_inflation);
    fnl::index_price(person.medicine.medical_procedures_cost, medicine_inflation);

    fnl::index_price(person.car.desired_car_price, car_inflation);
    fnl::index_price(person.flat.desired_flat_price, apartment_inflation);
    fnl::index_price(person.flat.price_flat, apartment_inflation);
    fnl::index_price(person.car.car_price, -0.08);

    fnl::index_price(person.work.salary, person.work.salary_indexation);
    fnl::index_price(person.work.bonus, person.work.salary_indexation);
}

void annual_update() {

    global_tension_update(simulation_month);
    world_inflation.inflation_update(global_tension);
    world_inflation.index_person(kirill);
    world_inflation.index_person(bob);
}

void Bank::pay_old_debts(Tax& tax, int month) {

    // Условная пеня за месяц только на старую задолженность по налогам.
    taxes += fnl::math_round(taxes * 0.003);

    if (month == 11) {

        taxes += tax.car_tax + tax.property_tax;

        tax.car_tax = 0;
        tax.property_tax = 0;
    }

    RUB paid_taxes = take_money(taxes);
    taxes -= paid_taxes;

    RUB paid_bills = take_money(bills);
    bills -= paid_bills;

    RUB paid_medical = take_money(medical);
    medical -= paid_medical;
    tax.deduction_tax_medicine += paid_medical;
}

bool Bank::purchase_attempt(Loan& loan, RUB price,
                            double share, double annual_rate, int term) {

    if (price == 0 or share <= 0.0 or share > 1.0) {

        return false;
    }

    RUB down_payment = fnl::math_round(price * share);

    if (can_pay(down_payment) == false) {

        return false;
    }

    if (price > down_payment) {

        RUB loan_amount = price - down_payment;

        if (loan.initialization(loan_amount, annual_rate, term) == false) {

            return false;
        }
    }

    return payment_attempt(down_payment);
}

void Car::buy_car(Bank& bank, Credit& credit) {

    if (is_car == true) {

        return;
    }

    if (bank.purchase_attempt(credit, desired_car_price,
                              car_share, Bank_rates::credit_rate, credit_term) == true) {

        is_car = true;
        car_price = desired_car_price;
        hp = desired_hp;
    }
}

void Flat::buy_flat(Bank& bank, Mortgage& mortgage, Tax& tax) {

    if (is_flat == true) {

        return;
    }

    if (bank.purchase_attempt(mortgage, desired_flat_price,
                              flat_share, Bank_rates::mortgage_rate, mortgage_term) == true) {

        is_flat = true;
        price_flat = desired_flat_price;
        area = desired_area;
        cadastral_price = fnl::rub_to_kop(5'000'000);

        if (price_flat > Tax_rules::deduction_flat_limit) {

            tax.deduction_tax_flat = Tax_rules::deduction_flat_limit;
        }
        else {

            tax.deduction_tax_flat = price_flat;
        }
    }
}

void Work::receive_salary(Bank& bank, Tax& tax, int month) {

    RUB income = income_value();

    tax.income_month_value(income);
    tax.income_year_value(month);

    RUB income_tax = tax.ndfl_tax_value();
    RUB net_salary = income - income_tax;

    bank.add_money(net_salary);
    bank.save_salary(net_salary);
}

void live_one_month(Person& person, int month) {

    person.bank.update_deposit();

    person.bank.savings_interest(Bank_rates::savings_account_rate);

    person.work.receive_salary(person.bank, person.tax, month);

    person.tax.receive_refund(person.bank, month);

    person.bank.pay_old_debts(person.tax, month);

    person.car.update_car_ownership(person.tax, month);

    person.flat.update_flat_ownership(person.tax, month);

    person.expenses.monthly_expenses(person, month);

    bool stress = person.overdue_amount() > 0;

    person.medicine.update_health(stress);

    if (stress == true) {

        ++person.bad_months;
    }
}

void kirill_live_one_month() {

    live_one_month(kirill, simulation_month);

    if (kirill.overdue_amount() > 0) {

        return;
    }

    if (kirill.flat.is_flat == false) {

        kirill.flat.buy_flat(kirill.bank, kirill.mortgage, kirill.tax);
    }
    else if (kirill.car.is_car == false) {

        kirill.car.buy_car(kirill.bank, kirill.credit);
    }

    if (simulation_month == 1) {

        kirill.bank.open_deposit(kirill.annual_deposit, Bank_rates::deposit_rate);
    }
}

void bob_live_one_month() {

    live_one_month(bob, simulation_month);

    if (bob.overdue_amount() > 0) {

        return;
    }

    if (bob.car.is_car == false) {

        bob.car.buy_car(bob.bank, bob.credit);
    }
    else if (bob.flat.is_flat == false) {

        bob.flat.buy_flat(bob.bank, bob.mortgage, bob.tax);
    }

    if (simulation_month == 1) {

        bob.bank.open_deposit(bob.annual_deposit, Bank_rates::deposit_rate);
    }
}

void simulation() {

    while ( not ( simulation_year == simulation_end_year and simulation_month == simulation_end_month ) )
    {
        if (simulation_month == 1) {

            annual_update();
        }

        kirill_live_one_month();

        bob_live_one_month();

        ++simulation_month;

        if (simulation_month == 13) {

            simulation_month = 1;
            ++simulation_year;
        }
    }
}

double Print::net_capital(const Person& person) {

    double assets = fnl::to_rubles(person.bank.available_money())
                  + fnl::to_rubles(person.bank.deposit)
                  + fnl::to_rubles(person.flat.price_flat)
                  + fnl::to_rubles(person.car.car_price)
                  + fnl::to_rubles(person.tax.refund);

    double debts = fnl::to_rubles(person.overdue_amount())
                 + fnl::to_rubles(person.credit.debt - person.credit.principal_due)
                 + fnl::to_rubles(person.mortgage.debt - person.mortgage.principal_due)
                 + fnl::to_rubles(person.tax.property_tax)
                 + fnl::to_rubles(person.tax.car_tax);

    return assets - debts;
}

std::string Print::yes_no(bool value) {

    if (value == true) {

        return "Да";
    }
    else {

        return "Нет";
    }
}

void Print::print_person(const Person& person) {

    std::cout << std::fixed << std::setprecision(2);

    std::cout << "Имя: " << person.name << '\n';

    std::cout << "\nРАБОТА\n";

    std::cout << "Работает: " << yes_no(person.work.is_working) << '\n';

    std::cout << "Оклад: " << fnl::to_rubles(person.work.salary) << '\n';

    std::cout << "Максимальная премия: " << fnl::to_rubles(person.work.bonus) << '\n';

    std::cout << "Доход за последний месяц: "
              << fnl::to_rubles(person.tax.income_month) << '\n';

    std::cout << "\nБАНКОВСКИЕ СЧЕТА\n";

    std::cout << "Баланс: " << fnl::to_rubles(person.bank.get_balance()) << '\n';

    std::cout << "Вклад: " << fnl::to_rubles(person.bank.deposit) << '\n';

    std::cout << "Накопительный счёт: "
              << fnl::to_rubles(person.bank.savings_account) << '\n';

    std::cout << "\nНЕДВИЖИМОСТЬ\n";

    std::cout << "Наличие квартиры: " << yes_no(person.flat.is_flat) << '\n';

    std::cout << "Стоимость квартиры: "
              << fnl::to_rubles(person.flat.price_flat) << '\n';

    std::cout << "Площадь квартиры: " << person.flat.area << '\n';

    std::cout << "\nАВТОМОБИЛЬ\n";

    std::cout << "Наличие автомобиля: " << yes_no(person.car.is_car) << '\n';

    std::cout << "Стоимость автомобиля: "
              << fnl::to_rubles(person.car.car_price) << '\n';

    std::cout << "Мощность: " << person.car.hp << '\n';

    std::cout << "Страховка: " << yes_no(person.car.is_car_insured) << '\n';

    std::cout << "\nКРЕДИТЫ\n";

    std::cout << "Активная ипотека: "
              << yes_no(person.mortgage.is_active) << '\n';

    std::cout << "Остаток ипотеки: "
              << fnl::to_rubles(person.mortgage.debt) << '\n';

    std::cout << "Проценты по ипотеке: "
              << fnl::to_rubles(person.mortgage.interest_paid) << '\n';

    std::cout << "Потребительский кредит: "
              << yes_no(person.credit.is_active) << '\n';

    std::cout << "Остаток потребительского кредита: "
              << fnl::to_rubles(person.credit.debt) << '\n';

    std::cout << "\nЗАДОЛЖЕННОСТИ\n";

    std::cout << "Неоплаченные расходы: "
              << fnl::to_rubles(person.bank.bills) << '\n';

    std::cout << "Просроченные налоги: "
              << fnl::to_rubles(person.bank.taxes) << '\n';

    std::cout << "Общая просрочка: "
              << fnl::to_rubles(person.overdue_amount()) << '\n';

    std::cout << "Месяцев с просрочками: "
              << person.bad_months << '\n';

    std::cout << "\nЗДОРОВЬЕ\n";

    std::cout << "Состояние здоровья: "
              << person.medicine.health << '\n';

    std::cout << "\nПИТОМЕЦ\n";

    std::cout << "Имя: " << person.pet.name << '\n';

    std::cout << "Жив: " << yes_no(person.pet.is_alive()) << '\n';

    std::cout << "\nИТОГИ\n";

    std::cout << "Чистый капитал: "
              << net_capital(person) << '\n';
}

int main() {

    kirill_initialization();

    bob_initialization();

    simulation();

    Print::print_person(kirill);

    Print::print_person(bob);

    return 0;
}
