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

    RUB total_food;
    RUB total_utilities;
    RUB unpaid_bills;
};


struct Person alice;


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

    alice.total_food = 0;
    alice.total_utilities = 0;
    alice.unpaid_bills = 0;
}


void alice_salary() {
    alice.cash += alice.salary;
    alice.income_year += alice.salary;

    // Работодатель удерживает НДФЛ с зарплаты.
    RUB tax = (alice.salary * alice.ndfl + 50) / 100;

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
        alice.health -= 12;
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
        alice.health -= 4;
    }
}


void alice_disease() {
    if (chance(5)) {
        alice.health -= 4;
    }

    if (alice.health <= 0) {
        alice.health = 0;
        alice.is_alive = false;
    }
}


void alice_inflation() {
    // Переводим годовой рост цен и зарплаты в месячный.
    double price_growth = pow(1.0 + alice.inflation, 1.0 / 12);
    double salary_growth = pow(1.0 + alice.salary_growth, 1.0 / 12);

    alice.food_expense = round(alice.food_expense * price_growth);
    alice.utility_expense = round(alice.utility_expense * price_growth);
    alice.heating_expense = round(alice.heating_expense * price_growth);

    alice.salary = round(alice.salary * salary_growth);
}


void alice_table_header() {
    cout << "\nAlice's life simulation\n";
    cout << "Initial cash: " << alice.start_cash << " RUB\n\n";
    cout << "Year\tEarned\tSpent\tCash\tNDFL\tVAT\tHealth\tAlive\n";
}


void alice_print_status() {
    cout << alice.health << "\t";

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
    cout << alice.income_year << "\t";
    cout << alice.expense_year << "\t";
    cout << alice.cash << "\t";
    cout << alice.ndfl_year << "\t";
    cout << alice.nds_year << "\t";
    alice_print_status();

    // Начинаем считать доходы и расходы следующего года.
    alice.income_year = 0;
    alice.expense_year = 0;
    alice.ndfl_year = 0;
    alice.nds_year = 0;
}


void simulation() {
    int year = 2026;
    int month = 9;
    int end_year = year + 10;
    int end_month = month;
    int year_number = 1;

    alice_table_header();

    while (not (year == end_year and month == end_month)) {

        if (month == alice.birth_month) {
            alice.age = year - alice.birth_year;
        }

        alice_salary();
        alice_food();
        alice_utilities(month);
        alice_disease();

        ++alice.months_lived;

        // Если Алиса погибла, учитываем и неполный год.
        if (alice.months_lived == year_number * 12 or !alice.is_alive) {
            alice_year_results(year_number);
            ++year_number;
        }

        if (!alice.is_alive) {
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


void alice_print_results() {
    cout << "Total" << "\t";
    cout << alice.total_income << "\t";
    cout << alice.total_expense << "\t";
    cout << alice.cash << "\t";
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
    cout << "Unpaid bills: " << alice.unpaid_bills << " RUB\n";

    cout << "\n--- Money ---\n";
    cout << "Total earned: " << alice.total_income << " RUB\n";
    cout << "Total spent: " << alice.total_expense << " RUB\n";
    cout << "Cash left: " << alice.cash << " RUB\n";

    if (alice.is_alive) {
        cout << "Alice survived.\n";
    }
    else {
        cout << "Alice did not survive.\n";
    }
}


int main()
{
    alice_init();
    simulation();
    alice_print_results();
}
