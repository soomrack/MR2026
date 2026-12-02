#include <iostream>
#include <iomanip>
#include <cmath>
#include <algorithm>
#include <random>

using RUB = long long;

int year = 2026;
int month = 9;

std::mt19937 rng(42);

int rand_range(int min_value, int max_value)
{
    std::uniform_int_distribution<int> dist(min_value, max_value);
    return dist(rng);
}

bool chance(int percent)
{
    std::uniform_int_distribution<int> dist(1, 100);
    return dist(rng) <= percent;
}

struct Job
{
    RUB salary = 0;
    bool active = false;
};

struct Person
{
    Job job1;
    Job job2;

    RUB cash = 0;
    RUB deposit = 0;
    RUB petexp = 0;
    RUB transport_exp = 0;
    RUB gasoline_exp = 0;
    RUB food_exp = 0;
    RUB utilities_exp = 0;
    RUB owner_exp = 0;
    RUB rent_exp = 0;

    RUB taxes_paid = 0;
    RUB taxes_refund = 0;
    RUB yearly_salary = 0;

    RUB car_loan_balance = 0;
    RUB scheduled_car_loan_payment = 0;
    RUB car_loan_payment = 0;
    int car_loan_months_left = 0;

    RUB mortgage_balance = 0;
    RUB mortgage_payment = 0;
    int mortgage_months_left = 0;

    RUB debt_balance = 0;
    int job2_search_months_left = 0;

    int age = 0;
    int exp_age = 0;

    RUB protein_food_exp = 0;
    RUB grains_food_exp = 0;
    RUB vegetables_food_exp = 0;
    RUB fruits_food_exp = 0;
    RUB dairy_food_exp = 0;
    RUB healthy_fats_exp = 0;
    RUB other_food_exp = 0;

    RUB gym_exp = 0;
    RUB gym_pass_cost = 18'000;

    bool saving_mode = false;

    RUB total_salary() const
    {
        RUB result = 0;
        if (job1.active) result += job1.salary;
        if (job2.active) result += job2.salary;
        return result;
    }
};

Person alice;
Person ivan;

RUB base_monthly_expenses(const Person& person)
{
    return person.food_exp
         + person.transport_exp
         + person.gasoline_exp
         + person.utilities_exp
         + person.owner_exp
         + person.rent_exp
         + person.car_loan_payment
         + person.mortgage_payment
         + person.gym_exp
         + person.petexp;
}

void alice_jobs()
{
    switch (year)
    {
        case 2026:
            alice.job1.salary = 80'000;
            alice.job1.active = true;
            break;
        case 2027:
            alice.job1.salary = 95'000;
            alice.job1.active = true;
            break;
        case 2028:
            alice.job1.salary = 110'000;
            alice.job1.active = true;
            break;
        case 2029:
            alice.job1.salary = 120'000;
            alice.job1.active = true;
            break;
        case 2030:
            alice.job1.salary = 140'000;
            alice.job1.active = true;
            break;
        case 2031:
            alice.job1.salary = 90'000;
            alice.job1.active = true;
            break;
        case 2032:
            alice.job1.salary = 67'000;
            alice.job1.active = true;
            break;
        case 2033:
            alice.job1.salary = 69'000;
            alice.job1.active = true;
            break;
        case 2034:
            alice.job1.salary = 99'000;
            alice.job1.active = true;
            break;
        case 2035:
            alice.job1.salary = 125'000;
            alice.job1.active = true;
            break;
        case 2036:
            alice.job1.salary = 140'000;
            alice.job1.active = true;
            break;
        default:
            break;
    }
}

void ivan_jobs(Person& person)
{
    switch (year)
    {
        case 2026:
            person.job1.salary = 75'000;
            person.job1.active = true;
            break;
        case 2027:
            person.job1.salary = 80'000;
            person.job1.active = true;
            break;
        case 2028:
            person.job1.salary = 55'000;
            person.job1.active = true;
            break;
        case 2029:
            person.job1.salary = 95'000;
            person.job1.active = true;
            break;
        case 2030:
            person.job1.salary = 95'000;
            person.job1.active = true;
            break;
        case 2031:
            person.job1.salary = 120'000;
            person.job1.active = true;
            break;
        case 2032:
            person.job1.salary = 125'000;
            person.job1.active = true;
            break;
        case 2033:
            person.job1.salary = 135'000;
            person.job1.active = true;
            break;
        case 2034:
            person.job1.salary = 135'000;
            person.job1.active = true;
            break;
        case 2035:
            person.job1.salary = 135'000;
            person.job1.active = true;
            break;
        case 2036:
            person.job1.salary = 140'000;
            person.job1.active = true;
            break;
        default:
            if (year > 2036)
            {
                person.job1.salary = 135'000;
                person.job1.active = true;
            }
            break;
    }
}

void alice_deposit()
{
    const double monthly_rate = 0.05 / 12.0;
    const double ndfl = 0.13;

    RUB interest = static_cast<RUB>(
        alice.deposit * monthly_rate);
    RUB tax = static_cast<RUB>(interest * ndfl);

    alice.deposit += interest - tax;
}

void ivan_deposit(Person& person)
{
    const double monthly_rate = 0.05 / 12.0;
    const double ndfl = 0.13;

    RUB interest = static_cast<RUB>(
        person.deposit * monthly_rate);
    RUB tax = static_cast<RUB>(interest * ndfl);

    person.deposit += interest - tax;
}

void alice_pet()
{
    switch (year)
    {
        case 2026:
            alice.petexp = 0;
            break;
        case 2027:
            alice.petexp = 4'000;
            break;
        case 2028:
            alice.petexp = 2'000;
            break;
        case 2029:
            alice.petexp = 3'000;
            break;
        case 2030:
            alice.petexp = 3'500;
            break;
        case 2031:
            alice.petexp = 3'500;
            break;
        case 2032:
            alice.petexp = 5'000;
            break;
        case 2033:
            alice.petexp = 3'500;
            break;
        case 2034:
            alice.petexp = 3'500;
            break;
        case 2035:
            alice.petexp = 4'000;
            break;
        case 2036:
            alice.petexp = 0;
            break;
        default:
            alice.petexp = 0;
            break;
    }
}

void ivan_pet(Person& person)
{
    switch (year)
    {
        case 2026:
            person.petexp = 0;
            break;
        case 2027:
            person.petexp = 0;
            break;
        case 2028:
            person.petexp = 0;
            break;
        case 2029:
            person.petexp = 10'000;
            break;
        case 2030:
            person.petexp = 5'000;
            break;
        case 2031:
            person.petexp = 5'000;
            break;
        case 2032:
            person.petexp = 5'000;
            break;
        case 2033:
            person.petexp = 7'000;
            break;
        case 2034:
            person.petexp = 0;
            break;
        case 2035:
            person.petexp = 9'000;
            break;
        case 2036:
            person.petexp = 5'000;
            break;
        default:
            person.petexp = 0;
            break;
    }
}

void alice_transport()
{
    switch (year)
    {
        case 2026:
            alice.transport_exp = 0;
            break;
        case 2027:
            alice.transport_exp = 4'000;
            break;
        case 2028:
            alice.transport_exp = 4'500;
            break;
        case 2029:
            alice.transport_exp = 5'000;
            break;
        case 2030:
            alice.transport_exp = 5'500;
            break;
        case 2031:
            alice.transport_exp = 0;
            break;
        case 2032:
            alice.transport_exp = 5'500;
            break;
        case 2033:
            alice.transport_exp = 6'000;
            break;
        case 2034:
            alice.transport_exp = 6'500;
            break;
        case 2035:
            alice.transport_exp = 7'000;
            break;
        case 2036:
            alice.transport_exp = 0;
            break;
        default:
            alice.transport_exp = 0;
            break;
    }
}

void alice_gasoline()
{
    if (year < 2027 || year > 2035)
    {
        alice.gasoline_exp = 0;
        return;
    }

    const double annual_inflation = 0.05;
    const int years_passed = year - 2027;

    alice.gasoline_exp = static_cast<RUB>(
        6'000 * std::pow(1.0 + annual_inflation, years_passed));
}

void ivan_transport(Person& person)
{
    if (year < 2027)
    {
        person.transport_exp = 0;
    }
    else
    {
        const RUB monthly_transport_in_2027 = 5'000;
        const RUB annual_transport_increase = 500;

        person.transport_exp = monthly_transport_in_2027 +
            annual_transport_increase * (year - 2027);
    }
}

void ivan_food(Person& person)
{
    switch (year)
    {
        case 2026:
            person.food_exp = 24'000;
            break;
        case 2027:
            person.food_exp = 25'200;
            break;
        case 2028:
            person.food_exp = 26'460;
            break;
        case 2029:
            person.food_exp = 27'783;
            break;
        case 2030:
            person.food_exp = 29'172;
            break;
        case 2031:
            person.food_exp = 30'631;
            break;
        case 2032:
            person.food_exp = 32'162;
            break;
        case 2033:
            person.food_exp = 33'770;
            break;
        case 2034:
            person.food_exp = 35'459;
            break;
        case 2035:
            person.food_exp = 37'232;
            break;
        case 2036:
            person.food_exp = 39'093;
            break;
        default:
            person.food_exp = static_cast<RUB>(
                39'093 * std::pow(1.05, year - 2036));
            break;
    }
}

void alice_utilities()
{
    switch (year)
    {
        case 2026:
            alice.utilities_exp = 10'000;
            break;
        case 2027:
            alice.utilities_exp = 10'450;
            break;
        case 2028:
            alice.utilities_exp = 10'920;
            break;
        case 2029:
            alice.utilities_exp = 11'411;
            break;
        case 2030:
            alice.utilities_exp = 11'925;
            break;
        case 2031:
            alice.utilities_exp = 12'462;
            break;
        case 2032:
            alice.utilities_exp = 13'023;
            break;
        case 2033:
            alice.utilities_exp = 13'609;
            break;
        case 2034:
            alice.utilities_exp = 14'221;
            break;
        case 2035:
            alice.utilities_exp = 14'861;
            break;
        case 2036:
            alice.utilities_exp = 15'530;
            break;
        default:
            alice.utilities_exp = static_cast<RUB>(
                15'530 * std::pow(1.045, year - 2036));
            break;
    }
}

void ivan_utilities(Person& person)
{
    switch (year)
    {
        case 2026:
            person.utilities_exp = 9'000;
            break;
        case 2027:
            person.utilities_exp = 9'405;
            break;
        case 2028:
            person.utilities_exp = 9'828;
            break;
        case 2029:
            person.utilities_exp = 10'270;
            break;
        case 2030:
            person.utilities_exp = 10'732;
            break;
        case 2031:
            person.utilities_exp = 11'215;
            break;
        case 2032:
            person.utilities_exp = 11'720;
            break;
        case 2033:
            person.utilities_exp = 12'247;
            break;
        case 2034:
            person.utilities_exp = 12'798;
            break;
        case 2035:
            person.utilities_exp = 13'374;
            break;
        case 2036:
            person.utilities_exp = 13'976;
            break;
        default:
            person.utilities_exp = static_cast<RUB>(
                13'976 * std::pow(1.045, year - 2036));
            break;
    }
}

void alice_rent()
{
    const RUB monthly_rent_in_2026 = 32'000;
    const double annual_rent_increase = 0.05;

    alice.rent_exp = static_cast<RUB>(
        monthly_rent_in_2026 *
        std::pow(1.0 + annual_rent_increase, year - 2026));
}

const int ivan_purchase_start_year = 2029;
const int ivan_mortgage_duration_months = 180;
const double ivan_mortgage_annual_rate = 0.09;
const double ivan_apartment_price_growth = 0.03;

struct Calendar_month
{
    int year = 0;
    int month = 0;
};

struct Housing_expenses
{
    RUB rent = 0;
    RUB utilities = 0;
    RUB maintenance = 0;
    RUB property_tax = 0;
    RUB mortgage_insurance = 0;
    RUB purchase_fees = 0;
    RUB purchase_cash = 0;
    RUB mortgage_interest = 0;
    RUB mortgage_principal = 0;
    RUB mortgage_prepayments = 0;
};

struct Ivan_housing
{
    Calendar_month purchase_date;
    Calendar_month mortgage_end_date;
    RUB purchase_price = 0;
    RUB purchase_reserve = 0;
    RUB money_before_purchase = 0;
    RUB minimum_down_payment = 0;
    RUB original_mortgage = 0;
    RUB scheduled_mortgage_payment = 0;
    RUB apartment_value = 0;
    RUB maintenance = 0;
    RUB property_tax = 0;
    RUB mortgage_insurance = 0;

    Housing_expenses total;
    RUB previous_year_housing_outflow = 0;
    int months_renting = 0;
    int months_with_mortgage = 0;
    int months_in_saving_mode = 0;
    int months_with_second_job = 0;
    int months_with_debt = 0;
};

bool ivan_owns_apartment(const Ivan_housing& housing)
{
    return housing.purchase_date.year != 0;
}

RUB ivan_apartment_price(int price_year)
{
    const RUB price_in_2029 = 4'500'000;
    int years_from_2029 = price_year - ivan_purchase_start_year;

    return static_cast<RUB>(std::lround(
        price_in_2029 *
        std::pow(1.0 + ivan_apartment_price_growth, years_from_2029)));
}

void ivan_rent(Person& person, const Ivan_housing& housing)
{
    const RUB monthly_rent_in_2026 = 20'000;
    const double annual_rent_increase = 0.05;

    person.rent_exp = 0;
    if (!ivan_owns_apartment(housing))
    {
        person.rent_exp = static_cast<RUB>(
            monthly_rent_in_2026 *
            std::pow(1.0 + annual_rent_increase, year - 2026));
    }
}

RUB ivan_purchase_fees(RUB price)
{
    const double fee_rate = 0.01;
    return static_cast<RUB>(std::lround(price * fee_rate));
}

RUB ivan_purchase_reserve(const Person& person)
{
    const int reserve_months = 2;
    return reserve_months * base_monthly_expenses(person);
}

RUB ivan_money_available_for_purchase(const Person& person)
{
    RUB available = person.cash + person.deposit - ivan_purchase_reserve(person);
    return std::max<RUB>(0, available);
}

void ivan_buy_apartment(Person& person, Ivan_housing& housing,
                        RUB price, RUB purchase_cash, RUB fees)
{
    housing.purchase_reserve = ivan_purchase_reserve(person);
    housing.money_before_purchase = person.cash + person.deposit;
    RUB cash_due = purchase_cash + fees;
    RUB from_cash = std::min(person.cash, cash_due);
    person.cash -= from_cash;
    person.deposit -= cash_due - from_cash;

    housing.purchase_date = {year, month};
    housing.purchase_price = price;
    housing.total.purchase_cash = purchase_cash;
    housing.total.purchase_fees = fees;
    housing.original_mortgage = price - purchase_cash;
}

RUB ivan_calculate_mortgage_payment(RUB loan_amount)
{
    const double monthly_rate = ivan_mortgage_annual_rate / 12.0;
    const double payment_factor = std::pow(
        1.0 + monthly_rate, ivan_mortgage_duration_months);

    return static_cast<RUB>(std::lround(
        loan_amount * monthly_rate * payment_factor /
        (payment_factor - 1.0)));
}

void ivan_start_mortgage(Ivan_housing& mortgage_housing)
{
    if (year < ivan_purchase_start_year ||
        ivan_owns_apartment(mortgage_housing) || ivan.debt_balance > 0)
    {
        return;
    }

    const double minimum_down_payment_rate = 0.10;
    RUB price = ivan_apartment_price(year);
    RUB fees = ivan_purchase_fees(price);
    RUB available = ivan_money_available_for_purchase(ivan);
    RUB down_payment = std::min(price, available - fees);
    RUB minimum_down_payment = static_cast<RUB>(
        std::ceil(price * minimum_down_payment_rate));

    if (down_payment < minimum_down_payment)
    {
        return;
    }

    mortgage_housing.minimum_down_payment = minimum_down_payment;
    ivan_buy_apartment(ivan, mortgage_housing, price, down_payment, fees);

    ivan.mortgage_balance = mortgage_housing.original_mortgage;
    if (ivan.mortgage_balance > 0)
    {
        ivan.mortgage_months_left = ivan_mortgage_duration_months;
        mortgage_housing.scheduled_mortgage_payment =
            ivan_calculate_mortgage_payment(ivan.mortgage_balance);
    }

    std::cout << "  [Ivan, mortgage plan] Bought for " << price
              << " RUB, down payment " << down_payment
              << " RUB, fees " << fees
              << " RUB, loan " << ivan.mortgage_balance << " RUB\n";
}

void ivan_buy_with_savings(Person& ivan_savings, Ivan_housing& savings_housing)
{
    if (year < ivan_purchase_start_year ||
        ivan_owns_apartment(savings_housing) || ivan_savings.debt_balance > 0)
    {
        return;
    }

    RUB price = ivan_apartment_price(year);
    RUB fees = ivan_purchase_fees(price);

    if (ivan_money_available_for_purchase(ivan_savings) < price + fees)
    {
        return;
    }

    ivan_buy_apartment(ivan_savings, savings_housing, price, price, fees);

    std::cout << "  [Ivan, savings plan] Bought for "
              << price << " RUB, fees "
              << fees << " RUB\n";
}

void ivan_owner_expenses(Person& person, Ivan_housing& housing)
{
    if (!ivan_owns_apartment(housing))
    {
        return;
    }

    const double annual_maintenance_rate = 0.007;
    const double annual_property_tax_rate = 0.001;

    housing.apartment_value = ivan_apartment_price(year);
    housing.maintenance = static_cast<RUB>(std::lround(
        housing.apartment_value * annual_maintenance_rate / 12.0));
    housing.property_tax = static_cast<RUB>(std::lround(
        housing.apartment_value * annual_property_tax_rate / 12.0));
    person.owner_exp = housing.maintenance + housing.property_tax;
}

void ivan_calculate_mortgage_costs(Ivan_housing& mortgage_housing)
{
    ivan.mortgage_payment = 0;
    mortgage_housing.mortgage_insurance = 0;
    if (ivan.mortgage_balance == 0)
    {
        return;
    }

    const double monthly_rate = ivan_mortgage_annual_rate / 12.0;
    const double annual_insurance_rate = 0.005;
    mortgage_housing.mortgage_insurance = static_cast<RUB>(std::lround(
        ivan.mortgage_balance * annual_insurance_rate / 12.0));
    ivan.owner_exp += mortgage_housing.mortgage_insurance;

    RUB interest = static_cast<RUB>(std::lround(
        ivan.mortgage_balance * monthly_rate));
    RUB amount_due = ivan.mortgage_balance + interest;

    ivan.mortgage_payment =
        std::min(mortgage_housing.scheduled_mortgage_payment, amount_due);
    if (ivan.mortgage_months_left == 1)
    {
        ivan.mortgage_payment = amount_due;
    }

    RUB principal = ivan.mortgage_payment - interest;
    ivan.mortgage_balance -= principal;
    ivan.mortgage_months_left--;

    mortgage_housing.total.mortgage_interest += interest;
    mortgage_housing.total.mortgage_principal += principal;
    mortgage_housing.months_with_mortgage++;
}

void ivan_record_housing_month(const Person& person, Ivan_housing& housing,
                               RUB mortgage_prepayment)
{
    housing.total.rent += person.rent_exp;
    housing.total.utilities += person.utilities_exp;
    housing.total.maintenance += housing.maintenance;
    housing.total.property_tax += housing.property_tax;
    housing.total.mortgage_insurance += housing.mortgage_insurance;
    housing.total.mortgage_prepayments += mortgage_prepayment;

    if (!ivan_owns_apartment(housing))
    {
        housing.months_renting++;
    }

    if (housing.original_mortgage > 0 &&
        person.mortgage_balance == 0 && housing.mortgage_end_date.year == 0)
    {
        housing.mortgage_end_date = {year, month};
    }

    if (person.saving_mode)
    {
        housing.months_in_saving_mode++;
    }

    if (person.debt_balance > 0)
    {
        housing.months_with_debt++;
    }
}

RUB ivan_housing_running_cost(const Housing_expenses& expenses)
{
    return expenses.rent
         + expenses.utilities
         + expenses.maintenance
         + expenses.property_tax
         + expenses.mortgage_insurance
         + expenses.purchase_fees
         + expenses.mortgage_interest;
}

RUB ivan_housing_cash_outflow(const Housing_expenses& expenses)
{
    return ivan_housing_running_cost(expenses)
         + expenses.purchase_cash
         + expenses.mortgage_principal
         + expenses.mortgage_prepayments;
}

RUB ivan_net_worth(const Person& person, const Ivan_housing& housing)
{
    return person.cash + person.deposit + housing.apartment_value
         - person.mortgage_balance - person.debt_balance;
}

void alice_start_car_loan()
{
    const RUB car_price = 1'500'000;
    const int loan_duration_months = 60;
    const double annual_interest_rate = 0.10;
    const double monthly_interest_rate = annual_interest_rate / 12.0;

    if (year == 2027 && month == 1 &&
        alice.car_loan_balance == 0)
    {
        RUB down_payment = alice.cash + alice.deposit;
        if (down_payment > car_price)
        {
            down_payment = car_price;
        }

        RUB from_cash = std::min(alice.cash, down_payment);
        alice.cash -= from_cash;
        RUB from_deposit = down_payment - from_cash;
        alice.deposit -= from_deposit;

        RUB loan_amount = car_price - down_payment;
        alice.car_loan_balance = loan_amount;
        if (loan_amount > 0)
        {
            alice.car_loan_months_left = loan_duration_months;

            const double payment_factor =
                std::pow(1.0 + monthly_interest_rate,
                         loan_duration_months);

            alice.scheduled_car_loan_payment = static_cast<RUB>(
                loan_amount * monthly_interest_rate * payment_factor /
                (payment_factor - 1.0));
        }

        std::cout << "  [Car purchase] down payment = "
                  << down_payment << ", loan = "
                  << loan_amount << " RUB\n";
    }
}

void alice_pay_car_loan()
{
    alice.car_loan_payment = 0;
    if (alice.car_loan_balance == 0)
    {
        return;
    }

    const double annual_interest_rate = 0.10;
    const double monthly_interest_rate = annual_interest_rate / 12.0;
    RUB monthly_interest = static_cast<RUB>(
        alice.car_loan_balance * monthly_interest_rate);
    RUB amount_due = alice.car_loan_balance + monthly_interest;

    alice.car_loan_payment =
        std::min(alice.scheduled_car_loan_payment, amount_due);

    if (alice.car_loan_months_left == 1)
    {
        alice.car_loan_payment = amount_due;
    }

    alice.car_loan_balance = amount_due - alice.car_loan_payment;
    alice.car_loan_months_left--;

    if (alice.car_loan_balance == 0)
    {
        alice.car_loan_months_left = 0;
    }
}

RUB calculate_progressive_tax(RUB annual_income)
{
    const RUB first_limit = 2'400'000;
    const RUB second_limit = 5'000'000;
    const RUB third_limit = 20'000'000;
    const RUB fourth_limit = 50'000'000;

    if (annual_income <= 0)
    {
        return 0;
    }

    if (annual_income <= first_limit)
    {
        return static_cast<RUB>(
            annual_income * 0.13);
    }

    if (annual_income <= second_limit)
    {
        return static_cast<RUB>(
            312'000 +
            (annual_income - first_limit) * 0.15);
    }

    if (annual_income <= third_limit)
    {
        return static_cast<RUB>(
            702'000 +
            (annual_income - second_limit) * 0.18);
    }

    if (annual_income <= fourth_limit)
    {
        return static_cast<RUB>(
            3'402'000 +
            (annual_income - third_limit) * 0.20);
    }

    return static_cast<RUB>(
        9'402'000 +
        (annual_income - fourth_limit) * 0.22);
}

void alice_tax()
{
    RUB total_tax = calculate_progressive_tax(
        alice.yearly_salary);

    RUB tax = total_tax - alice.taxes_paid;

    if (tax < 0)
    {
        tax = 0;
    }

    alice.cash -= tax;
    alice.taxes_paid += tax;
}

void ivan_tax(Person& person)
{
    RUB total_tax = calculate_progressive_tax(
        person.yearly_salary);

    RUB tax = total_tax - person.taxes_paid;

    if (tax < 0)
    {
        tax = 0;
    }

    person.cash -= tax;
    person.taxes_paid += tax;
}

void alice_tax_refund()
{
    const double refund_rate = 0.07;

    RUB refund = static_cast<RUB>(
        alice.yearly_salary * refund_rate);

    if (refund > alice.taxes_paid)
    {
        refund = alice.taxes_paid;
    }

    alice.taxes_refund = refund;
    alice.cash += refund;
    alice.taxes_paid = 0;
    alice.yearly_salary = 0;
}

void ivan_tax_refund(Person& person)
{
    const double refund_rate = 0.10;

    RUB refund = static_cast<RUB>(
        person.yearly_salary * refund_rate);

    if (refund > person.taxes_paid)
    {
        refund = person.taxes_paid;
    }

    person.taxes_refund = refund;
    person.cash += refund;
    person.taxes_paid = 0;
    person.yearly_salary = 0;
}

void update_saving_mode(Person& person, RUB base_expenses)
{
    RUB reserves = person.cash + person.deposit;
    RUB enter_threshold = base_expenses * 2;
    RUB exit_threshold = base_expenses * 4;

    if (!person.saving_mode && reserves < enter_threshold)
    {
        person.saving_mode = true;
    }
    else if (person.saving_mode && reserves > exit_threshold)
    {
        person.saving_mode = false;
    }
}

RUB actual_monthly_expenses(const Person& person)
{
    if (!person.saving_mode)
    {
        return base_monthly_expenses(person);
    }

    RUB food_spent = person.food_exp * 75 / 100;
    RUB transport_spent = person.transport_exp * 60 / 100;
    RUB gasoline_spent = person.gasoline_exp * 60 / 100;
    RUB pet_spent = person.petexp * 85 / 100;

    return food_spent
         + transport_spent
         + gasoline_spent
         + person.utilities_exp
         + person.owner_exp
         + person.rent_exp
         + person.car_loan_payment
         + person.mortgage_payment
         + person.gym_exp
         + pet_spent;
}

void pay_monthly_expenses(
    Person& person,
    RUB monthly_expenses)
{
    if (person.cash < monthly_expenses)
    {
        RUB shortage = monthly_expenses - person.cash;
        RUB withdrawal = shortage;

        if (withdrawal > person.deposit)
        {
            withdrawal = person.deposit;
        }

        person.deposit -= withdrawal;
        person.cash += withdrawal;
    }

    person.cash -= monthly_expenses;

    if (person.cash < 0)
    {
        person.debt_balance += -person.cash;
        person.cash = 0;
    }
}

RUB save_or_prepay_loans(Person& person, RUB base_expenses)
{
    RUB reserve = base_expenses * 2;

    if (person.cash <= reserve)
    {
        return 0;
    }

    RUB surplus = person.cash - reserve;
    person.cash -= surplus;

    bool has_loan = (person.car_loan_balance > 0)
                 || (person.mortgage_balance > 0);

    if (!has_loan)
    {
        person.deposit += surplus;
        return 0;
    }

    RUB prepay = surplus / 2;
    RUB to_deposit = surplus - prepay;

    if (person.car_loan_balance > 0 && prepay > 0)
    {
        RUB amount = std::min(prepay, person.car_loan_balance);
        person.car_loan_balance -= amount;
        prepay -= amount;

        if (person.car_loan_balance == 0)
        {
            person.car_loan_months_left = 0;
        }
    }

    RUB mortgage_prepayment = std::min(prepay, person.mortgage_balance);
    person.mortgage_balance -= mortgage_prepayment;
    prepay -= mortgage_prepayment;

    if (mortgage_prepayment > 0 && person.mortgage_balance == 0)
    {
        person.mortgage_months_left = 0;
    }

    person.deposit += to_deposit + prepay;
    return mortgage_prepayment;
}

RUB monthly_illness_bill()
{
    if (chance(2))
    {
        return rand_range(15'000, 60'000);
    }

    return 0;
}

void apply_sudden_illness(Person& person, const char* name, RUB bill)
{
    if (bill == 0)
    {
        return;
    }

    person.cash -= bill;

    std::cout << "  [Illness] " << name
              << " paid " << bill << " RUB\n";
}

void apply_car_repair(Person& person, const char* name)
{
    if (!chance(4))
    {
        return;
    }

    RUB bill = rand_range(10'000, 50'000);
    person.cash -= bill;

    std::cout << "  [Car repair] " << name
              << " paid " << bill << " RUB\n";
}

RUB apply_sudden_events(Person& ivan_savings)
{
    apply_sudden_illness(alice, "Alice", monthly_illness_bill());

    RUB ivan_bill = monthly_illness_bill();
    apply_sudden_illness(ivan, "Ivan (mortgage plan)", ivan_bill);
    apply_sudden_illness(ivan_savings, "Ivan (savings plan)", ivan_bill);

    if (year >= 2027 && year <= 2035)
    {
        apply_car_repair(alice, "Alice");
    }

    return ivan_bill;
}

void update_extra_job(Person& person, RUB base_expenses)
{
    RUB reserves = person.cash + person.deposit;

    bool can_leave_second_job = person.job2.active
        && person.debt_balance == 0
        && reserves > base_expenses * 4;

    if (can_leave_second_job)
    {
        person.job2.active = false;
        person.job2.salary = 0;
        person.job2_search_months_left = 0;
        return;
    }

    bool needs_second_job = (person.debt_balance > 0)
        || (reserves < base_expenses * 2);

    if (needs_second_job && !person.job2.active)
    {
        if (person.job2_search_months_left <= 0)
        {
            person.job2_search_months_left = 2;
        }

        person.job2_search_months_left--;

        if (person.job2_search_months_left == 0)
        {
            RUB base = person.job1.active ? person.job1.salary : 0;
            RUB part_time = base * 35 / 100;

            if (part_time < 20'000)
            {
                part_time = 20'000;
            }

            person.job2.salary = part_time;
            person.job2.active = true;
        }
    }
}

RUB handle_debt(Person& person)
{
    if (person.debt_balance > 0 && person.cash > 0)
    {
        RUB payment = person.cash;
        if (payment > person.debt_balance)
        {
            payment = person.debt_balance;
        }

        person.cash -= payment;
        person.debt_balance -= payment;
    }

    const double monthly_penalty = 0.005;
    RUB interest = static_cast<RUB>(person.debt_balance * monthly_penalty);
    person.debt_balance += interest;
    return interest;
}

void alice_print()
{
    std::cout << "\nFinal report: Alice\n";
    std::cout << "Cash: " << alice.cash << " RUB\n";
    std::cout << "Bank deposit: " << alice.deposit << " RUB\n";
    std::cout << "Car loan balance: "
              << alice.car_loan_balance << " RUB\n";
    std::cout << "Debt balance: "
              << alice.debt_balance << " RUB\n";
    std::cout << "Job1 active: "
              << (alice.job1.active ? "yes" : "no") << "\n";
    std::cout << "Job2 active: "
              << (alice.job2.active ? "yes" : "no") << "\n";
    if (alice.job2.active)
    {
        std::cout << "Job2 salary: "
                  << alice.job2.salary << " RUB\n";
    }
    std::cout << "Saving mode at finish: "
              << (alice.saving_mode ? "ON" : "off") << "\n";
    std::cout << "Total capital: "
              << alice.cash + alice.deposit
                 - alice.car_loan_balance - alice.debt_balance
              << " RUB\n";
}

struct Ivan_budget_totals
{
    RUB primary_salary = 0;
    RUB second_salary = 0;
    RUB salary_tax = 0;
    RUB tax_refunds = 0;
    RUB net_deposit_interest = 0;
    RUB other_living_expenses = 0;
    RUB illness_bills = 0;
    RUB other_debt_interest = 0;
};

struct Ivan_budget
{
    Ivan_budget_totals total;
    Ivan_budget_totals previous_year;
    RUB starting_liquid_money = 0;
    RUB previous_year_liquid_money = 0;
    RUB lowest_liquid_money = 0;
    Calendar_month lowest_liquid_money_date;
    double highest_housing_share = 0;
    Calendar_month highest_housing_share_date;
    int months_with_high_housing_cost = 0;
};

Ivan_budget ivan_start_budget(const Person& person)
{
    Ivan_budget budget;
    budget.starting_liquid_money = person.cash + person.deposit;
    budget.previous_year_liquid_money = budget.starting_liquid_money;
    return budget;
}

RUB ivan_budget_income(const Ivan_budget_totals& total)
{
    return total.primary_salary
         + total.second_salary
         - total.salary_tax
         + total.tax_refunds
         + total.net_deposit_interest;
}

RUB ivan_budget_other_costs(const Ivan_budget_totals& total)
{
    return total.other_living_expenses
         + total.illness_bills
         + total.other_debt_interest;
}

RUB ivan_monthly_housing_bill(const Person& person)
{
    return person.rent_exp
         + person.utilities_exp
         + person.owner_exp
         + person.mortgage_payment;
}

void ivan_record_housing_burden(Ivan_budget& budget, RUB net_salary,
                                RUB housing_bill)
{
    const double high_share = 0.50;

    if (net_salary == 0)
    {
        if (housing_bill > 0)
        {
            budget.months_with_high_housing_cost++;
        }
        return;
    }

    double share = static_cast<double>(housing_bill) / net_salary;
    if (share > high_share)
    {
        budget.months_with_high_housing_cost++;
    }

    if (share > budget.highest_housing_share)
    {
        budget.highest_housing_share = share;
        budget.highest_housing_share_date = {year, month};
    }
}

void ivan_record_month_end(Ivan_budget& budget, const Person& person,
                           RUB other_expenses, RUB illness_bill,
                           RUB debt_interest)
{
    budget.total.other_living_expenses += other_expenses;
    budget.total.illness_bills += illness_bill;
    budget.total.other_debt_interest += debt_interest;

    RUB liquid_money = person.cash + person.deposit;
    if (budget.lowest_liquid_money_date.year == 0 ||
        liquid_money < budget.lowest_liquid_money)
    {
        budget.lowest_liquid_money = liquid_money;
        budget.lowest_liquid_money_date = {year, month};
    }
}

void ivan_record_tax_refund(Person& person, Ivan_budget& budget)
{
    ivan_tax_refund(person);
    budget.total.tax_refunds += person.taxes_refund;
}

void print_calendar_month(const Calendar_month& date)
{
    std::cout << date.year << '-';
    if (date.month < 10)
    {
        std::cout << '0';
    }
    std::cout << date.month;
}

void ivan_print_annual_summary(const Person& person, Ivan_housing& housing,
                               Ivan_budget& budget, const char* plan)
{
    RUB total_housing = ivan_housing_cash_outflow(housing.total);
    RUB year_housing = total_housing - housing.previous_year_housing_outflow;
    housing.previous_year_housing_outflow = total_housing;

    RUB income = ivan_budget_income(budget.total)
               - ivan_budget_income(budget.previous_year);
    RUB other_costs = ivan_budget_other_costs(budget.total)
                    - ivan_budget_other_costs(budget.previous_year);
    RUB liquid_money = person.cash + person.deposit;
    RUB change_in_liquid_money = liquid_money - budget.previous_year_liquid_money;

    std::cout << "  " << plan
              << " | income after tax: " << income
              << " | housing paid: " << year_housing
              << " | other costs: " << other_costs
              << " | change in savings: " << change_in_liquid_money
              << " | savings: " << liquid_money
              << " | mortgage left: " << person.mortgage_balance
              << " | net worth: " << ivan_net_worth(person, housing)
              << '\n';

    budget.previous_year = budget.total;
    budget.previous_year_liquid_money = liquid_money;
}

void ivan_print_month(const Person& person, const Ivan_housing& housing,
                      const char* plan, RUB monthly_expenses,
                      RUB mortgage_prepayment)
{
    std::cout << "Ivan (" << plan << "):\n";
    std::cout << "  Job1 salary: "
              << (person.job1.active ? person.job1.salary : 0)
              << " RUB\n";
    std::cout << "  Job2 salary next month: "
              << (person.job2.active ? person.job2.salary : 0)
              << " RUB\n";
    std::cout << "  Cash: " << person.cash << " RUB\n";
    std::cout << "  Bank deposit: " << person.deposit << " RUB\n";
    std::cout << "  Debt balance: " << person.debt_balance << " RUB\n";
    std::cout << "  Food expenses: " << person.food_exp << " RUB\n";
    std::cout << "  Transport: " << person.transport_exp << " RUB\n";
    std::cout << "  Pet expenses: " << person.petexp << " RUB\n";
    std::cout << "  Utilities: " << person.utilities_exp << " RUB\n";
    std::cout << "  Rent: " << person.rent_exp << " RUB\n";
    std::cout << "  Maintenance: " << housing.maintenance << " RUB\n";
    std::cout << "  Property tax: " << housing.property_tax << " RUB\n";
    std::cout << "  Mortgage insurance: "
              << housing.mortgage_insurance << " RUB\n";
    std::cout << "  Regular mortgage payment: "
              << person.mortgage_payment << " RUB\n";
    std::cout << "  Mortgage prepayment: "
              << mortgage_prepayment << " RUB\n";
    std::cout << "  Mortgage balance: "
              << person.mortgage_balance << " RUB\n";
    std::cout << "  Total monthly expenses: " << monthly_expenses << " RUB\n";
    std::cout << "  Saving mode: "
              << (person.saving_mode ? "ON" : "off") << '\n';
}

void ivan_print_purchase(const Person& person, const Ivan_housing& housing)
{
    if (ivan_owns_apartment(housing))
    {
        std::cout << "  Purchase month: ";
        print_calendar_month(housing.purchase_date);
        std::cout << '\n';
        std::cout << "  Purchase price: "
                  << housing.purchase_price << " RUB\n";
        std::cout << "  Cash and deposits before purchase: "
                  << housing.money_before_purchase << " RUB\n";
        std::cout << "  Required two-month reserve: "
                  << housing.purchase_reserve << " RUB\n";
    }
    else
    {
        std::cout << "  Apartment purchase: still renting at the end\n";
    }

    if (housing.original_mortgage > 0)
    {
        std::cout << "  Minimum down payment: "
                  << housing.minimum_down_payment << " RUB\n";
        std::cout << "  Actual down payment: "
                  << housing.total.purchase_cash << " RUB\n";
        std::cout << "  Original mortgage: " << housing.original_mortgage
                  << " RUB\n";
        std::cout << "  Regular mortgage payment: "
                  << housing.scheduled_mortgage_payment << " RUB\n";
        std::cout << "  Mortgage paid off: ";
        if (person.mortgage_balance == 0)
        {
            print_calendar_month(housing.mortgage_end_date);
        }
        else
        {
            std::cout << "still outstanding";
        }
        std::cout << '\n';
    }
}

void ivan_print_housing_expenses(const Housing_expenses& expenses)
{
    std::cout << "  Rent: " << expenses.rent << " RUB\n";
    std::cout << "  Utilities: " << expenses.utilities << " RUB\n";
    std::cout << "  Maintenance: " << expenses.maintenance << " RUB\n";
    std::cout << "  Property tax: " << expenses.property_tax << " RUB\n";
    std::cout << "  Mortgage insurance: " << expenses.mortgage_insurance
              << " RUB\n";
    std::cout << "  Purchase fees: " << expenses.purchase_fees << " RUB\n";
    std::cout << "  Mortgage interest: " << expenses.mortgage_interest
              << " RUB\n";
    std::cout << "  Housing costs excluding equity: "
              << ivan_housing_running_cost(expenses) << " RUB\n";

    std::cout << "  Cash paid toward purchase price: "
              << expenses.purchase_cash << " RUB\n";
    std::cout << "  Principal in regular mortgage payments: "
              << expenses.mortgage_principal << " RUB\n";
    std::cout << "  Mortgage prepayments: "
              << expenses.mortgage_prepayments << " RUB\n";
    std::cout << "  Total cash paid for housing: "
              << ivan_housing_cash_outflow(expenses) << " RUB\n";
}

void ivan_print_budget_totals(const Ivan_budget& budget,
                              const Person& person,
                              const Ivan_housing& housing)
{
    const Ivan_budget_totals& total = budget.total;
    RUB income = ivan_budget_income(total);
    RUB other_costs = ivan_budget_other_costs(total);
    RUB housing_paid = ivan_housing_cash_outflow(housing.total);
    RUB liquid_money = person.cash + person.deposit;

    std::cout << "\nIncome and other expenses\n";
    std::cout << "  Main job salary: "
              << total.primary_salary << " RUB\n";
    std::cout << "  Second job salary: "
              << total.second_salary << " RUB\n";
    std::cout << "  Salary tax withheld: " << total.salary_tax << " RUB\n";
    std::cout << "  Tax refunds received: " << total.tax_refunds << " RUB\n";
    std::cout << "  Deposit interest after tax: "
              << total.net_deposit_interest << " RUB\n";
    std::cout << "  Total after-tax income: " << income << " RUB\n";
    std::cout << "  Regular living expenses outside housing: "
              << total.other_living_expenses << " RUB\n";
    std::cout << "  Illness bills: " << total.illness_bills << " RUB\n";
    std::cout << "  Interest on other debt: "
              << total.other_debt_interest << " RUB\n";
    std::cout << "  Total expenses outside housing: "
              << other_costs << " RUB\n";

    std::cout << "\nCash and deposit reconciliation\n";
    std::cout << "  Starting cash and deposits: "
              << budget.starting_liquid_money << " RUB\n";
    std::cout << "  + After-tax income: " << income << " RUB\n";
    std::cout << "  - Housing outflow: " << housing_paid << " RUB\n";
    std::cout << "  - Other expenses: " << other_costs << " RUB\n";
    std::cout << "  + Expenses still financed by other debt: "
              << person.debt_balance << " RUB\n";
    std::cout << "  = Ending cash and deposits: " << liquid_money << " RUB\n";

    RUB calculated_balance = budget.starting_liquid_money + income
                              - housing_paid - other_costs
                              + person.debt_balance;
    if (calculated_balance != liquid_money)
    {
        std::cout << "  Reconciliation difference: "
                  << liquid_money - calculated_balance << " RUB\n";
    }
}

void ivan_print_budget_pressure(const Ivan_budget& budget)
{
    std::cout << "  Lowest month-end cash and deposits: "
              << budget.lowest_liquid_money << " RUB in ";
    print_calendar_month(budget.lowest_liquid_money_date);
    std::cout << '\n';

    if (budget.highest_housing_share_date.year != 0)
    {
        int percent = static_cast<int>(
            std::lround(budget.highest_housing_share * 100.0));
        std::cout << "  Peak regular housing bill as a share of take-home pay: "
                  << percent << "% in ";
        print_calendar_month(budget.highest_housing_share_date);
        std::cout << '\n';
    }

    std::cout << "  Months with regular housing costs over half of take-home pay: "
              << budget.months_with_high_housing_cost << '\n';
}

void ivan_print(const Person& person, const Ivan_housing& housing,
                const Ivan_budget& budget, const char* plan,
                int months_simulated)
{
    std::cout << "\nFinal report: Ivan (" << plan << ")\n";
    ivan_print_purchase(person, housing);

    std::cout << "\nHousing expenses over " << months_simulated << " months\n";
    ivan_print_housing_expenses(housing.total);

    if (housing.original_mortgage > 0)
    {
        RUB principal_paid = housing.total.mortgage_principal
                           + housing.total.mortgage_prepayments;
        std::cout << "  Mortgage principal paid: " << principal_paid
                  << " of " << housing.original_mortgage << " RUB\n";

        if (person.mortgage_balance == 0)
        {
            int months_saved = ivan_mortgage_duration_months
                             - housing.months_with_mortgage;
            std::cout << "  Paid off " << months_saved
                      << " months before the scheduled end\n";
        }
    }

    std::cout << "  Months renting: " << housing.months_renting << '\n';
    std::cout << "  Months paying a mortgage: "
              << housing.months_with_mortgage << '\n';

    std::cout << "\nEnding position\n";
    std::cout << "  Cash: " << person.cash << " RUB\n";
    std::cout << "  Bank deposit: " << person.deposit << " RUB\n";
    std::cout << "  Apartment value: " << housing.apartment_value << " RUB\n";
    std::cout << "  Mortgage balance: " << person.mortgage_balance << " RUB\n";
    std::cout << "  Other debt: " << person.debt_balance << " RUB\n";
    std::cout << "  Net worth: "
              << ivan_net_worth(person, housing) << " RUB\n";

    ivan_print_budget_totals(budget, person, housing);

    std::cout << "\nBudget pressure\n";
    ivan_print_budget_pressure(budget);
    std::cout << "  Months in saving mode: "
              << housing.months_in_saving_mode << '\n';
    std::cout << "  Months earning a second salary: "
              << housing.months_with_second_job << '\n';
    std::cout << "  Months ending with other debt: "
              << housing.months_with_debt << '\n';
}

const int comparison_label_width = 34;
const int comparison_value_width = 16;

void print_housing_comparison_row(const char* label, RUB mortgage_value,
                                  RUB savings_value, const char* unit)
{
    std::cout << "  " << std::left
              << std::setw(comparison_label_width) << label << std::right
              << " | " << std::setw(comparison_value_width) << mortgage_value
              << " | " << std::setw(comparison_value_width) << savings_value
              << " | " << unit << '\n';
}

void ivan_print_housing_comparison(
    const Person& mortgage_person, const Ivan_housing& mortgage_housing,
    const Person& savings_person, const Ivan_housing& savings_housing,
    const Calendar_month& last_month)
{
    RUB mortgage_net_worth = ivan_net_worth(mortgage_person, mortgage_housing);
    RUB savings_net_worth = ivan_net_worth(savings_person, savings_housing);

    std::cout << "\nIvan's housing comparison through ";
    print_calendar_month(last_month);
    std::cout << '\n';
    std::cout << "  " << std::left
              << std::setw(comparison_label_width) << "Measure" << std::right
              << " | " << std::setw(comparison_value_width) << "Mortgage plan"
              << " | " << std::setw(comparison_value_width) << "Savings plan"
              << " | Unit\n";

    print_housing_comparison_row(
        "Rent paid", mortgage_housing.total.rent,
        savings_housing.total.rent, "RUB");
    print_housing_comparison_row(
        "Mortgage interest", mortgage_housing.total.mortgage_interest,
        savings_housing.total.mortgage_interest, "RUB");
    print_housing_comparison_row(
        "Housing costs excluding equity",
        ivan_housing_running_cost(mortgage_housing.total),
        ivan_housing_running_cost(savings_housing.total), "RUB");
    print_housing_comparison_row(
        "Total housing cash paid",
        ivan_housing_cash_outflow(mortgage_housing.total),
        ivan_housing_cash_outflow(savings_housing.total), "RUB");
    print_housing_comparison_row(
        "Cash and deposits", mortgage_person.cash + mortgage_person.deposit,
        savings_person.cash + savings_person.deposit, "RUB");
    print_housing_comparison_row(
        "Apartment value", mortgage_housing.apartment_value,
        savings_housing.apartment_value, "RUB");
    print_housing_comparison_row(
        "Net worth", mortgage_net_worth, savings_net_worth, "RUB");
    print_housing_comparison_row(
        "Time renting", mortgage_housing.months_renting,
        savings_housing.months_renting, "months");
    print_housing_comparison_row(
        "Time in saving mode", mortgage_housing.months_in_saving_mode,
        savings_housing.months_in_saving_mode, "months");
    print_housing_comparison_row(
        "Time with other debt", mortgage_housing.months_with_debt,
        savings_housing.months_with_debt, "months");

    RUB difference = mortgage_net_worth - savings_net_worth;
    if (difference > 0)
    {
        std::cout << "  The mortgage plan finishes with " << difference
                  << " RUB more net worth.\n";
    }
    else if (difference < 0)
    {
        std::cout << "  The savings plan finishes with "
                  << -difference << " RUB more net worth.\n";
    }
    else
    {
        std::cout << "  Both plans finish with the same net worth.\n";
    }

    std::cout << "  Net worth = cash + deposit + apartment value - all debt.\n";
    std::cout << "  Both plans use the same starting budget and illness bills.\n";
    std::cout << "  Each purchase leaves two months of the current "
                 "budget in reserve.\n";
    std::cout << "  The mortgage rate is "
              << ivan_mortgage_annual_rate * 100 << "% for "
              << ivan_mortgage_duration_months / 12 << " years.\n";
    std::cout << "  Apartment price grows by "
              << ivan_apartment_price_growth * 100 << "% a year in this model.\n";
    if (!ivan_owns_apartment(savings_housing))
    {
        RUB target = ivan_apartment_price(last_month.year);
        RUB shortfall = target + ivan_purchase_fees(target)
                      - ivan_money_available_for_purchase(savings_person);
        std::cout << "  The savings plan is still renting. The remaining"
                  << " cash needed for purchase is "
                  << std::max<RUB>(0, shortfall)
                  << " RUB, keeping the reserve.\n";
    }
}

void alice_gym()
{
    const double annual_inflation = 0.05;
    const int years_passed = year - 2026;

    alice.gym_pass_cost = static_cast<RUB>(
        18'000 * std::pow(1.0 + annual_inflation, years_passed));

    alice.gym_exp = 0;

    if (month == 9 && !alice.saving_mode)
    {
        alice.gym_exp = alice.gym_pass_cost;
    }
}

void alice_healthy_food()
{
    const double annual_inflation = 0.05;
    const int years_passed = year - 2026;
    const double inflation_factor =
        std::pow(1.0 + annual_inflation, years_passed);

    static const double vegetable_season[12] =
        {1.20, 1.18, 1.12, 1.05, 0.95, 0.85,
         0.80, 0.78, 0.85, 0.95, 1.05, 1.15};

    static const double fruit_season[12] =
        {1.15, 1.12, 1.08, 1.02, 0.92, 0.80,
         0.75, 0.72, 0.82, 0.95, 1.08, 1.12};

    static const double dairy_season[12] =
        {1.05, 1.05, 1.03, 1.00, 0.98, 0.97,
         0.97, 0.97, 0.98, 1.00, 1.03, 1.05};

    const int m = month - 1;

    alice.protein_food_exp = static_cast<RUB>(
        6'000 * inflation_factor);

    alice.grains_food_exp = static_cast<RUB>(
        3'000 * inflation_factor);

    alice.vegetables_food_exp = static_cast<RUB>(
        4'000 * inflation_factor * vegetable_season[m]);

    alice.fruits_food_exp = static_cast<RUB>(
        3'000 * inflation_factor * fruit_season[m]);

    alice.dairy_food_exp = static_cast<RUB>(
        3'000 * inflation_factor * dairy_season[m]);

    alice.healthy_fats_exp = static_cast<RUB>(
        1'500 * inflation_factor);

    alice.other_food_exp = static_cast<RUB>(
        1'500 * inflation_factor);

    alice.food_exp =
        alice.protein_food_exp +
        alice.grains_food_exp +
        alice.vegetables_food_exp +
        alice.fruits_food_exp +
        alice.dairy_food_exp +
        alice.healthy_fats_exp +
        alice.other_food_exp;
}

void alice_print_month(RUB alice_monthly_expenses)
{
    std::cout << "Alice:\n";
    std::cout << "  Job1 salary: "
              << (alice.job1.active ? alice.job1.salary : 0)
              << " RUB\n";
    std::cout << "  Job2 salary: "
              << (alice.job2.active ? alice.job2.salary : 0)
              << " RUB\n";
    std::cout << "  Cash: " << alice.cash << " RUB\n";
    std::cout << "  Bank deposit: " << alice.deposit << " RUB\n";
    std::cout << "  Debt balance: "
              << alice.debt_balance << " RUB\n";
    std::cout << "  Food expenses: " << alice.food_exp << " RUB\n";
    std::cout << "  Utilities: " << alice.utilities_exp << " RUB\n";
    std::cout << "  Rent: " << alice.rent_exp << " RUB\n";
    std::cout << "  Transport: " << alice.transport_exp << " RUB\n";
    std::cout << "  Gasoline: " << alice.gasoline_exp << " RUB\n";
    std::cout << "  Pet expenses: " << alice.petexp << " RUB\n";
    std::cout << "  Car loan payment: "
              << alice.car_loan_payment << " RUB\n";
    std::cout << "  Car loan balance: "
              << alice.car_loan_balance << " RUB\n";
    std::cout << "  Gym expense: "
              << alice.gym_exp << " RUB\n";
    std::cout << "  Total monthly expenses: "
              << alice_monthly_expenses << " RUB\n";
    std::cout << "  Saving mode: "
              << (alice.saving_mode ? "ON" : "off") << "\n";
}

void alice_update_yearly_budget()
{
    alice_jobs();
    alice_pet();
    alice_transport();
    alice_gasoline();
    alice_utilities();
    alice_rent();
}

void ivan_update_yearly_budget(Person& person, const Ivan_housing& housing)
{
    ivan_jobs(person);
    ivan_pet(person);
    ivan_transport(person);
    ivan_food(person);
    ivan_utilities(person);
    ivan_rent(person, housing);
}

RUB ivan_receive_monthly_income(Person& person, Ivan_budget& budget)
{
    RUB primary_salary = person.job1.active ? person.job1.salary : 0;
    RUB second_salary = person.job2.active ? person.job2.salary : 0;
    RUB salary = primary_salary + second_salary;
    budget.total.primary_salary += primary_salary;
    budget.total.second_salary += second_salary;

    person.cash += salary;
    person.yearly_salary += salary;

    RUB tax_paid_before = person.taxes_paid;
    ivan_tax(person);
    RUB tax_withheld = person.taxes_paid - tax_paid_before;
    budget.total.salary_tax += tax_withheld;

    RUB deposit_before = person.deposit;
    ivan_deposit(person);
    budget.total.net_deposit_interest += person.deposit - deposit_before;

    return salary - tax_withheld;
}

void ivan_finish_month(Person& person, Ivan_housing& housing,
                       Ivan_budget& budget, const char* plan,
                       RUB illness_bill)
{
    if (person.job2.active)
    {
        housing.months_with_second_job++;
    }

    RUB base_expenses = base_monthly_expenses(person);
    RUB expenses = actual_monthly_expenses(person);
    pay_monthly_expenses(person, expenses);
    update_extra_job(person, base_expenses);
    RUB debt_interest = handle_debt(person);

    RUB mortgage_prepayment = save_or_prepay_loans(person, base_expenses);
    ivan_record_housing_month(person, housing, mortgage_prepayment);

    RUB other_expenses = expenses - ivan_monthly_housing_bill(person);
    ivan_record_month_end(
        budget, person, other_expenses, illness_bill, debt_interest);

    ivan_print_month(person, housing, plan, expenses, mortgage_prepayment);
}

void simulation()
{
    year = 2026;
    month = 9;
    rng.seed(42);

    alice = Person{};
    alice.cash = 300'000;
    alice.deposit = 500'000;

    ivan = Person{};
    ivan.cash = 100'000;
    ivan.deposit = 200'000;

    Person ivan_savings = ivan;
    Ivan_housing mortgage_housing;
    Ivan_housing savings_housing;
    Ivan_budget mortgage_budget = ivan_start_budget(ivan);
    Ivan_budget savings_budget = ivan_start_budget(ivan_savings);
    const char* mortgage_plan = "mortgage plan";
    const char* savings_plan = "savings plan";

    alice_update_yearly_budget();
    ivan_update_yearly_budget(ivan, mortgage_housing);
    ivan_update_yearly_budget(ivan_savings, savings_housing);

    const int planned_end_year = 2044;
    const int planned_end_month = 9;
    const int planned_end = planned_end_year * 12 + planned_end_month;
    int months_simulated = 0;
    Calendar_month last_month;

    while (year * 12 + month < planned_end || ivan.mortgage_balance > 0)
    {
        if (month == 1)
        {
            alice_tax_refund();
            ivan_record_tax_refund(ivan, mortgage_budget);
            ivan_record_tax_refund(ivan_savings, savings_budget);

            alice_update_yearly_budget();
            ivan_update_yearly_budget(ivan, mortgage_housing);
            ivan_update_yearly_budget(ivan_savings, savings_housing);
        }
        std::cout << "\nYear: " << year
                  << ", Month: " << month << '\n';

        if (year == 2027 && month == 1)
        {
            alice_start_car_loan();
        }

        ivan_start_mortgage(mortgage_housing);
        ivan_buy_with_savings(ivan_savings, savings_housing);

        RUB alice_pay = alice.total_salary();
        alice.cash += alice_pay;
        alice.yearly_salary += alice_pay;
        alice_tax();
        alice_deposit();
        alice_pay_car_loan();
        alice_healthy_food();
        alice_gym();
        alice_gasoline();

        RUB mortgage_take_home_pay =
            ivan_receive_monthly_income(ivan, mortgage_budget);
        ivan_rent(ivan, mortgage_housing);
        ivan_owner_expenses(ivan, mortgage_housing);
        ivan_calculate_mortgage_costs(mortgage_housing);
        ivan_record_housing_burden(
            mortgage_budget, mortgage_take_home_pay, ivan_monthly_housing_bill(ivan));

        RUB savings_take_home_pay =
            ivan_receive_monthly_income(ivan_savings, savings_budget);
        ivan_rent(ivan_savings, savings_housing);
        ivan_owner_expenses(ivan_savings, savings_housing);
        ivan_record_housing_burden(
            savings_budget, savings_take_home_pay,
            ivan_monthly_housing_bill(ivan_savings));

        RUB alice_base = base_monthly_expenses(alice);
        update_saving_mode(alice, alice_base);
        update_saving_mode(ivan, base_monthly_expenses(ivan));
        update_saving_mode(ivan_savings, base_monthly_expenses(ivan_savings));

        RUB ivan_illness_bill = apply_sudden_events(ivan_savings);

        RUB alice_monthly_expenses = actual_monthly_expenses(alice);
        pay_monthly_expenses(alice, alice_monthly_expenses);
        update_extra_job(alice, alice_base);
        handle_debt(alice);
        save_or_prepay_loans(alice, alice_base);
        alice_print_month(alice_monthly_expenses);

        ivan_finish_month(ivan, mortgage_housing, mortgage_budget,
                          mortgage_plan, ivan_illness_bill);
        ivan_finish_month(ivan_savings, savings_housing, savings_budget,
                          savings_plan, ivan_illness_bill);

        months_simulated++;
        last_month = {year, month};
        bool final_month = (year * 12 + month + 1 >= planned_end)
                        && ivan.mortgage_balance == 0;
        if (month == 12 || final_month)
        {
            std::cout << "\nIvan's year-to-date totals through ";
            print_calendar_month(last_month);
            std::cout << " (RUB)\n";
            ivan_print_annual_summary(
                ivan, mortgage_housing, mortgage_budget, mortgage_plan);
            ivan_print_annual_summary(
                ivan_savings, savings_housing, savings_budget, savings_plan);
        }

        month++;
        if (month > 12)
        {
            month=1;
            year++;
        }
    }

    alice_print();
    ivan_print(ivan, mortgage_housing, mortgage_budget,
               mortgage_plan, months_simulated);
    ivan_print(ivan_savings, savings_housing, savings_budget,
               savings_plan, months_simulated);
    ivan_print_housing_comparison(
        ivan, mortgage_housing, ivan_savings, savings_housing, last_month);
}

int main()
{
    simulation();
}
