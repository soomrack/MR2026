#include <iostream>
#include <cstdint>
#include <cmath>
#include <array>
#include <algorithm>
#include <fstream>
#include <stdexcept>
#include <iomanip>
#include <limits>
#include <string_view>

//  ТИПЫ И КОНСТАНТЫ

using rub = std::int64_t;

namespace period // период моделирования
{
    constexpr int start_year = 2026;
    constexpr int start_month = 9;
    constexpr int end_year = 2036;
    constexpr int end_month = 9;
}

namespace rate // коэффициенты инфляции
{
    constexpr double salary = 0.08;
    constexpr double salary2 = 0.06;
    constexpr double deposit = 0.08;
    constexpr double mortgage = 0.12;
    constexpr double food = 0.09;
    constexpr double utilities = 0.07;
    constexpr double rent = 0.10;
    constexpr double transport = 0.08;
    constexpr double healthcare = 0.06;
    constexpr double education = 0.08;
    constexpr double entertainment = 0.07;
    constexpr double clothing = 0.06;
    constexpr double pets = 0.09;
    constexpr double car = 0.05;
    constexpr double other = 0.07;
}

namespace tax // налоговые параметры
{
    constexpr std::array<rub, 5> upper_limits{
        2'400'000, 5'000'000, 20'000'000, 50'000'000,
        std::numeric_limits<rub>::max()
    };
    constexpr std::array<int, 5> percentages{13, 15, 18, 20, 22};
}

namespace months // месяцы
{
    constexpr int in_year = 12;
}

//  СТРУКТУРЫ ДАННЫХ

struct person
{
    std::array<rub, 18> category_month{};
    std::array<rub, 18> category_total{};
    rub cash = 0;
    rub annual_tax_base = 0;
    rub annual_income_tax = 0;
    rub monthly_income_tax = 0;
    rub annual_eligible_cost = 0;
    rub pending_refund = 0;
    rub total_income_tax = 0;
    rub total_flat_tax = 0;
    rub total_deposit_tax = 0;
    rub annual_deposit_interest = 0;
    rub pending_deposit_tax = 0;
    rub overdraft = 0;
    int dog_birth = -1;
    int cat_birth = -1;
    int mortgage_start = -1;
    int mortgage_end = -1;
    rub mortgage_payment = 0;
    rub opening_liquid = 0;
    int deficit_months = 0;
    rub salary = 0;
    rub salary2 = 0;
    rub deposit = 0;
    rub mortgage_debt = 0;
    rub property_value = 0;
    rub car_value = 0;
    rub credit_debt = 0;

    rub monthly_income = 0;
    rub monthly_expense = 0;
    rub total_income = 0;
    rub total_expense = 0;
    rub total_tax_paid = 0;
    rub total_tax_refunded = 0;
    rub total_interest = 0;

    int age = 0;
    int experience_years = 0;
    int experience_years2 = 0;

    bool pays_rent = false;
    bool pays_mortgage = false;
    bool owns_property = false;
    bool owns_car = false;
    bool uses_public_transport = false;
    bool owns_dog = false;
    bool owns_cat = false;
    bool pays_health_insurance = false;
    bool pays_gym = false;
    bool pays_subscriptions = false;
    bool owns_deposit_account = false;
    bool owes_car_credit = false;
    bool receives_second_salary = false;
};

person alice;

//  ВСПОМОГАТЕЛЬНЫЕ ФУНКЦИИ

int months_elapsed(int year, int month) // прошедшие месяцы
{
    return (year - period::start_year) * months::in_year
         + (month - period::start_month);
}

rub inflated(rub base, double r, int year, int month) // учет инфляции
{
    const int m = months_elapsed(year, month);
    if (m <= 0)
    {
        return base;
    }
    const double years = m / 12.0;
    return static_cast<rub>(base * std::pow(1.0 + r, years));
}

void book_expense(const rub amount) // расходы
{
    if (amount < 0)
    {
        throw std::logic_error("Negative expense");
    }
    alice.cash -= amount;
    alice.monthly_expense += amount;
    alice.total_expense += amount;
}

void book_income(const rub amount) // доходы
{
    if (amount < 0)
    {
        throw std::logic_error("Negative income");
    }
    alice.cash += amount;
    alice.monthly_income += amount;
    alice.total_income += amount;
}

rub percent(const rub amount, const int rate) // проценты
{
    return (amount / 100) * rate + (amount % 100) * rate / 100;
}

rub bracket_base(const rub income, const std::size_t index) // налоговый диапазон дохода
{
    const rub lower = index == 0 ? 0 : tax::upper_limits[index - 1];
    return std::max<rub>(0, std::min(income, tax::upper_limits[index]) - lower);
}

rub progressive_tax(const rub income) // прогрессивный налог
{
    rub result = 0;
    for (std::size_t index = 0; index < tax::percentages.size(); ++index)
    {
        result += percent(bracket_base(income, index), tax::percentages[index]);
    }
    return result;
}

int marginal_rate(const rub income) // предельная ставка налога
{
    for (std::size_t index = 0; index < tax::upper_limits.size(); ++index)
    {
        if (income <= tax::upper_limits[index])
        {
            return tax::percentages[index];
        }
    }
    return tax::percentages.back();
}

void tax_year_begin(const int month) // начало налогового года
{
    if (month != 1)
    {
        return;
    }
    alice.annual_tax_base = 0;
    alice.annual_income_tax = 0;
    alice.annual_eligible_cost = 0;
    alice.annual_deposit_interest = 0;
}

void tax_year_close() // конец налогового года
{
    const rub deduction = std::min({alice.annual_eligible_cost,
                                    alice.annual_tax_base, rub{150'000}});
    alice.pending_refund = alice.annual_income_tax -
                           progressive_tax(alice.annual_tax_base - deduction);
    const rub bank_base = std::max<rub>(0, alice.annual_deposit_interest - 160'000);
    alice.pending_deposit_tax = percent(std::min<rub>(bank_base, 2'400'000), 13)
                              + percent(std::max<rub>(0, bank_base - 2'400'000), 15);
}

//  ИНИЦИАЛИЗАЦИЯ

void alice_init() // инициализация человека
{
    alice.cash = 30'000;
    alice.salary = 30'000;
    alice.age = 20;
    alice.pays_rent = true;
    alice.uses_public_transport = true;
}

void alice_monthly_reset() // сброс ежемесячных показателей
{
    alice.monthly_income = 0;
    alice.monthly_expense = 0;
}

//  ДОХОДЫ: ОСНОВНАЯ РАБОТА

void alice_salary(const int year, const int month) // зарплата с основной работы
{
    if (year == 2027 && month == 1)
    {
        alice.salary = 60'000;
    }
    if (year == 2028 && month == 6)
    {
        alice.salary = 80'000;
    }
    if (year == 2029 && month == 3)
    {
        alice.salary = 120'000;
    }
    if (year == 2030 && month == 9)
    {
        alice.salary = 130'000;
    }
    if (year == 2031 && month == 1)
    {
        alice.salary = 140'000;
    }
    if (year == 2032 && month == 6)
    {
        alice.salary = 150'000;
    }
    if (year == 2033 && month == 3)
    {
        alice.salary = 160'000;
    }
    if (year == 2034 && month == 9)
    {
        alice.salary = 170'000;
    }
    if (year == 2035 && month == 1)
    {
        alice.salary = 180'000;
    }
    if (year == 2036 && month == 6)
    {
        alice.salary = 190'000;
    }

    const rub actual = inflated(alice.salary, rate::salary, year, month);
    book_income(actual);
}

void alice_bonus(const int year, const int month) // дополнительные выплаты с основной работы
{
    if (month == 12)
    {
        const rub bonus = alice.salary / 5;
        book_income(bonus);
    }

    if (year == 2028 && month == 7)
    {
        const rub vacation_bonus = 30'000;
        book_income(vacation_bonus);
    }

    if (year == 2030 && month == 1)
    {
        const rub annual_bonus = 50'000;
        book_income(annual_bonus);
    }
}

void alice_taxes(const int year, const int month) // обложение налогом основной зарплаты
{
    (void)year;
    (void)month;
    alice.annual_tax_base += alice.monthly_income;
    const rub due = progressive_tax(alice.annual_tax_base);
    const rub payment = due - alice.annual_income_tax;
    alice.annual_income_tax = due;
    alice.monthly_income_tax = payment;
    alice.total_income_tax += payment;
    alice.total_tax_paid += payment;
    alice.total_flat_tax += percent(alice.annual_tax_base, 13)
                          - percent(alice.annual_tax_base - alice.monthly_income, 13);
    book_expense(payment);
}

void alice_promotion(const int year, const int month) // трудовой стаж с основной работы
{
    if (month == 1 && year >= 2027)
    {
        alice.experience_years += 1;
    }
}

//  ДОХОДЫ: ВТОРАЯ РАБОТА

void alice_salary2(const int year, const int month) // зарплата со второй работы
{
    if (year == 2027 && month == 3)
    {
        alice.receives_second_salary = true;
        alice.salary2 = 20'000;
    }

    if (!alice.receives_second_salary)
    {
        return;
    }

    if (year == 2028 && month == 9)
    {

        alice.salary2 = 40'000;

    }
    if (year == 2029 && month == 6)
    {
        alice.salary2 = 70'000;
    }
    if (year == 2030 && month == 6)
    {
        alice.salary2 = 90'000;
    }
    if (year == 2031 && month == 6)
    {
        alice.salary2 = 100'000;
    }
    if (year == 2032 && month == 6)
    {
        alice.salary2 = 110'000;
    }
    if (year == 2033 && month == 6)
    {
        alice.salary2 = 120'000;
    }
    if (year == 2034 && month == 6)
    {
        alice.salary2 = 130'000;
    }
    if (year == 2035 && month == 6)
    {
        alice.salary2 = 140'000;
    }

    const rub actual = inflated(alice.salary2, rate::salary2, year, month);
    book_income(actual);
}

void alice_bonus2(const int year, const int month) // дополнительные выплаты со второй работы
{
    (void)year;
    if (alice.receives_second_salary && month == 12)
    {
        const rub bonus = alice.salary2 / 4;
        book_income(bonus);
    }
}

void alice_taxes2(const int year, const int month) // обложение налогом второй зарплаты (она уже учтена alice_taxes, функция оставлена для единообразия)
{
    (void)year;
    (void)month;
}

void alice_promotion2(const int year, const int month) // трудовой стаж со второй работы
{
    if (alice.receives_second_salary && month == 3 && year >= 2028)
    {
        alice.experience_years2 += 1;
    }
}

//  НАЛОГОВЫЙ ВЫЧЕТ И НАЛОГ НА ДЕПОЗИТ

void alice_tax_refund(const int year, const int month) // вычет
{
    (void)year;
    if (month == 4)
    {
        book_income(alice.pending_refund);
        alice.total_tax_refunded += alice.pending_refund;
        alice.pending_refund = 0;
    }
}
void alice_tax_deposit(const int year, const int month) // депозит
{   
    (void)year;
    if (month == 12)
    {
        book_expense(alice.pending_deposit_tax);
        alice.total_tax_paid += alice.pending_deposit_tax;
        alice.total_deposit_tax += alice.pending_deposit_tax;
        alice.pending_deposit_tax = 0;
    }
}
//  ЖИЛЬЁ: АРЕНДА

void alice_rent(const int year, const int month) 
{
    if (!alice.pays_rent)
    {
        return;
    }
    const rub rent = inflated(30'000, rate::rent, year, month);
    book_expense(rent);
}

//  ЖИЛЬЁ: КОММУНАЛКА

void alice_home_bills_electricity(const int year, const int month) // электричество
{
    rub base = 1'500;
    if (month == 1 || month == 2 || month == 12)
    {
        base = 2'200;
    }
    if (month == 7 || month == 8)
    {
        base = 1'800;
    }

    const rub electricity = inflated(base, rate::utilities, year, month);
    book_expense(electricity);
}

void alice_home_bills_water(const int year, const int month) // вода
{
    const rub water = inflated(800, rate::utilities, year, month);
    book_expense(water);
}

void alice_home_bills_gas(const int year, const int month) // газ
{
    const rub gas = inflated(600, rate::utilities, year, month);
    book_expense(gas);
}

void alice_home_bills_internet(const int year, const int month) // интернет
{
    const rub internet = inflated(700, rate::utilities, year, month);
    book_expense(internet);
}

void alice_home_bills_heating(const int year, const int month) // отопление
{
    rub base = 1'200;
    if (month == 1 || month == 2 || month == 12)
    {
        base = 2'500;
    }

    const rub heating = inflated(base, rate::utilities, year, month);
    book_expense(heating);
}

void alice_home_bills_garbage(const int year, const int month) // мусор
{
    const rub garbage = inflated(300, rate::utilities, year, month);
    book_expense(garbage);
}

void alice_home_bills_landline(const int year, const int month) // стационарный телефон
{
    const rub landline = inflated(400, rate::utilities, year, month);
    book_expense(landline);
}

void alice_home_bills_total(const int year, const int month) // учет всех коммунальных услуг
{
    alice_home_bills_electricity(year, month);
    alice_home_bills_water(year, month);
    alice_home_bills_gas(year, month);
    alice_home_bills_internet(year, month);
    alice_home_bills_heating(year, month);
    alice_home_bills_garbage(year, month);
    alice_home_bills_landline(year, month);
}

//  ЕДА

void alice_food_groceries(const int year, const int month) // бакалея
{
    const rub groceries = inflated(10'000, rate::food, year, month);
    book_expense(groceries);
}

void alice_food_restaurants(const int year, const int month) // ресторан
{
    rub base = 5'000;
    if (month == 12)
    {
        base = 10'000;
    }
    if (month == 1)
    {
        base = 3'000;
    }

    const rub restaurants = inflated(base, rate::food, year, month);
    book_expense(restaurants);
}

void alice_food_coffee(const int year, const int month) // кофе
{
    const rub coffee = inflated(2'000, rate::food, year, month);
    book_expense(coffee);
}

void alice_food_delivery(const int year, const int month) // доставка еды
{
    const rub delivery = inflated(1'500, rate::food, year, month);
    book_expense(delivery);
}

void alice_food_lunch_work(const int year, const int month) // обед на работе
{
    const rub lunch = inflated(4'000, rate::food, year, month);
    book_expense(lunch);
}

void alice_food_snacks(const int year, const int month) // перекусы
{
    const rub snacks = inflated(800, rate::food, year, month);
    book_expense(snacks);
}

void alice_food_total(const int year, const int month) // учет всей еды
{
    alice_food_groceries(year, month);
    alice_food_restaurants(year, month);
    alice_food_coffee(year, month);
    alice_food_delivery(year, month);
    alice_food_lunch_work(year, month);
    alice_food_snacks(year, month);
}

//  ТРАНСПОРТ (ОБЩЕСТВЕННЫЙ)

void alice_transport_metro(const int year, const int month) // метро
{
    const rub metro = inflated(1'500, rate::transport, year, month);
    book_expense(metro);
}

void alice_transport_taxi(const int year, const int month) // такси
{
    rub base = 3'000;
    if (month == 12)
    {
        base = 5'000;
    }

    const rub taxi = inflated(base, rate::transport, year, month);
    book_expense(taxi);
}

void alice_transport_bus(const int year, const int month) // автобус
{
    const rub bus = inflated(600, rate::transport, year, month);
    book_expense(bus);
}

void alice_transport_scooter(const int year, const int month) // самокат
{
    const rub scooter = inflated(1'200, rate::transport, year, month);
    book_expense(scooter);
}

void alice_transport_public(const int year, const int month) // учет всего общественного транспорта
{
    if (!alice.uses_public_transport)
    {
        return;
    }
    alice_transport_metro(year, month);
    alice_transport_taxi(year, month);
    alice_transport_bus(year, month);
    alice_transport_scooter(year, month);
}

void alice_transport_total(const int year, const int month) // общие расходы на транспорт
{
    alice_transport_public(year, month);
}

//  АВТОМОБИЛЬ

void alice_car_buy(const int year, const int month) // покупка автомобиля
{
    if (alice.owns_car || year < 2028 || year > 2036)
    {
        return;
    }

    const rub car_price = inflated(800'000, rate::car, year, month);
    const rub down_payment = 300'000;

    if (alice.cash < down_payment)
    {
        return;
    }

    book_expense(down_payment);
    alice.car_value = car_price;
    alice.credit_debt += car_price - down_payment;
    alice.owns_car = true;
    alice.uses_public_transport = false;
    alice.owes_car_credit = true;

}

void alice_car_fuel(const int year, const int month) // топливо
{
    if (!alice.owns_car)
    {
        return;
    }
    rub base = 6'000;
    if (month == 7 || month == 8)
    {
        base = 8'000;
    }

    const rub fuel = inflated(base, rate::car, year, month);
    book_expense(fuel);
}

void alice_car_insurance(const int year, const int month) // страховка автомобиля
{
    if (!(alice.owns_car && month == 1))
    {
        return;
    }
    const rub insurance = inflated(12'000, rate::car, year, month);
    book_expense(insurance);
}

void alice_car_repair(const int year, const int month) // ремонт автомобиля
{
    if (!alice.owns_car)
    {
        return;
    }
    rub repair = 0;
    if (year == 2029 && month == 4)
    {
        repair = 25'000;
    }
    if (year == 2030 && month == 8)
    {
        repair = 40'000;
    }

    if (repair > 0)
    {
        book_expense(repair);
    }
}

void alice_car_tax(const int year, const int month) // автомобильный налог
{
    if (!(alice.owns_car && month == 11))
    {
        return;
    }
    const rub car_tax = inflated(9'000, rate::car, year, month);
    book_expense(car_tax);
    alice.total_tax_paid += car_tax;
}

void alice_car_parking(const int year, const int month) // парковка
{
    if (!alice.owns_car)
    {
        return;
    }
    const rub parking = inflated(3'000, rate::car, year, month);
    book_expense(parking);
}

void alice_car_wash(const int year, const int month) // мойка автомобиля
{
    if (!alice.owns_car)
    {
        return;
    }
    const rub wash = inflated(1'500, rate::car, year, month);
    book_expense(wash);
}

void alice_car_tires(const int year, const int month) // замена шин
{
    if (!(alice.owns_car && (month == 4 || month == 10)))
    {
        return;
    }
    const rub tires = inflated(15'000, rate::car, year, month);
    book_expense(tires);
}

void alice_car_oil(const int year, const int month) // замена масла
{
    if (!(alice.owns_car && (month == 3 || month == 9)))
    {
        return;
    }
    const rub oil = inflated(6'000, rate::car, year, month);
    book_expense(oil);
}

void alice_car_inspection(const int year, const int month) // техосмотр автомобиля
{
    if (!(alice.owns_car && month == 6))
    {
        return;
    }
    const rub inspection = inflated(4'000, rate::car, year, month);
    book_expense(inspection);
}

void alice_car_total(const int year, const int month) // учет всех расходов на автомобиль
{
    alice_car_buy(year, month);
    alice_car_fuel(year, month);
    alice_car_insurance(year, month);
    alice_car_repair(year, month);
    alice_car_tax(year, month);
    alice_car_parking(year, month);
    alice_car_wash(year, month);
    alice_car_tires(year, month);
    alice_car_oil(year, month);
    alice_car_inspection(year, month);
}

//  АВТОКРЕДИТ

void alice_credit_payment(const int year, const int month)
{
    (void)year;
    (void)month;
    if (!(alice.owes_car_credit && alice.credit_debt > 0))
    {
        return;
    }

    rub payment = 25'000;
    if (alice.credit_debt < payment)
    {
        payment = alice.credit_debt;
    }

    alice.cash -= payment;
    alice.credit_debt -= payment;
    alice.monthly_expense += payment;
    alice.total_expense += payment;

    if (alice.credit_debt == 0)
    {
        alice.owes_car_credit = false;
    }
}

//  ИПОТЕКА

void alice_mortgage_buy(const int year, const int month) // покупка недвижимости
{
    if (alice.owns_property || (year == 2029 && month < 5))
    {
        return;
    }

    const rub property_price = inflated(5'000'000, rate::mortgage, year, month);
    const rub down_payment = 1'000'000;

    if (alice.cash + alice.deposit < down_payment + 100'000 || alice.overdraft > 0)
    {
        return;
    }
    if (alice.cash < down_payment)
    {
        const rub transfer = down_payment - alice.cash;
        alice.deposit -= transfer;
        alice.cash += transfer;
    }
    book_expense(down_payment);
    alice.property_value = property_price;
    alice.mortgage_debt = property_price - down_payment;
    alice.mortgage_start = months_elapsed(year, month);
    const double monthly_rate = rate::mortgage / 12.0;
    alice.mortgage_payment = static_cast<rub>(std::ceil(
        alice.mortgage_debt * monthly_rate / (1.0 - std::pow(1.0 + monthly_rate, -120))));
    alice.pays_rent = false;
    alice.pays_mortgage = true;
    alice.owns_property = true;

}

void alice_mortgage_payment(const int year, const int month) // ипотечный платеж
{
    if (!alice.pays_mortgage)
    {
        return;
    }
    const rub interest = static_cast<rub>(alice.mortgage_debt * rate::mortgage / 12.0);
    const rub payment = std::min(alice.mortgage_payment, alice.mortgage_debt + interest);
    book_expense(payment);
    alice.mortgage_debt -= payment - interest;
    if (alice.mortgage_debt == 0)
    {
        alice.pays_mortgage = false;
        alice.mortgage_end = months_elapsed(year, month);
    }
}

void alice_mortgage_interest(const int year, const int month) // ипотечные проценты
{
    (void)year;
    (void)month;
}

void alice_mortgage_insurance(const int year, const int month) // ипотечная страховка
{
    if (!(alice.pays_mortgage && month == 1))
    {
        return;
    }
    const rub insurance = inflated(20'000, rate::mortgage, year, month);
    book_expense(insurance);
}

void alice_mortgage_total(const int year, const int month) // вся ипотека
{
    alice_mortgage_buy(year, month);
    alice_mortgage_payment(year, month);
    alice_mortgage_interest(year, month);
    alice_mortgage_insurance(year, month);
    if (alice.owns_property && month == 11)
    {
        const rub property_tax = alice.property_value / 1000;
        book_expense(property_tax);
        alice.total_tax_paid += property_tax;
    }
}

//  СОБАКА

void alice_dog_buy(const int year, const int month) // покупка собаки
{
    if (alice.dog_birth >= 0 || year < 2027 || year > 2036)
    {
        return;
    }
    const rub dog_price = 30'000;
    if (alice.cash < dog_price)
    {
        return;
    }
    alice.cash -= dog_price;
    alice.owns_dog = true;
    alice.dog_birth = months_elapsed(year, month);
    alice.monthly_expense += dog_price;
    alice.total_expense += dog_price;
}

void alice_dog_food(const int year, const int month) // еда для собаки
{
    if (!alice.owns_dog)
    {
        return;
    }
    const rub dog_food = inflated(4'000, rate::pets, year, month);
    book_expense(dog_food);
}

void alice_dog_vet(const int year, const int month) // ветеринарные услуги для собаки
{
    if (!alice.owns_dog)
    {
        return;
    }
    rub vet = 0;
    if (month == 4 || month == 10)
    {
        vet = 5'000;
    }
    if (year == 2029 && month == 6)
    {
        vet = 15'000;
    }

    if (vet > 0)
    {
        book_expense(vet);
    }
}

void alice_dog_toys(const int year, const int month) // игрушки для собаки
{
    if (!alice.owns_dog)
    {
        return;
    }
    const rub toys = inflated(1'000, rate::pets, year, month);
    book_expense(toys);
}

void alice_dog_grooming(const int year, const int month) // уход за собакой
{
    if (!alice.owns_dog)
    {
        return;
    }
    const rub grooming = inflated(2'500, rate::pets, year, month);
    book_expense(grooming);
}

void alice_dog_walking(const int year, const int month) // выгул собаки
{
    if (!alice.owns_dog)
    {
        return;
    }
    const rub walking = inflated(3'000, rate::pets, year, month);
    book_expense(walking);
}

void alice_dog_total(const int year, const int month) // общие расходы на собаку
{
    if (alice.owns_dog && months_elapsed(year, month) - alice.dog_birth >= 144)
    {
        alice.owns_dog = false;
    }
    alice_dog_buy(year, month);
    alice_dog_food(year, month);
    alice_dog_vet(year, month);
    alice_dog_toys(year, month);
    alice_dog_grooming(year, month);
    alice_dog_walking(year, month);
}

//  КОШКА

void alice_cat_buy(const int year, const int month) // покупка кошки
{
    if (alice.cat_birth >= 0 || year < 2030 || year > 2036)
    {
        return;
    }
    const rub cat_price = 20'000;
    if (alice.cash < cat_price)
    {
        return;
    }
    alice.cash -= cat_price;
    alice.owns_cat = true;
    alice.cat_birth = months_elapsed(year, month);
    alice.monthly_expense += cat_price;
    alice.total_expense += cat_price;
}

void alice_cat_food(const int year, const int month) // еда для кошки
{
    if (!alice.owns_cat)
    {
        return;
    }
    const rub cat_food = inflated(3'000, rate::pets, year, month);
    book_expense(cat_food);
}

void alice_cat_litter(const int year, const int month) // лоток для кошки
{
    if (!alice.owns_cat)
    {
        return;
    }
    const rub litter = inflated(1'000, rate::pets, year, month);
    book_expense(litter);
}

void alice_cat_vet(const int year, const int month) // ветеринарные услуги для кошки
{
    (void)year;
    if (!alice.owns_cat)
    {
        return;
    }
    rub vet = 0;
    if (month == 5 || month == 11)
    {
        vet = 4'000;
    }
    if (vet > 0)
    {
        book_expense(vet);
    }
}

void alice_cat_toys(const int year, const int month) // игрушки для кошки
{
    if (!alice.owns_cat)
    {
        return;
    }
    const rub toys = inflated(500, rate::pets, year, month);
    book_expense(toys);
}

void alice_cat_total(const int year, const int month) // общие расходы на кошку
{
    if (alice.owns_cat && months_elapsed(year, month) - alice.cat_birth >= 180)
    {
        alice.owns_cat = false;
    }
    alice_cat_buy(year, month);
    alice_cat_food(year, month);
    alice_cat_litter(year, month);
    alice_cat_vet(year, month);
    alice_cat_toys(year, month);
}

//  ЗДОРОВЬЕ

void alice_health_insurance(const int year, const int month) //медицинская страховка
{
    if (year == 2027 && month == 1)
    {
        alice.pays_health_insurance = true;
    }
    if (!alice.pays_health_insurance)
    {
        return;
    }
    const rub insurance = inflated(5'000, rate::healthcare, year, month);
    book_expense(insurance);
        alice.annual_eligible_cost += insurance;
}

void alice_health_medicine(const int year, const int month) // лекарства
{
    rub base = 1'500;
    if (month == 1 || month == 2)
    {
        base = 3'000;
    }
    if (month == 10 || month == 11)
    {
        base = 2'500;
    }

    const rub medicine = inflated(base, rate::healthcare, year, month);
    book_expense(medicine);
}

void alice_health_gym(const int year, const int month) // спортзал
{
    if (year == 2028 && month == 1)
    {
        alice.pays_gym = true;
    }
    if (!alice.pays_gym)
    {
        return;
    }
    const rub gym = inflated(3'000, rate::healthcare, year, month);
    book_expense(gym);
}

void alice_health_dentist(const int year, const int month) // стоматолог
{
    rub dentist = 0;
    if (month == 5)
    {
        dentist = 8'000;
    }
    if (year == 2029 && month == 9)
    {
        dentist = 20'000;
    }

    if (dentist > 0)
    {
        book_expense(dentist);
        alice.annual_eligible_cost += dentist;
    }
}

void alice_health_doctor(const int year, const int month) // врач
{
    (void)year;
    rub doctor = 0;
    if (month == 3 || month == 9)
    {
        doctor = 4'000;
    }
    if (doctor > 0)
    {
        book_expense(doctor);
        alice.annual_eligible_cost += doctor;
    }
}

void alice_health_vitamins(const int year, const int month) // витамины
{
    const rub vitamins = inflated(1'500, rate::healthcare, year, month);
    book_expense(vitamins);
}

void alice_health_therapy(const int year, const int month) // терапия
{
    const rub therapy = inflated(6'000, rate::healthcare, year, month);
    book_expense(therapy);
}

void alice_health_total(const int year, const int month) // общее здоровье
{
    alice_health_insurance(year, month);
    alice_health_medicine(year, month);
    alice_health_gym(year, month);
    alice_health_dentist(year, month);
    alice_health_doctor(year, month);
    alice_health_vitamins(year, month);
    alice_health_therapy(year, month);
}

//  ОБРАЗОВАНИЕ

void alice_education_courses(const int year, const int month) // курсы
{
    rub courses = 0;
    if (year == 2027 && month == 2)
    {
        courses = 15'000;
    }
    if (year == 2028 && month == 9)
    {
        courses = 25'000;
    }
    if (year == 2030 && month == 3)
    {
        courses = 35'000;
    }

    if (courses > 0)
    {
        book_expense(courses);
        alice.annual_eligible_cost += courses;
    }
}

void alice_education_books(const int year, const int month) // книги
{
    rub base = 1'000;
    if (month == 9)
    {
        base = 3'000;
    }

    const rub books = inflated(base, rate::education, year, month);
    book_expense(books);
}

void alice_education_conference(const int year, const int month) // конференции
{
    if (!(year == 2029 && month == 11))
    {
        return;
    }
    const rub conference = 25'000;
    book_expense(conference);
}

void alice_education_total(const int year, const int month) // все образование
{
    alice_education_courses(year, month);
    alice_education_books(year, month);
    alice_education_conference(year, month);
}

//  РАЗВЛЕЧЕНИЯ

void alice_entertainment_movies(const int year, const int month) // кино
{
    rub base = 1'500;
    if (month == 12)
    {
        base = 3'000;
    }

    const rub movies = inflated(base, rate::entertainment, year, month);
    book_expense(movies);
}

void alice_entertainment_netflix(const int year, const int month) // Netflix
{
    if (year == 2026 && month == 10)
    {
        alice.pays_subscriptions = true;
    }
    if (!alice.pays_subscriptions)
    {
        return;
    }
    const rub netflix = inflated(1'200, rate::entertainment, year, month);
    book_expense(netflix);
}

void alice_entertainment_spotify(const int year, const int month) // Spotify
{
    if (!alice.pays_subscriptions)
    {
        return;
    }
    const rub spotify = inflated(400, rate::entertainment, year, month);
    book_expense(spotify);
}

void alice_entertainment_cloud(const int year, const int month) // облачное хранилище
{
    if (!alice.pays_subscriptions)
    {
        return;
    }
    const rub cloud = inflated(300, rate::entertainment, year, month);
    book_expense(cloud);
}

void alice_entertainment_concerts(const int year, const int month) // концерты
{
    rub concert = 0;
    if (year == 2027 && month == 6)
    {
        concert = 8'000;
    }
    if (year == 2029 && month == 8)
    {
        concert = 12'000;
    }
    if (concert > 0)
    {
        book_expense(concert);
    }
}

void alice_entertainment_games(const int year, const int month) // игры
{
    const rub games = inflated(2'000, rate::entertainment, year, month);
    book_expense(games);
}

void alice_entertainment_theater(const int year, const int month) // театр
{
    const rub theater = inflated(3'000, rate::entertainment, year, month);
    book_expense(theater);
}

void alice_entertainment_total(const int year, const int month) // все развлечения
{
    alice_entertainment_movies(year, month);
    alice_entertainment_netflix(year, month);
    alice_entertainment_spotify(year, month);
    alice_entertainment_cloud(year, month);
    alice_entertainment_concerts(year, month);
    alice_entertainment_games(year, month);
    alice_entertainment_theater(year, month);
}

//  ОДЕЖДА И ЛИЧНЫЕ РАСХОДЫ

void alice_clothes(const int year, const int month) // одежда
{
    rub base = 5'000;
    if (month == 3 || month == 9)
    {
        base = 12'000;
    }
    if (month == 12)
    {
        base = 15'000;
    }

    const rub clothes = inflated(base, rate::clothing, year, month);
    book_expense(clothes);
}

void alice_shoes(const int year, const int month) // обувь
{
    const rub shoes = inflated(3'000, rate::clothing, year, month);
    book_expense(shoes);
}

void alice_cosmetics(const int year, const int month) // косметика
{
    const rub cosmetics = inflated(3'000, rate::clothing, year, month);
    book_expense(cosmetics);
}

void alice_accessories(const int year, const int month) // аксессуары
{
    const rub accessories = inflated(1'000, rate::clothing, year, month);
    book_expense(accessories);
}

void alice_laundry(const int year, const int month) // химчистка
{
    const rub laundry = inflated(800, rate::clothing, year, month);
    book_expense(laundry);
}

void alice_clothes_total(const int year, const int month) // вся одежда
{
    alice_clothes(year, month);
    alice_shoes(year, month);
    alice_cosmetics(year, month);
    alice_accessories(year, month);
    alice_laundry(year, month);
}

//  УХОД ЗА СОБОЙ

void alice_haircut(const int year, const int month) // стрижка
{
    const rub haircut = inflated(2'500, rate::other, year, month);
    book_expense(haircut);
}

void alice_manicure(const int year, const int month) // маникюр
{
    const rub manicure = inflated(2'000, rate::other, year, month);
    book_expense(manicure);
}

void alice_spa(const int year, const int month) // спа
{
    const rub spa = inflated(4'000, rate::other, year, month);
    book_expense(spa);
}

void alice_personal_care_total(const int year, const int month) // весь личный уход
{
    alice_haircut(year, month);
    alice_manicure(year, month);
    alice_spa(year, month);
}

//  СВЯЗЬ

void alice_phone(const int year, const int month)
{
    const rub phone = inflated(800, rate::other, year, month);
    book_expense(phone);

    if (year == 2028 && month == 11)
    {
        const rub new_phone = 50'000;
        book_expense(new_phone);
    }

    if (year == 2030 && month == 11)
    {
        const rub new_phone = 70'000;
        book_expense(new_phone);
    }
}

//  ПОДАРКИ И БЛАГОТВОРИТЕЛЬНОСТЬ

void alice_gifts(const int year, const int month) // подарки
{
    (void)year;
    rub gifts = 0;
    if (month == 12)
    {
        gifts = 10'000;
    }
    if (month == 3)
    {
        gifts = 5'000;
    }
    if (month == 2)
    {
        gifts = 3'000;
    }

    if (gifts > 0)
    {
        book_expense(gifts);
    }
}

void alice_charity(const int year, const int month) // благотворительность
{
    const rub charity = inflated(500, rate::other, year, month);
    book_expense(charity);
}

//  ПУТЕШЕСТВИЯ И ОТПУСК

void alice_travel(const int year, const int month) // путешествия
{
    rub travel = 0;
    if (year == 2027 && month == 7)
    {
        travel = 40'000;
    }
    if (year == 2028 && month == 7)
    {
        travel = 60'000;
    }
    if (year == 2029 && month == 7)
    {
        travel = 80'000;
    }
    if (year == 2030 && month == 7)
    {
        travel = 100'000;
    }

    if (year == 2031 && month == 7)
    {

        travel = 120'000;

    }
    if (year == 2032 && month == 7)
    {
        travel = 140'000;
    }
    if (year == 2033 && month == 7)
    {
        travel = 160'000;
    }
    if (year == 2034 && month == 7)
    {
        travel = 180'000;
    }
    if (year == 2035 && month == 7)
    {
        travel = 200'000;
    }

    if (travel > 0)
    {
        book_expense(travel);
    }
}

void alice_vacation(const int year, const int month) // отпуск
{
    (void)year;
    rub vacation = 0;
    if (month == 1)
    {
        vacation = 15'000;
    }
    if (month == 5)
    {
        vacation = 10'000;
    }

    if (vacation > 0)
    {
        book_expense(vacation);
    }
}

//  ВКЛАД И ИНВЕСТИЦИИ

void alice_deposit_open(const int year, const int month) // открытие вклада
{
    if (year == 2027 && month == 6 && alice.cash >= 100'000)
    {
        alice.cash -= 100'000;
        alice.deposit += 100'000;
        alice.owns_deposit_account = true;
    }
    if (year == 2029 && month == 6 && alice.cash >= 150'000)
    {
        alice.cash -= 150'000;
        alice.deposit += 150'000;
    }
    if (year == 2030 && month == 6 && alice.cash >= 200'000)
    {
        alice.cash -= 200'000;
        alice.deposit += 200'000;
    }
}

void alice_bank_income(const int year, const int month) // доход от вклада
{
    (void)year;
    (void)month;
    if (!(alice.owns_deposit_account && alice.deposit > 0))
    {
        return;
    }
    const rub interest =
        static_cast<rub>(alice.deposit * rate::deposit / 12.0);
    alice.deposit += interest;
    alice.monthly_income += interest;
    alice.total_income += interest;
    alice.total_interest += interest;
    alice.annual_deposit_interest += interest;
}

void alice_emergency_fund(const int year, const int month) // резерв
{
    (void)year;
    (void)month;
    if (alice.cash < 250'000)
    {
        return;
    }
    alice.cash -= 5'000;
    alice.deposit += 5'000;
    alice.owns_deposit_account = true;
}

void alice_investment(const int year, const int month) // инвестиции
{
    if (year >= 2029 && month == 3 && alice.cash >= 50'000)
    {
        alice.cash -= 50'000;
        alice.deposit += 50'000;
        alice.owns_deposit_account = true;
    }
}

//  ВОЗРАСТ

void alice_age_update(const int year, const int month)
{
    if (month == 9 && year > period::start_year)
    {
        alice.age += 1;
    }
}

//  ВЫВОД

void alice_print_monthly(const int year, const int month) // ежемесячная информация
{
    std::cout << "Year " << year
              << " Month " << month
              << ": income = " << alice.monthly_income
              << ", expense = " << alice.monthly_expense
              << ", cash = " << alice.cash
              << ", deposit = " << alice.deposit
              << '\n';
}

void alice_print_final() // итоговые данные
{
    std::cout << "Alice age = " << alice.age << '\n';
    std::cout << "Alice experience (job 1) = " << alice.experience_years << " years\n";
    std::cout << "Alice experience (job 2) = " << alice.experience_years2 << " years\n";
    std::cout << "Alice cash = " << alice.cash << '\n';
    std::cout << "Alice deposit = " << alice.deposit << '\n';
    std::cout << "Alice credit debt = " << alice.credit_debt << '\n';
    std::cout << "Alice mortgage debt = " << alice.mortgage_debt << '\n';
    std::cout << "Alice car value = " << alice.car_value << '\n';
    std::cout << "Alice property value = " << alice.property_value << '\n';
    std::cout << "Alice total income = " << alice.total_income << '\n';
    std::cout << "Alice total expense = " << alice.total_expense << '\n';
    std::cout << "Alice total tax paid = " << alice.total_tax_paid << '\n';
    std::cout << "Alice total tax refunded = " << alice.total_tax_refunded << '\n';
    std::cout << "Alice total interest = " << alice.total_interest << '\n';

    std::cout << std::boolalpha;
    std::cout << "Alice owns car = " << alice.owns_car << '\n';
    std::cout << "Alice uses public transport = " << alice.uses_public_transport << '\n';
    std::cout << "Alice owns dog = " << alice.owns_dog << '\n';
    std::cout << "Alice owns cat = " << alice.owns_cat << '\n';
    std::cout << "Alice owns deposit account = " << alice.owns_deposit_account << '\n';
    std::cout << "Alice owes car credit = " << alice.owes_car_credit << '\n';
    std::cout << "Alice pays mortgage = " << alice.pays_mortgage << '\n';
    std::cout << "Alice owns property = " << alice.owns_property << '\n';
    std::cout << "Alice pays rent = " << alice.pays_rent << '\n';
    std::cout << "Alice pays health insurance = " << alice.pays_health_insurance << '\n';
    std::cout << "Alice pays gym = " << alice.pays_gym << '\n';
    std::cout << "Alice pays subscriptions = " << alice.pays_subscriptions << '\n';
    std::cout << "Alice receives second salary = " << alice.receives_second_salary << '\n';
}

void alice_print_verdict() // итоговая оценка
{
    const rub net_worth = alice.cash
                        + alice.deposit
                        + alice.property_value
                        + alice.car_value
                        - alice.mortgage_debt
                        - alice.credit_debt
                        - alice.overdraft - alice.pending_deposit_tax + alice.pending_refund;

    std::cout << "\nVERDICT\n";
    std::cout << "Net worth = " << net_worth << '\n';

    if (net_worth < 0)
    {
        std::cout << "Life model: BAD\n";
    } else if (net_worth < 1'000'000)
    {
        std::cout << "Life model: NOT BAD\n";
    } else if (net_worth < 5'000'000)
    {
        std::cout << "Life model: GOOD\n";
    } else
    {
        std::cout << "Life model: PERFECT\n";
    }
}

void settle_cash() // покрытие задолженности
{
    if (alice.overdraft > 0)
    {
        const rub interest = percent(alice.overdraft, 2);
        book_expense(interest);
    }
    if (alice.cash < 0)
    {
        ++alice.deficit_months;
        const rub withdrawal = std::min(alice.deposit, -alice.cash);
        alice.deposit -= withdrawal;
        alice.cash += withdrawal;
    }
    if (alice.cash < 0)
    {
        alice.overdraft -= alice.cash;
        alice.cash = 0;
    }
    if (alice.overdraft > 0 && alice.cash > 0)
    {
        const rub payment = std::min(alice.cash, alice.overdraft);
        alice.cash -= payment;
        alice.overdraft -= payment;
    }
}

void verify_month() // проверка корректности расчетов
{
    const rub closing = alice.cash + alice.deposit - alice.overdraft;
    if (closing != alice.opening_liquid + alice.monthly_income - alice.monthly_expense)
    {
        throw std::logic_error("Cash flow reconciliation failed");
    }
    if (alice.annual_income_tax != progressive_tax(alice.annual_tax_base))
    {
        throw std::logic_error("Tax reconciliation failed");
    }
    if (alice.deposit < 0 || alice.mortgage_debt < 0 || alice.credit_debt < 0)
    {
        throw std::logic_error("Negative account balance");
    }
}

std::ofstream monthly_file;
std::ofstream annual_file;

void open_reports() // открытие файлов отчетов
{
    monthly_file.open("alice_monthly.csv");
    annual_file.open("alice_tax.csv");
    if (!monthly_file || !annual_file)
    {
        throw std::runtime_error("Cannot open report files");
    }
    monthly_file << "year,month,income,expense,cash,deposit,mortgage,car_credit,overdraft,tax_base,income_tax,annual_tax,marginal_rate\n";
    annual_file << "year,month,base,band13,band15,band18,band20,band22,tax,flat_tax,effective_rate,refund_due,deposit_tax_due\n";
}

void write_month(const int year, const int month) // запись данных
{
    monthly_file << year << ',' << month << ','
                 << alice.monthly_income << ',' << alice.monthly_expense << ','
                 << alice.cash << ',' << alice.deposit << ','
                 << alice.mortgage_debt << ',' << alice.credit_debt << ','
                 << alice.overdraft << ',' << alice.annual_tax_base << ','
                 << alice.monthly_income_tax << ',' << alice.annual_income_tax << ','
                 << marginal_rate(alice.annual_tax_base) << '\n';
    if (month == 12 || (alice.owns_property && !alice.pays_mortgage && months_elapsed(year, month) >= 119))
    {
        annual_file << year << ',' << month << ',' << alice.annual_tax_base;
        for (std::size_t index = 0; index < tax::percentages.size(); ++index)
        {
            annual_file << ',' << bracket_base(alice.annual_tax_base, index);
        }
        const double effective = alice.annual_tax_base == 0 ? 0.0 :
            100.0 * alice.annual_income_tax / alice.annual_tax_base;
        annual_file << ',' << alice.annual_income_tax << ','
                    << percent(alice.annual_tax_base, 13) << ','
                    << std::fixed << std::setprecision(4) << effective << ','
                    << alice.pending_refund << ',' << alice.pending_deposit_tax << '\n';
    }
    if (!monthly_file || !annual_file)
    {
        throw std::runtime_error("Report write failed");
    }
}

void require(const bool condition, const std::string_view message) // проверка условий
{
    if (!condition)
    {
        throw std::logic_error(std::string(message));
    }
}

void test_tax_boundaries() // проверка границ налоговых ставок
{
    require(progressive_tax(0) == 0, "zero tax");
    require(progressive_tax(2'400'000) == 312'000, "first threshold");
    require(progressive_tax(5'000'000) == 702'000, "second threshold");
    require(progressive_tax(20'000'000) == 3'402'000, "third threshold");
    require(progressive_tax(50'000'000) == 9'402'000, "fourth threshold");
    require(progressive_tax(60'000'000) == 11'602'000, "top band");
    require(progressive_tax(3'000'000) == 402'000, "mixed rates");
    for (std::size_t index = 0; index + 1 < tax::upper_limits.size(); ++index)
    {
        const rub limit = tax::upper_limits[index];
        require(progressive_tax(limit + 100) - progressive_tax(limit) == tax::percentages[index + 1],
                "rate above threshold");
        require(progressive_tax(limit) - progressive_tax(limit - 100) == tax::percentages[index],
                "rate below threshold");
    }
}

void test_monthly_withholding() // проверка ежемесячного удержания
{
    for (const rub monthly : {30'000, 200'000, 300'000, 500'000, 2'000'000, 5'000'000})
    {
        rub base = 0;
        rub paid = 0;
        for (int month = 1; month <= 12; ++month)
        {
            base += monthly;
            const rub due = progressive_tax(base);
            require(due >= paid, "nonnegative withholding");
            paid += due - paid;
        }
        require(paid == progressive_tax(monthly * 12), "annual reconciliation");
    }
}

void print_tax_summary() // итоговая налоговая статистика
{
    std::cout << "\nTAX SUMMARY\n"
              << "Progressive income tax: " << alice.total_income_tax << '\n'
              << "Flat 13% comparison: " << alice.total_flat_tax << '\n'
              << "Additional progressive tax: " << alice.total_income_tax - alice.total_flat_tax << '\n'
              << "Deposit tax: " << alice.total_deposit_tax << '\n'
              << "Refunds received: " << alice.total_tax_refunded << '\n'
              << "Mortgage duration (months): " << alice.mortgage_end - alice.mortgage_start + 1 << '\n'
              << "Cash deficit months: " << alice.deficit_months << '\n'
              << "Remaining overdraft: " << alice.overdraft << '\n';
}

using monthly_action = void (*)(int, int); // система категорий расходов

constexpr std::array<std::string_view, 18> category_names{
    "housing",
    "food",
    "transport",
    "car",
    "car_credit",
    "mortgage",
    "dog",
    "cat",
    "health",
    "education",
    "entertainment",
    "clothing",
    "personal_care",
    "phone",
    "gifts",
    "charity",
    "travel",
    "vacation",
};

void track_category(const std::size_t index, const monthly_action action, // учет расходов по категориям
                    const int year, const int month)
                    {
    const rub before = alice.monthly_expense;
    action(year, month);
    const rub change = alice.monthly_expense - before;
    alice.category_month.at(index) += change;
    alice.category_total.at(index) += change;
}

void print_category_summary() // структура расходов по категориям
{
    std::cout << "\nEXPENSE STRUCTURE\n";
    rub categorized = 0;
    for (std::size_t index = 0; index < category_names.size(); ++index)
    {
        const rub amount = alice.category_total[index];
        categorized += amount;
        const double share = alice.total_expense == 0 ? 0.0 :
            100.0 * amount / alice.total_expense;
        std::cout << std::setw(18) << category_names[index]
                  << std::setw(15) << amount
                  << std::setw(10) << std::fixed << std::setprecision(2)
                  << share << "%\n";
    }
    std::cout << "Taxes and financing outside categories: "
              << alice.total_expense - categorized << '\n';
}

void write_tax_sensitivity() // анализ чувствительности налоговой системы
{
    std::ofstream output("alice_tax_sensitivity.csv");
    if (!output)
    {
        throw std::runtime_error("Cannot open sensitivity report");
    }
    output << "annual_income,progressive_tax,flat_tax,net_income,effective_rate,marginal_rate\n";
    for (rub income = 0; income <= 60'000'000; income += 100'000)
    {
        const rub due = progressive_tax(income);
        const double effective = income == 0 ? 0.0 : 100.0 * due / income;
        output << income << ',' << due << ',' << percent(income, 13) << ','
               << income - due << ',' << effective << ',' << marginal_rate(income) << '\n';
    }
    if (!output)
    {
        throw std::runtime_error("Sensitivity report write failed");
    }
}

void test_tax_properties() // проверка свйоств налоговой системы
{
    rub previous = 0;
    for (rub income = 0; income <= 60'000'000; income += 10'000)
    {
        const rub due = progressive_tax(income);
        require(due >= previous, "tax must be monotone");
        require(due <= income, "tax cannot exceed income");
        require(due >= percent(income, 13), "progressive vs flat");
        rub allocated = 0;
        for (std::size_t index = 0; index < tax::percentages.size(); ++index)
        {
            allocated += bracket_base(income, index);
        }
        require(allocated == income, "all income allocated exactly once");
        previous = due;
    }
}

//  СИМУЛЯЦИЯ

void simulation()
{
    int year = period::start_year;
    int month = period::start_month;

    while (months_elapsed(year, month) < 120 || !alice.owns_property || alice.pays_mortgage)
    {
        if (year > 2070)
        {
            throw std::runtime_error("Mortgage not repaid by safety limit");
        }

        //Начальные параметры месяца
        alice_monthly_reset();
        alice.category_month.fill(0);
        tax_year_begin(month);
        alice.opening_liquid = alice.cash + alice.deposit - alice.overdraft;

        // Доходы
        alice_salary(year, month);
        alice_bonus(year, month);
        alice_promotion(year, month);

        alice_salary2(year, month);
        alice_bonus2(year, month);
        alice_taxes(year, month);
        alice_promotion2(year, month);

        alice_tax_refund(year, month);
        alice_tax_deposit(year, month);

        // Обязательные расходы
        track_category(0, alice_rent, year, month);
        track_category(0, alice_home_bills_total, year, month);

        // Еда
        track_category(1, alice_food_total, year, month);

        // Транспорт и машина
        track_category(2, alice_transport_total, year, month);
        track_category(3, alice_car_total, year, month);
        track_category(4, alice_credit_payment, year, month);

        // Ипотека
        track_category(5, alice_mortgage_total, year, month);

        // Питомцы
        track_category(6, alice_dog_total, year, month);
        track_category(7, alice_cat_total, year, month);

        // Здоровье и образование
        track_category(8, alice_health_total, year, month);
        track_category(9, alice_education_total, year, month);

        // Развлечения
        track_category(10, alice_entertainment_total, year, month);

        // Одежда, уход, связь, подарки
        track_category(11, alice_clothes_total, year, month);
        track_category(12, alice_personal_care_total, year, month);
        track_category(13, alice_phone, year, month);
        track_category(14, alice_gifts, year, month);
        track_category(15, alice_charity, year, month);

        // Путешествия
        track_category(16, alice_travel, year, month);
        track_category(17, alice_vacation, year, month);

        // Вклады и инвестиции
        alice_deposit_open(year, month);
        alice_bank_income(year, month);
        alice_emergency_fund(year, month);
        alice_investment(year, month);

        // Возраст
        alice_age_update(year, month);

        // Отчёт за месяц
        settle_cash();
        if (month == 12)
        {
            tax_year_close();
        }
        verify_month();
        write_month(year, month);
        alice_print_monthly(year, month);

        ++month;
        if (month == 13)
        {
            ++year;
            month = 1;
        }
    }
}

//  ТОЧКА ВХОДА

int main()
{
    test_tax_boundaries();
    test_monthly_withholding();
    test_tax_properties();
    write_tax_sensitivity();
    open_reports();
    alice_init();
    simulation();
    alice_print_final();
    alice_print_verdict();
    print_tax_summary();
    print_category_summary();
    return 0;
}
