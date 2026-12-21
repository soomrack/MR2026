#include <iostream>
#include <cstdlib>
#include <ctime>
#include <cstdio>
#include <cmath>
#include <vector>
#include <algorithm>

using namespace std;

using RUB = long long;

enum investment_strategy {
    fixed_deposit,
    stocks
};

enum food_type {
    healthy_food,
    unhealthy_food,
    neutral_food,
    good_food,
    very_good_food
};

enum random_event {
    no_event,
    bonus,
    equipment_breakdown,
    unexpected_expense,
    salary_raise,
    job_loss,
    health_improvement,
    health_problem
};

enum loan_purpose {
    vacation_loan,
    car_loan,
    renovation_loan,
    appliance_loan,
    emergency_loan
};

struct Loan {
    loan_purpose purpose;

    RUB balance;          // Остаток основного долга
    RUB monthly_payment;  // Плановый ежемесячный платёж
    RUB overdue_interest; // Неоплаченные проценты
    RUB overdue_principal;

    double annual_rate;
    int months_remaining;

    bool active;
};

struct Person {
    RUB cash;
    RUB salary;
    RUB savings;
    RUB rent_payment;
    RUB annual_earned = 0;
    RUB annual_income_tax = 0;
    RUB annual_deposit_interest = 0;
    RUB annual_stock_result = 0;
    RUB annual_social_expenses = 0;
    RUB home_deduction_remaining = 0;
    RUB mortgage_interest_remaining = 0;
    RUB mortgage_interest_recorded = 0;
    RUB total_income_tax = 0;
    RUB total_tax_refunds = 0;
    RUB total_passive_tax = 0;

    bool has_job;
    bool has_second_job;
    bool on_sick_leave;
    int sick_leave_months;
    int work_experience;

    int health;
    int education;

    investment_strategy strategy;
};

struct Family {
    bool married;
    int marriage_month;
    bool down_payment_help_received;
    int children;

    int relationship;

    RUB apartment_price;
    RUB rent_payment;

    RUB mortgage_balance;
    RUB mortgage_payment;
    RUB mortgage_overdue_interest;
    RUB mortgage_overdue_principal;

    bool mortgage_started;
    bool mortgage_paid;

    int pregnancy_months;

    int maternity_months;

    bool alice_maternity;
    bool bob_maternity;

    RUB child_expenses;
    int happiness;
    bool has_car;
    int car_category;
    int renovation_months_left;
    int last_vacation_attempt;
    int last_car_attempt;
    int last_renovation_attempt;
};

Person alice;
Person bob;
Family family;

vector<Loan> loans;

struct price_indices//индексация цен
{
    double food = 1.0;
    double rent = 1.0;
    double apartment = 1.0;
    double wages = 1.0;
    double general = 1.0;};

price_indices price_index;

RUB indexed_rub(RUB base_amount, double index)
{
    return std::llround(base_amount * index);
}

double cumulative_index(double annual_rate, int elapsed_months)
{
    return std::pow(1.0 + annual_rate, elapsed_months / 12.0);
}

RUB income_tax(RUB income)//ндфл
{
    const RUB limits[] = {2'400'000, 5'000'000, 20'000'000, 50'000'000};
    const int rates[] = {13, 15, 18, 20, 22};
    RUB previous = 0;
    RUB tax = 0;
    for (int i = 0; i < 5; ++i)
    {
        const RUB upper = i < 4 ? limits[i] : income;
        const RUB part = std::max<RUB>(0, std::min(income, upper) - previous);
        tax += part * rates[i] / 100;
        previous = upper;
        if (income <= upper)
        {
            break;
        }
    }
    return tax;
}

void receive_earned_income(Person& person, RUB gross)
{
    const RUB new_total = person.annual_earned + gross;
    const RUB tax = income_tax(new_total) - income_tax(person.annual_earned);
    person.annual_earned = new_total;
    person.annual_income_tax += tax;
    person.total_income_tax += tax;
    person.cash += gross - tax;
}

RUB net_next_income(const Person& person, RUB gross)
{
    return gross - (income_tax(person.annual_earned + gross)
                    - income_tax(person.annual_earned));
}

RUB use_deduction(RUB& deduction, RUB& eligible_income)//Вычеты уменщающие налоговую базу
{
    const RUB used = std::min(deduction, eligible_income);
    deduction -= used;
    eligible_income -= used;
    return used;
}

// Возврат НДФЛ за лечение, обучение, квартиру и проценты по ипотеке
void return_income_tax(Person& person)
{
    RUB taxable_income = person.annual_earned;

    // Налог, удержанный до применения вычетов
    const RUB tax_before_deductions = income_tax(taxable_income);

    // Общий годовой лимит социальных расходов
    RUB social_deduction = person.annual_social_expenses;

    if (social_deduction > 150'000)
    {
        social_deduction = 150'000;
    }

    use_deduction(social_deduction, taxable_income);
    use_deduction(person.home_deduction_remaining, taxable_income);
    use_deduction(person.mortgage_interest_remaining, taxable_income);

    const RUB tax_after_deductions = income_tax(taxable_income);

    RUB refund = tax_before_deductions - tax_after_deductions;

    // Вернуть можно не больше удержанного за год налога
    if (refund > person.annual_income_tax)
    {
        refund = person.annual_income_tax;
    }

    person.cash += refund;
    person.total_tax_refunds += refund;
}

void pay_investment_tax(Person& person)// Налог на доход от вкладов и акций
{
    const RUB deposit_allowance = 160'000;// Условный необлагаемый доход по вкладам

    RUB taxable_deposit_income = 0;

    if (person.annual_deposit_interest > deposit_allowance)
    {
        taxable_deposit_income =
            person.annual_deposit_interest - deposit_allowance;
    }

    RUB taxable_stock_income = 0;

    if (person.annual_stock_result > 0)
    {
        taxable_stock_income = person.annual_stock_result;
    }

    const RUB taxable_income =
        taxable_deposit_income + taxable_stock_income;

    RUB tax = 0;

    if (taxable_income <= 2'400'000)
    {
        tax = taxable_income * 13 / 100;
    }
    else
    {
        const RUB first_part = 2'400'000;
        const RUB second_part = taxable_income - first_part;

        tax = first_part * 13 / 100;
        tax += second_part * 15 / 100;
    }

    person.cash -= tax;
    person.total_passive_tax += tax;
}

void reset_annual_tax_data(Person& person)// Подготовка к новому налоговому году
{
    person.annual_earned = 0;
    person.annual_income_tax = 0;
    person.annual_deposit_interest = 0;
    person.annual_stock_result = 0;
    person.annual_social_expenses = 0;
}

void settle_annual_taxes(Person& person)// Годовой расчёт налогов
{
    return_income_tax(person);
    pay_investment_tax(person);
    reset_annual_tax_data(person);
}

RUB calculate_loan_payment(RUB amount, double annual_rate, int months)// Расчёт аннуитетного платежа
{
    if (amount <= 0 or months <= 0 or annual_rate < 0)
    {
        return 0;
    }

    const double monthly_rate = annual_rate / 12.0;

    if (monthly_rate == 0)
    {
        return static_cast<RUB>(
            std::ceil(static_cast<double>(amount) / months)
        );
    }

    const double payment =
        amount * monthly_rate /
        (1.0 - std::pow(1.0 + monthly_rate, -months));

    return static_cast<RUB>(std::ceil(payment));
}

RUB monthly_main_income(const Person& person)// Условная модель оплаты за месяц с учётом больничного и счастья.
{
    RUB amount = indexed_rub(person.salary, price_index.wages);
    if (person.on_sick_leave)
    {
        return amount * 60 / 100;
    }
    if (family.happiness < 20)
    {
        return amount * 80 / 100;
    }
    if (family.happiness < 40)
    {
        return amount * 90 / 100;
    }
    return amount;
}

RUB family_monthly_salary()// Текущая месячная зарплата семьи
{
    RUB alice_gross = 0;
    RUB bob_gross = 0;

    if (alice.has_job and not family.alice_maternity)
    {
        alice_gross += monthly_main_income(alice);
    }

    if (bob.has_job and not family.bob_maternity)
    {
        bob_gross += monthly_main_income(bob);
    }

    if (alice.has_second_job and not alice.on_sick_leave and not family.alice_maternity)
    {
        alice_gross += indexed_rub(40'000, price_index.wages);
    }
    if (bob.has_second_job and not bob.on_sick_leave and not family.bob_maternity)
    {
        bob_gross += indexed_rub(40'000, price_index.wages);
    }

    return net_next_income(alice, alice_gross) + net_next_income(bob, bob_gross);
}

RUB current_monthly_debt_payments()// Сумма плановых платежей по действующим кредитам и ипотеке
{
    RUB payments = 0;

    if (family.mortgage_started and not family.mortgage_paid)
    {
        payments += family.mortgage_payment;
    }

    for (const Loan& loan : loans)
    {
        if (loan.active)
        {
            payments += loan.monthly_payment;
        }
    }

    return payments;
}

bool can_get_loan(RUB new_monthly_payment, RUB savings)// Проверка возможности получить новый кредит
{
    const double max_payment_share = 0.50;
    const int reserve_months = 3;

    const RUB income = family_monthly_salary();

    const RUB all_monthly_payments =
        current_monthly_debt_payments() + new_monthly_payment;

    if (income <= 0)
    {
        return false;
    }

    if (all_monthly_payments > income * max_payment_share)
    {
        return false;
    }

    if (savings < all_monthly_payments * reserve_months)
    {
        return false;
    }

    return true;
}

// Оформление кредита
bool take_loan(
    loan_purpose purpose,
    RUB amount,
    double annual_rate,
    int months
)
{
    const RUB payment =
        calculate_loan_payment(amount, annual_rate, months);

    const RUB unpaid_cash = std::min<RUB>(0, alice.cash)
                          + std::min<RUB>(0, bob.cash);
    const RUB savings = std::max<RUB>(0, alice.savings + bob.savings + unpaid_cash);

    if (payment <= 0 or not can_get_loan(payment, savings))
    {
        return false;
    }

    Loan loan;

    loan.purpose = purpose;
    loan.balance = amount;
    loan.monthly_payment = payment;
    loan.overdue_interest = 0;
    loan.overdue_principal = 0;
    loan.annual_rate = annual_rate;
    loan.months_remaining = months;
    loan.active = true;

    loans.push_back(loan);

    // Кредитные деньги поступают на счёт Алисы
    alice.cash += amount;

    return true;
}

RUB available_family_money()// Сколько денег можно использовать для платежа
{
    return std::max<RUB>(
        0, alice.cash + bob.cash + alice.savings + bob.savings
    );
}


void withdraw_family_money(RUB amount)// Списание суммы, которая точно есть у семьи
{
    RUB payment = 0;

    if (alice.cash > 0)
    {
        payment = std::min(alice.cash, amount);
        alice.cash -= payment;
        amount -= payment;
    }

    if (bob.cash > 0)
    {
        payment = std::min(bob.cash, amount);
        bob.cash -= payment;
        amount -= payment;
    }

    if (alice.savings > 0)
    {
        payment = std::min(alice.savings, amount);
        alice.savings -= payment;
        amount -= payment;
    }

    if (bob.savings > 0)
    {
        payment = std::min(bob.savings, amount);
        bob.savings -= payment;
    }
}


void pay_loan(Loan& loan)// Платёж по одному кредиту
{
    if (not loan.active)
    {
        return;
    }

    const RUB monthly_interest = static_cast<RUB>(
        std::llround(loan.balance * loan.annual_rate / 12.0)
    );

    loan.overdue_interest += monthly_interest;

    const RUB scheduled_principal =
        std::max<RUB>(0, loan.monthly_payment - monthly_interest);
    loan.overdue_principal = std::min(
        loan.balance, loan.overdue_principal + scheduled_principal
    );
    const RUB required_payment = loan.overdue_interest + loan.overdue_principal;

    const RUB actual_payment =
        std::min(required_payment, available_family_money());

    withdraw_family_money(actual_payment);

    RUB remaining_payment = actual_payment;

    const RUB interest_payment =
        std::min(remaining_payment, loan.overdue_interest);

    loan.overdue_interest -= interest_payment;
    remaining_payment -= interest_payment;

    const RUB principal_payment =
        std::min(remaining_payment, loan.balance);

    loan.balance -= principal_payment;
    loan.overdue_principal -= principal_payment;

    if (loan.months_remaining > 0)
    {
        --loan.months_remaining;
    }

    if (loan.balance == 0 and loan.overdue_interest == 0)
    {
        loan.active = false;
    }
}

void pay_all_loans()// Платежи по всем действующим кредитам
{
    for (Loan& loan : loans)
    {
        pay_loan(loan);
    }
}

bool pay_for_purchase(loan_purpose purpose, RUB price, double rate, int months)// Покупка за собственные средства или за счёт целевого кредита
{
    if (price <= 0)
    {
        return false;
    }

    if (available_family_money() >= price)
    {
        withdraw_family_money(price);
        return true;
    }

    if (not take_loan(purpose, price, rate, months))
    {
        return false;
    }

    alice.cash -= price;
    return true;
}

void increase_family_happiness(int amount)
{
    family.happiness = std::min(100, family.happiness + amount);
}

void vacation(int elapsed_months)
{
    if (not family.married or not family.mortgage_started
        or elapsed_months - family.last_vacation_attempt < 12)
    {
        return;
    }

    family.last_vacation_attempt = elapsed_months;
    const int category = rand() % 3;
    const RUB prices[] = {120'000, 250'000, 450'000};
    const int happiness[] = {3, 6, 10};
    const RUB price = indexed_rub(prices[category], price_index.general);

    if (pay_for_purchase(vacation_loan, price, 0.25, 24))
    {
        increase_family_happiness(happiness[category]);
    }
}

void buy_car(int elapsed_months)
{
    if (not family.married or not family.mortgage_started or family.has_car
        or elapsed_months - family.last_car_attempt < 12)
    {
        return;
    }

    family.last_car_attempt = elapsed_months;
    const int category = rand() % 3;
    const RUB prices[] = {900'000, 1'500'000, 2'500'000};
    const RUB price = indexed_rub(prices[category], price_index.general);

    if (pay_for_purchase(car_loan, price, 0.20, 60))
    {
        family.has_car = true;
        family.car_category = category + 1;
    }
}

void car_expenses()
{
    if (not family.has_car)
    {
        return;
    }

    const int category = family.car_category - 1;
    const RUB monthly_costs[] = {12'000, 16'000, 22'000};
    const RUB repair_costs[] = {20'000, 35'000, 60'000};
    const int breakdown_chances[] = {8, 5, 3};

    RUB expense = indexed_rub(monthly_costs[category], price_index.general);
    if (rand() % 100 < breakdown_chances[category])
    {
        expense += indexed_rub(repair_costs[category], price_index.general);
    }

    const RUB payment = std::min(expense, available_family_money());
    withdraw_family_money(payment);
    alice.cash -= expense - payment;
}

void renovate_apartment(int elapsed_months)
{
    if (not family.mortgage_started)
    {
        return;
    }

    if (family.renovation_months_left > 0)
    {
        --family.renovation_months_left;
        if (family.renovation_months_left > 0)
        {
            return;
        }
    }

    if (elapsed_months - family.last_renovation_attempt < 12)
    {
        return;
    }

    family.last_renovation_attempt = elapsed_months;
    const int category = rand() % 3;
    const RUB prices[] = {300'000, 700'000, 1'200'000};
    const int happiness[] = {3, 6, 10};
    const int durations[] = {60, 96, 144};
    const RUB price = indexed_rub(prices[category], price_index.general);

    if (pay_for_purchase(renovation_loan, price, 0.22, 48))
    {
        family.renovation_months_left = durations[category];
        increase_family_happiness(happiness[category]);
    }
}

bool job_interview(const Person& person)//собеседование
{
    int chance = 50;

    chance += person.education / 5;

    if (person.work_experience > 0)
    {
        chance += 10;
    }

    int result = rand() % 100;

    return result < chance;
}


void find_job(Person& person)//есть ли работа
{
    if (person.has_job)
    {
        return;
    }

    if (job_interview(person))
    {
        person.has_job = true;
        person.salary = indexed_rub(80'000, std::pow(1.05, person.work_experience / 4));
    }
}


void salary(random_event alice_event, random_event bob_event)
{
    if (not alice.on_sick_leave) find_job(alice);
    if (not bob.on_sick_leave) find_job(bob);

    // Подработку ищут после свадьбы, пока семья готовится к ипотеке.
    if (family.married and not family.mortgage_started)
    {
        if (not alice.on_sick_leave and not alice.has_second_job and rand() % 100 < 35)
        {
            alice.has_second_job = true;
        }
        if (not bob.on_sick_leave and not bob.has_second_job and rand() % 100 < 35)
        {
            bob.has_second_job = true;
        }
    }
    if (alice.has_second_job and not alice.on_sick_leave and not family.alice_maternity)
    {
        receive_earned_income(alice, indexed_rub(40'000, price_index.wages));
    }
    if (bob.has_second_job and not bob.on_sick_leave and not family.bob_maternity)
    {
        receive_earned_income(bob, indexed_rub(40'000, price_index.wages));
    }

    if (alice.has_job and not family.alice_maternity)
    {
        receive_earned_income(alice, monthly_main_income(alice));
    }

    if (bob.has_job and not family.bob_maternity)
    {
        receive_earned_income(bob, monthly_main_income(bob));
    }

    // Премию получают работающие сотрудники
    if (alice_event == bonus and alice.has_job and not alice.on_sick_leave and not family.alice_maternity and family.happiness >= 40)
    {
        receive_earned_income(alice, indexed_rub(20'000, price_index.general));
    }

    if (bob_event == bonus and bob.has_job and not bob.on_sick_leave and not family.bob_maternity and family.happiness >= 40)
    {
        receive_earned_income(bob, indexed_rub(20'000, price_index.general));
    }

    // Повышение базового оклада действует со следующего месяца
    if (alice_event == salary_raise and alice.has_job and not alice.on_sick_leave and family.happiness >= 40)
    {
        alice.salary += alice.salary / 10;
    }

    if (bob_event == salary_raise and bob.has_job and not bob.on_sick_leave and family.happiness >= 40)
    {
        bob.salary += bob.salary / 10;
    }

    // Зарплата за текущий месяц уже выплачена
    if (alice_event == job_loss and alice.has_job)
    {
        alice.has_job = false;
        alice.salary = 0;
    }

    if (bob_event == job_loss and bob.has_job)
    {
        bob.has_job = false;
        bob.salary = 0;
    }
}

void update_work_experience()//опыт работы
{
    if (alice.has_job and not alice.on_sick_leave)
    {
        ++alice.work_experience;
        if (alice.work_experience % 4 == 0)
        {
            alice.salary += alice.salary / 20;
        }
    }

    if (bob.has_job and not bob.on_sick_leave)
    {
        ++bob.work_experience;
        if (bob.work_experience % 4 == 0)
        {
            bob.salary += bob.salary / 20;
        }
    }
}

random_event choose_random_event()//случайные события
{
    int result = rand() % 100;

    if (result < 3)
        return bonus;

    if (result < 6)
        return equipment_breakdown;

    if (result < 10)
        return unexpected_expense;

    if (result < 12)
        return salary_raise;

    if (result < 13)
        return job_loss;

    if (result < 16)
        return health_improvement;

    if (result < 20)
        return health_problem;

    return no_event;
}

void deposit_for_person(Person& person)//накопление
{
    RUB deposit_amount = indexed_rub(person.salary, price_index.wages) / 10;

    if (person.cash <= 0)
    {
        deposit_amount = 0;
    }
    else if (deposit_amount > person.cash)
    {
        deposit_amount = person.cash;
    }

    person.cash -= deposit_amount;
    person.savings += deposit_amount;

    if (person.strategy == fixed_deposit)
    {
        // Фиксированный доход 1% в месяц
        RUB income = person.savings / 100;
        person.savings += income;
        person.annual_deposit_interest += income;
    }

    if (person.strategy == stocks)
    {
        // Доход от акций от -1% до +2%
        int stock_change = rand() % 4 - 1;

        RUB income = person.savings * stock_change / 100;
        person.savings += income;
        person.annual_stock_result += income;

        if (person.savings < 0)
        {
            person.savings = 0;
        }
    }
}


void deposit()//вклад или акции
{
    deposit_for_person(alice);
    deposit_for_person(bob);
}

void save_for_mortgage(Person& person)
{
    if (not family.married or family.mortgage_started)
    {
        return;
    }

    const RUB cash_reserve = indexed_rub(30'000, price_index.general);
    if (person.cash > cash_reserve)
    {
        const RUB contribution = (person.cash - cash_reserve) / 2;
        person.cash -= contribution;
        person.savings += contribution;
    }
}

RUB calculate_mortgage_payment(const RUB loan)//плата по ипотеке
{
    const double annual_interest = 0.205;
    const double monthly_interest = annual_interest / 12;
    const int mortgage_months = 240;

    double payment = loan * monthly_interest /
        (1 - pow(1 + monthly_interest, -mortgage_months));

    return (RUB)payment;
}

food_type choose_food()//шансы качества еды
{
    int result = rand() % 100;

    if (result < 15)
    {
        return healthy_food;
    }

    if (result < 35)
    {
        return unhealthy_food;
    }

    if (result < 70)
    {
        return neutral_food;
    }

    if (result < 90)
    {
        return good_food;
    }

    return very_good_food;
}

bool mortgage_offer(RUB price, RUB help, RUB& down_payment, RUB& payment)
{
    // Семья сохраняет накопления для трёх ежемесячных платежей.
    const RUB minimum_down = price * 201 / 1000;
    const RUB max_loan = price - minimum_down;
    const RUB negative_cash = std::min<RUB>(0, alice.cash + help)
                            + std::min<RUB>(0, bob.cash);
    const RUB available_savings = std::max<RUB>(
        0, alice.savings + bob.savings + negative_cash
    );
    const RUB existing_payments = current_monthly_debt_payments();
    const RUB income_budget = family_monthly_salary() / 2 - existing_payments;
    const RUB reserve_budget = available_savings / 3 - existing_payments;
    const RUB monthly_budget = std::min(income_budget, reserve_budget);
    if (monthly_budget <= 0)
    {
        return false;
    }

    // Ищем наибольший кредит, который проходит обе проверки банка.
    RUB low = 1;
    RUB high = max_loan;
    RUB approved_loan = 0;
    while (low <= high)
    {
        const RUB candidate = low + (high - low) / 2;
        const RUB candidate_payment = calculate_mortgage_payment(candidate);
        if (candidate_payment > 0 and candidate_payment <= monthly_budget)
        {
            approved_loan = candidate;
            low = candidate + 1;
        }
        else
        {
            high = candidate - 1;
        }
    }

    if (approved_loan == 0)
    {
        return false;
    }
    down_payment = price - approved_loan;
    payment = calculate_mortgage_payment(approved_loan);
    const RUB cash_after_help = alice.cash + help;
    const RUB positive_cash = std::max<RUB>(0, cash_after_help)
                            + std::max<RUB>(0, bob.cash);
    const RUB savings_used = std::max<RUB>(0, down_payment - positive_cash);
    const RUB remaining_savings = std::max<RUB>(
        0, alice.savings + bob.savings - savings_used + negative_cash
    );
    const RUB total_with_help =
        alice.cash + bob.cash + alice.savings + bob.savings + help;
    return total_with_help >= down_payment
        and can_get_loan(payment, remaining_savings);
}

void start_mortgage(int elapsed_months)//начало ипотеки
{
    const RUB price = indexed_rub(family.apartment_price, price_index.apartment);
    RUB down_payment = 0;
    RUB payment = 0;
    RUB help = 0;

    if (not mortgage_offer(price, 0, down_payment, payment))
    {
        if (family.marriage_month < 0
            or elapsed_months - family.marriage_month < 60
            or family.down_payment_help_received)
        {
            return;
        }

        const RUB max_help = price / 2;
        if (not mortgage_offer(price, max_help, down_payment, payment))
        {
            return;
        }

        // Выбираем минимальную помощь, достаточную для одобрения.
        RUB low = 1;
        RUB high = max_help;
        while (low < high)
        {
            const RUB middle = low + (high - low) / 2;
            RUB candidate_down = 0;
            RUB candidate_payment = 0;
            if (mortgage_offer(price, middle, candidate_down, candidate_payment))
            {
                high = middle;
            }
            else
            {
                low = middle + 1;
            }
        }
        help = low;
        mortgage_offer(price, help, down_payment, payment);
        alice.cash += help;
        family.down_payment_help_received = true;
        printf("Family down payment assistance = %lld\n", help);
    }

    withdraw_family_money(down_payment);
    family.mortgage_balance = price - down_payment;
    family.mortgage_payment = payment;
    // Совместные расходы на жильё супруги распределяют поровну.
    alice.home_deduction_remaining = std::min<RUB>(2'000'000, price / 2);
    bob.home_deduction_remaining = std::min<RUB>(2'000'000, price - price / 2);

    family.mortgage_started = true;
    printf("Mortgage approved: price = %lld, down payment = %lld, loan = %lld, payment = %lld\n",
           price, down_payment, family.mortgage_balance, payment);
}

void pay_mortgage()//платеж по ипотеке
{
    if (not family.mortgage_started or family.mortgage_paid)
    {
        return;
    }

    const double annual_interest = 0.205;
    const double monthly_interest = annual_interest / 12;

    const RUB interest = static_cast<RUB>(
        family.mortgage_balance * monthly_interest
    );
    family.mortgage_overdue_interest += interest;

    const RUB scheduled_principal =
        std::max<RUB>(0, family.mortgage_payment - interest);
    family.mortgage_overdue_principal = std::min(
        family.mortgage_balance,
        family.mortgage_overdue_principal + scheduled_principal
    );

    const RUB amount_due =
        family.mortgage_overdue_interest + family.mortgage_overdue_principal;
    const RUB payment = std::min(amount_due, available_family_money());
    withdraw_family_money(payment);

    const RUB paid_interest =
        std::min(payment, family.mortgage_overdue_interest);
    family.mortgage_overdue_interest -= paid_interest;
    const RUB alice_interest = paid_interest / 2;
    const RUB bob_interest = paid_interest - alice_interest;
    const RUB alice_eligible =
        std::min(alice_interest, 3'000'000 - alice.mortgage_interest_recorded);
    const RUB bob_eligible =
        std::min(bob_interest, 3'000'000 - bob.mortgage_interest_recorded);
    alice.mortgage_interest_recorded += alice_eligible;
    bob.mortgage_interest_recorded += bob_eligible;
    alice.mortgage_interest_remaining += alice_eligible;
    bob.mortgage_interest_remaining += bob_eligible;

    const RUB paid_principal = payment - paid_interest;
    family.mortgage_balance -= paid_principal;
    family.mortgage_overdue_principal -= paid_principal;

    if (family.mortgage_balance == 0 and family.mortgage_overdue_interest == 0)
    {
        family.mortgage_paid = true;
    }
}

void inflation(int elapsed_months)
{
    const double food_annual_rate = 0.09;
    const double rent_annual_rate = 0.07;
    const double apartment_annual_rate = 0.06;
    const double wage_annual_growth = 0.06;
    const double general_annual_rate = 0.07;

    price_index.food = cumulative_index(food_annual_rate, elapsed_months);
    price_index.rent = cumulative_index(rent_annual_rate, elapsed_months);
    price_index.apartment = cumulative_index(apartment_annual_rate, elapsed_months);
    price_index.wages = cumulative_index(wage_annual_growth, elapsed_months);
    price_index.general = cumulative_index(general_annual_rate, elapsed_months);
}


void housing(int elapsed_months)
{
    if (family.mortgage_started)
    {
        pay_mortgage();
        return;
    }

    if (family.married)
    {
        const RUB rent = indexed_rub(family.rent_payment, price_index.rent);
        alice.cash -= rent / 2;
        bob.cash -= rent - rent / 2;

        start_mortgage(elapsed_months);
        return;
    }

    alice.cash -= indexed_rub(alice.rent_payment, price_index.rent);
    bob.cash -= indexed_rub(bob.rent_payment, price_index.rent);
}

RUB base_monthly_food_cost(food_type type)//цена еды
{
    switch (type)
    {
        case healthy_food: return 12'000;
        case unhealthy_food: return 9'000;
        case neutral_food: return 10'000;
        case good_food: return 13'000;
        case very_good_food: return 16'000;
    }

    return 10'000;
}

void food(random_event alice_event, random_event bob_event)
{
    food_type alice_food = choose_food();
    food_type bob_food = choose_food();

    alice.cash -= indexed_rub(base_monthly_food_cost(alice_food), price_index.food);
    bob.cash -= indexed_rub(base_monthly_food_cost(bob_food), price_index.food);

    if (alice_food == healthy_food)
    {
        ++alice.health;
    }

    if (alice_food == unhealthy_food)
    {
        if (rand() % 100 < 70)
        {
            --alice.health;
        }
    }

    if (alice_food == good_food)
    {
        if (rand() % 100 < 30)
        {
            ++alice.health;
        }
    }

    if (alice_food == very_good_food)
    {
        if (rand() % 100 < 70)
        {
            ++alice.health;
        }
    }


    if (bob_food == healthy_food)
    {
        ++bob.health;
    }

    if (bob_food == unhealthy_food)
    {
        if (rand() % 100 < 70)
        {
            --bob.health;
        }
    }

    if (bob_food == good_food)
    {
        if (rand() % 100 < 30)
        {
            ++bob.health;
        }
    }

    if (bob_food == very_good_food)
    {
        if (rand() % 100 < 70)
        {
            ++bob.health;
        }
    }

    
    if (alice_event == health_problem)
    {
        alice.health -= 2;
    }

    if (bob_event == health_problem)
    {
        bob.health -= 2;
    }

    if (alice.health > 100)
    {
        alice.health = 100;
    }

    if (alice.health < 0)
    {
        alice.health = 0;
    }

    if (bob.health > 100)
    {
        bob.health = 100;
    }

    if (bob.health < 0)
    {
        bob.health = 0;
    }
}


void treat_person(Person& person)
{
    if (person.on_sick_leave)
    {
        const RUB cost = indexed_rub(30'000, price_index.general);
        person.cash -= cost;
        person.annual_social_expenses += cost;
        person.health = std::min(100, person.health + 25);
        ++person.sick_leave_months;
    }
    else if (person.health < 50 and person.health > 20)
    {
        const RUB cost = indexed_rub(5'000, price_index.general);
        person.cash -= cost;
        person.annual_social_expenses += cost;
        person.health = std::min(100, person.health + 4);
    }
}

void health(random_event alice_event, random_event bob_event)
{
    if (alice_event == health_problem)
    {
        const RUB cost = indexed_rub(10'000, price_index.general);
        alice.cash -= cost;
        alice.annual_social_expenses += cost;
    }
    if (bob_event == health_problem)
    {
        const RUB cost = indexed_rub(10'000, price_index.general);
        bob.cash -= cost;
        bob.annual_social_expenses += cost;
    }

    if (alice_event == health_improvement)
    {
        alice.health += 2;

        if (alice.health > 100)
        {
            alice.health = 100;
        }
    }

    if (bob_event == health_improvement)
    {
        bob.health += 2;

        if (bob.health > 100)
        {
            bob.health = 100;
        }
    }
    treat_person(alice);
    treat_person(bob);
}

void unexpected_expenses(random_event alice_event, random_event bob_event)
{
    // Поломка техники
    if (alice_event == equipment_breakdown)
    {
        alice.cash -= indexed_rub(15'000, price_index.general);
    }

    if (bob_event == equipment_breakdown)
    {
        bob.cash -= indexed_rub(15'000, price_index.general);
    }

    // Другие непредвиденные траты
    if (alice_event == unexpected_expense)
    {
        alice.cash -= indexed_rub(5'000, price_index.general);
    }

    if (bob_event == unexpected_expense)
    {
        bob.cash -= indexed_rub(5'000, price_index.general);
    }
}

void entertainment()//развлечения
{
    // Здесь позже появятся развлечения
}


void education()//образование
{
    if (rand() % 100 < 3)
    {
        const RUB cost = indexed_rub(20'000, price_index.general);
        alice.cash -= cost;
        alice.annual_social_expenses += cost;
        ++alice.education;
    }
    if (rand() % 100 < 3)
    {
        const RUB cost = indexed_rub(20'000, price_index.general);
        bob.cash -= cost;
        bob.annual_social_expenses += cost;
        ++bob.education;
    }
}

void regular_expenses(int month, int elapsed_months)
{
    // Коммунальные услуги растут отдельно от остальных расходов.
    const double utility_index = cumulative_index(0.08, elapsed_months);
    if (family.married)
    {
        const RUB utility = indexed_rub(
            family.mortgage_started ? 10'000 : 5'000, utility_index
        );
        alice.cash -= utility / 2;
        bob.cash -= utility - utility / 2;
    }
    else
    {
        alice.cash -= indexed_rub(4'000, utility_index);
        bob.cash -= indexed_rub(4'000, utility_index);
    }

    // Связь, интернет, бытовая химия и общественный транспорт.
    RUB individual_cost = indexed_rub(4'000, price_index.general);
    if (not family.has_car)
    {
        individual_cost += indexed_rub(3'000, price_index.general);
    }
    alice.cash -= individual_cost;
    bob.cash -= individual_cost;

    // Лекарства и лечение учитываются для социального вычета.
    const RUB medical = indexed_rub(2'000, price_index.general);
    alice.cash -= medical;
    bob.cash -= medical;
    alice.annual_social_expenses += medical;
    bob.annual_social_expenses += medical;

    if (month == 3 or month == 9)
    {
        const RUB clothing = indexed_rub(15'000, price_index.general);
        alice.cash -= clothing;
        bob.cash -= clothing;
    }

    if (month == 12)
    {
        if (family.mortgage_started)
        {
            // Условные годовые суммы страхования и налога на имущество.
            const RUB insurance = indexed_rub(20'000, price_index.general);
            const RUB property_tax = indexed_rub(10'000, price_index.general);
            alice.cash -= insurance / 2 + property_tax / 2;
            bob.cash -= insurance - insurance / 2
                      + property_tax - property_tax / 2;
        }
        if (family.has_car)
        {
            const RUB transport_tax =
                indexed_rub(5'000 * family.car_category, price_index.general);
            alice.cash -= transport_tax / 2;
            bob.cash -= transport_tax - transport_tax / 2;
        }
    }
}


void dating()//свидания
{
    const RUB date_cost = indexed_rub(5'000, price_index.general);

    const RUB alice_payment = date_cost / 2;
    const RUB bob_payment = date_cost - alice_payment;

    // Если у обоих хватает денег, они выбирают платное свидание
    if (alice.cash >= alice_payment and bob.cash >= bob_payment)
    {
        alice.cash -= alice_payment;
        bob.cash -= bob_payment;

        family.relationship += family.happiness < 40 ? 2 : 3;
        increase_family_happiness(2);
    }
    else
    {
        family.relationship += 1;
        increase_family_happiness(1);
    }

    if (family.relationship > 100)
    {
        family.relationship = 100;
    }
}


void family_update(int elapsed_months)//создание семьи
{
    if (family.married)
    {
        return;
    }

    if (family.relationship < 100)
    {
        return;
    }

    int marriage_chance = 20;

    marriage_chance += (alice.health + bob.health) / 2 / 10;

    if (rand() % 100 < marriage_chance)
    {
        family.married = true;
        family.marriage_month = elapsed_months;
    }
}

void pregnancy()//беременность
{
    // Здесь проверяем возможность беременности
}

void pregnancy_update()//течение беременности
{
    // Здесь идет отсчет месяцев беременности
}

void birth_child()//рождение ребенка
{
    // Увеличиваем количество детей
    // Уменьшаем здоровье родителей
    // Начинаем декрет
    // Увеличиваем постоянные расходы
}

void maternity_leave()//декрет
{
    // Отсчитываем месяцы декрета
    // После окончания возвращаем родителя к работе
}

void child_expenses()//расходы на детей
{
    // Постоянные расходы семьи на детей
}

void financial_check()//финансовое положение
{
    // Здесь позже появится оценка финансового положения
}


void happiness_check(random_event alice_event, random_event bob_event)//счастье
{
    family.happiness -= 1;
    if (alice_event == job_loss or bob_event == job_loss)
    {
        family.happiness -= 3;
    }
    if (alice_event == health_problem or bob_event == health_problem)
    {
        family.happiness -= 1;
    }
    if (alice.cash + bob.cash + alice.savings + bob.savings < 0)
    {
        --family.happiness;
    }
    family.happiness = std::max(0, family.happiness);

    if (family.married and family.happiness < 40)
    {
        family.relationship = std::max(0, family.relationship - 1);
    }
    if (family.happiness < 20)
    {
        alice.health = std::max(0, alice.health - 2);
        bob.health = std::max(0, bob.health - 2);
    }
}

bool all_loans_paid()
{
    for (const Loan& loan : loans)
    {
        if (loan.active)
        {
            return false;
        }
    }

    return true;
}

void print_mortgage_status(int month, int year)
{
    const RUB price = indexed_rub(family.apartment_price, price_index.apartment);
    const RUB down_payment = price * 201 / 1000;
    const RUB payment = calculate_mortgage_payment(price - down_payment);
    const RUB obligations = current_monthly_debt_payments() + payment;
    const RUB cash = std::max<RUB>(0, alice.cash) + std::max<RUB>(0, bob.cash);
    const RUB savings_used = std::max<RUB>(0, down_payment - cash);
    const RUB negative_cash = std::min<RUB>(0, alice.cash) + std::min<RUB>(0, bob.cash);
    const RUB remaining_savings = std::max<RUB>(
        0, alice.savings + bob.savings - savings_used + negative_cash
    );

    printf("Mortgage preparation %02d.%d: income = %lld, savings = %lld, price = %lld\n",
           month, year, family_monthly_salary(), alice.savings + bob.savings, price);
    printf("Standard down payment = %lld, mortgage payment = %lld\n", down_payment, payment);
    if (available_family_money() < down_payment)
    {
        printf("Bank: insufficient funds for standard down payment\n");
    }
    if (obligations > family_monthly_salary() / 2)
    {
        printf("Bank: payments exceed 50 percent of income\n");
    }
    if (remaining_savings < obligations * 3)
    {
        printf("Bank: insufficient savings reserve after down payment\n");
    }
}


void simulation()//симуляция
{
    int year = 2026;
    int month = 9;
    int elapsed_months = 0;

    while (not family.mortgage_paid or not all_loans_paid())
    {
        inflation(elapsed_months);

        if (month == 1)
        {
            settle_annual_taxes(alice);
            settle_annual_taxes(bob);
        }

        random_event alice_event = choose_random_event();
        random_event bob_event = choose_random_event();

        // Больничный действует весь месяц, если здоровье в его начале критическое.
        alice.on_sick_leave = alice.health <= 20;
        bob.on_sick_leave = bob.health <= 20;

        salary(alice_event, bob_event);
        deposit();

        housing(elapsed_months);
        pay_all_loans();

        food(alice_event, bob_event);
        regular_expenses(month, elapsed_months);

        health(alice_event, bob_event);
        unexpected_expenses(alice_event, bob_event);

        entertainment();
        education();

        dating();
        family_update(elapsed_months);

        if (not family.mortgage_paid or not all_loans_paid())
        {
            vacation(elapsed_months);
            buy_car(elapsed_months);
            renovate_apartment(elapsed_months);
        }
        car_expenses();

        save_for_mortgage(alice);
        save_for_mortgage(bob);

        if (elapsed_months % 6 == 0)
        {
            if (alice.has_second_job and not alice.on_sick_leave and alice.health > 0)
            {
                --alice.health;
            }
            if (bob.has_second_job and not bob.on_sick_leave and bob.health > 0)
            {
                --bob.health;
            }
        }

        if (family.married and not family.mortgage_started and elapsed_months % 12 == 0)
        {
            print_mortgage_status(month, year);
        }

        financial_check();
        happiness_check(alice_event, bob_event);

        if (month == 12 or month == 3 or month == 6 or month == 9)
        {
            update_work_experience();//
        }

        if (family.mortgage_paid and all_loans_paid())
        {
            printf("All debts paid in %02d.%d\n", month, year);
            break;
        }
        
        ++elapsed_months;
        ++month;
        if (month == 13) {
            ++year;
            month = 1;
        }
    }
}


void alice_init()//начало алисы
{
    alice = Person{};
    alice.cash = 20'000;
    alice.salary = 0;
    alice.savings = 0;
    alice.strategy = fixed_deposit;

    alice.has_job = false;
    alice.has_second_job = false;
    alice.work_experience = 0;

    alice.rent_payment = 40'000;

    alice.health = 70;
    alice.education = 80;
}


void bob_init()//начало боба
{
    bob = Person{};
    bob.cash = 20'000;
    bob.salary = 0;
    bob.savings = 0;
    bob.strategy = stocks;

    bob.has_job = false;
    bob.has_second_job = false;
    bob.work_experience = 0;

    bob.rent_payment = 40'000;

    bob.health = 75;
    bob.education = 75;
}


void family_init()//начало семьи
{
    family = Family{};
    loans.clear();
    family.married = false;
    family.marriage_month = -1;
    family.down_payment_help_received = false;
    family.children = 0;

    family.relationship = 0;

    family.apartment_price = 15'000'000;
    family.rent_payment = 60'000;

    family.mortgage_balance = 0;
    family.mortgage_payment = 0;
    family.mortgage_overdue_interest = 0;
    family.mortgage_overdue_principal = 0;

    family.mortgage_started = false;
    family.mortgage_paid = false;

    family.pregnancy_months = 0;
    family.maternity_months = 0;

    family.alice_maternity = false;
    family.bob_maternity = false;

    family.child_expenses = 0;
    family.happiness = 50;
    family.has_car = false;
    family.car_category = 0;
    family.renovation_months_left = 0;
    family.last_vacation_attempt = -1000;
    family.last_car_attempt = -1000;
    family.last_renovation_attempt = -1000;
}


void alice_print()//вывод алисы
{
    printf("Alice salary = %lld\n", indexed_rub(alice.salary, price_index.wages));
    printf("Alice cash = %lld\n", alice.cash);
    printf("Alice savings = %lld\n", alice.savings);
    printf("Alice work experience = %d quarters\n", alice.work_experience);
    printf("Alice health = %d\n", alice.health);
    printf("Alice education = %d\n", alice.education);
    printf("Alice has job = %d\n", alice.has_job);
    printf("Alice sick leave months = %d\n", alice.sick_leave_months);
}


void bob_print()//вывод боба
{
    printf("Bob salary = %lld\n", indexed_rub(bob.salary, price_index.wages));
    printf("Bob cash = %lld\n", bob.cash);
    printf("Bob savings = %lld\n", bob.savings);
    printf("Bob work experience = %d quarters\n", bob.work_experience);
    printf("Bob health = %d\n", bob.health);
    printf("Bob education = %d\n", bob.education);
    printf("Bob has job = %d\n", bob.has_job);
    printf("Bob sick leave months = %d\n", bob.sick_leave_months);
}


int main()//главная функция
{
    srand(time(NULL));

    alice_init();
    bob_init();
    family_init();

    simulation();

    alice_print();
    bob_print();

    printf("Married = %d\n", family.married);
    printf("Mortgage balance = %lld\n", family.mortgage_balance);
    printf("Mortgage overdue interest = %lld\n", family.mortgage_overdue_interest);
    printf("Mortgage overdue principal = %lld\n", family.mortgage_overdue_principal);
    printf("Family happiness = %d\n", family.happiness);
    printf("Income tax paid: Alice = %lld, Bob = %lld\n",
           alice.total_income_tax, bob.total_income_tax);
    printf("Tax refunds: Alice = %lld, Bob = %lld\n",
           alice.total_tax_refunds, bob.total_tax_refunds);
    printf("Investment tax paid: Alice = %lld, Bob = %lld\n",
           alice.total_passive_tax, bob.total_passive_tax);
    printf("Current-year income tax awaiting annual deductions: Alice = %lld, Bob = %lld\n",
           alice.annual_income_tax, bob.annual_income_tax);
    Person alice_projection = alice;
    Person bob_projection = bob;
    settle_annual_taxes(alice_projection);
    settle_annual_taxes(bob_projection);
    printf("Estimated current-year refund: Alice = %lld, Bob = %lld\n",
           alice_projection.total_tax_refunds - alice.total_tax_refunds,
           bob_projection.total_tax_refunds - bob.total_tax_refunds);
    printf("Estimated current-year investment tax: Alice = %lld, Bob = %lld\n",
           alice_projection.total_passive_tax - alice.total_passive_tax,
           bob_projection.total_passive_tax - bob.total_passive_tax);
    printf("Family has car = %d\n", family.has_car);
    printf("Car category = %d\n", family.car_category);
    printf("Renovation months left = %d\n", family.renovation_months_left);

    for (const Loan& loan : loans)
    {
        printf("Loan purpose = %d, balance = %lld, overdue interest = %lld, overdue principal = %lld, active = %d\n",
               static_cast<int>(loan.purpose), loan.balance,
               loan.overdue_interest, loan.overdue_principal, loan.active);
    }
}
