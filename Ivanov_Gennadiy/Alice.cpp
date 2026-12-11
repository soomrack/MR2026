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

    // Основная работа и подработки.
    bool has_job;
    bool has_side_job;
    int months_at_job;
    int months_worked;
    int months_unemployed;
    int next_review;
    int promotions;
    int dismissals;
    int side_months;
    RUB starting_salary;
    RUB side_salary;
    RUB total_side_income;

    // Базовые цены для питомцев указаны до НДС.
    bool has_dog;
    bool has_cat;
    int dog_month;
    int cat_month;
    int dog_next_visit;
    int cat_next_visit;
    int dog_visits;
    int cat_visits;
    RUB dog_food_price;
    RUB cat_food_price;
    RUB litter_price;
    RUB vet_price;
    int pet_nds;

    RUB total_dog_food;
    RUB total_cat_food;
    RUB total_litter;
    RUB total_dog_vet;
    RUB total_cat_vet;
    RUB total_pet_nds;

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

    alice.has_job = true;
    alice.has_side_job = false;
    alice.months_at_job = 0;
    alice.months_worked = 0;
    alice.months_unemployed = 0;
    alice.next_review = 12;
    alice.promotions = 0;
    alice.dismissals = 0;
    alice.side_months = 0;
    alice.starting_salary = alice.salary;
    alice.side_salary = 15000;
    alice.total_side_income = 0;

    alice.has_dog = false;
    alice.has_cat = false;
    alice.dog_month = 0;
    alice.cat_month = 0;
    alice.dog_next_visit = 0;
    alice.cat_next_visit = 0;
    alice.dog_visits = 0;
    alice.cat_visits = 0;
    alice.dog_food_price = 3000;
    alice.cat_food_price = 1800;
    alice.litter_price = 700;
    alice.vet_price = 3000;
    alice.pet_nds = 20;

    alice.total_dog_food = 0;
    alice.total_cat_food = 0;
    alice.total_litter = 0;
    alice.total_dog_vet = 0;
    alice.total_cat_vet = 0;
    alice.total_pet_nds = 0;
}


void alice_receive_income(RUB income) {
    alice.cash += income;
    alice.income_year += income;

    // Работодатель удерживает НДФЛ с зарплаты.
    RUB tax = (income * alice.ndfl + 50) / 100;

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


// Для покупок питомца считаем полную цену до проверки кошелька.
RUB pet_price(RUB base) {
    RUB tax = (base * alice.pet_nds + 50) / 100;
    return base + tax;
}


RUB living_cost(int month) {
    RUB cost = alice.food_expense + alice.utility_expense;
    if (month >= 10 or month <= 3) {
        cost += alice.heating_expense;
    }
    return cost;
}


RUB pet_monthly_cost(bool dog, bool cat) {
    RUB cost = 0;
    if (dog) {
        cost += pet_price(alice.dog_food_price);
    }
    if (cat) {
        cost += pet_price(alice.cat_food_price);
        cost += pet_price(alice.litter_price);
    }
    return cost;
}


void alice_find_job() {
    int probability = 30;
    if (alice.months_worked >= 12) {
        probability = 45;
    }

    if (chance(probability)) {
        alice.has_job = true;
        alice.months_at_job = 0;
        alice.next_review = 12;
        alice.salary = alice.starting_salary;
    }
}


void alice_check_job() {
    if (!alice.has_job) {
        alice_find_job();
        return;
    }

    if (alice.months_at_job >= 3 and chance(3)) {
        alice.has_job = false;
        alice.months_at_job = 0;
        ++alice.dismissals;
    }
}


void alice_salary() {
    if (!alice.has_job) {
        ++alice.months_unemployed;
        return;
    }

    if (alice.months_at_job == alice.next_review) {
        if (chance(50)) {
            alice.salary += (alice.salary + 5) / 10;
            ++alice.promotions;
        }
        alice.next_review += 12;
    }

    alice_receive_income(alice.salary);
    ++alice.months_at_job;
    ++alice.months_worked;
}


void alice_side_job(int month) {
    RUB bills = living_cost(month);
    bills += pet_monthly_cost(alice.has_dog, alice.has_cat);

    if (alice.has_dog and alice.months_lived + 1 >= alice.dog_next_visit) {
        bills += pet_price(alice.vet_price);
    }
    if (alice.has_cat and alice.months_lived + 1 >= alice.cat_next_visit) {
        bills += pet_price(alice.vet_price);
    }

    // Подработка длится один месяц. В следующем месяце ищем снова.
    alice.has_side_job = false;
    if (alice.cash < bills and chance(60)) {
        alice.has_side_job = true;
    }

    if (alice.has_side_job) {
        alice_receive_income(alice.side_salary);
        alice.total_side_income += alice.side_salary;
        ++alice.side_months;
    }
}


// Проверка выполняется после оплаты еды и коммунальных услуг Алисы.
// Проверяем расходы обоих животных, если в доме уже есть питомец.
bool alice_can_adopt(bool dog, bool cat) {
    RUB monthly = pet_monthly_cost(dog, cat);
    RUB reserve = alice.food_expense + alice.utility_expense + alice.heating_expense;
    reserve += monthly;

    if (dog) {
        reserve += pet_price(alice.vet_price);
    }
    if (cat) {
        reserve += pet_price(alice.vet_price);
    }

    // Покупки этого месяца плюс запас на следующий месяц и осмотры.
    return alice.cash >= monthly + reserve;
}


void alice_adopt_pets() {
    int current_month = alice.months_lived + 1;

    if (!alice.has_dog and alice_can_adopt(true, alice.has_cat) and chance(12)) {
        alice.has_dog = true;
        alice.dog_month = current_month;
        alice.dog_next_visit = current_month + 11;
    }

    if (!alice.has_cat and alice_can_adopt(alice.has_dog, true) and chance(12)) {
        alice.has_cat = true;
        alice.cat_month = current_month;
        alice.cat_next_visit = current_month + 11;
    }
}


// Возвращаем уплаченную сумму, чтобы записать её в нужную категорию.
RUB alice_pay_pet_bill(RUB base) {
    RUB price = pet_price(base);
    if (alice.cash < price) {
        return 0;
    }

    RUB tax = price - base;
    alice.cash -= price;
    alice.expense_year += price;
    alice.nds_year += tax;
    alice.total_pet_nds += tax;
    return price;
}


RUB alice_buy_pet_supplies(RUB base) {
    RUB paid = alice_pay_pet_bill(base);
    if (paid == 0) {
        alice.unpaid_bills += pet_price(base);
    }
    return paid;
}


void alice_feed_pets() {
    if (alice.has_dog) {
        alice.total_dog_food += alice_buy_pet_supplies(alice.dog_food_price);
    }

    if (alice.has_cat) {
        alice.total_cat_food += alice_buy_pet_supplies(alice.cat_food_price);
        alice.total_litter += alice_buy_pet_supplies(alice.litter_price);
    }
}


// Первый осмотр проходит в двенадцатый месяц жизни питомца у Алисы.
// Если денег мало, повторяем попытку в следующем месяце.
void alice_vet_visits() {
    int current_month = alice.months_lived + 1;

    if (alice.has_dog and current_month >= alice.dog_next_visit) {
        RUB paid = alice_pay_pet_bill(alice.vet_price);
        if (paid > 0) {
            alice.total_dog_vet += paid;
            ++alice.dog_visits;
            alice.dog_next_visit = current_month + 12;
        }
    }

    if (alice.has_cat and current_month >= alice.cat_next_visit) {
        RUB paid = alice_pay_pet_bill(alice.vet_price);
        if (paid > 0) {
            alice.total_cat_vet += paid;
            ++alice.cat_visits;
            alice.cat_next_visit = current_month + 12;
        }
    }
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

    alice.dog_food_price = round(alice.dog_food_price * price_growth);
    alice.cat_food_price = round(alice.cat_food_price * price_growth);
    alice.litter_price = round(alice.litter_price * price_growth);
    alice.vet_price = round(alice.vet_price * price_growth);

    alice.starting_salary = round(alice.starting_salary * salary_growth);
    alice.side_salary = round(alice.side_salary * salary_growth);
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

        alice_check_job();
        alice_salary();
        alice_side_job(month);
        alice_food();
        alice_utilities(month);
        alice_adopt_pets();
        alice_feed_pets();
        alice_vet_visits();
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


void alice_print_work() {
    cout << "\n--- Work ---\n";
    cout << "Months employed: " << alice.months_worked << "\n";
    cout << "Months unemployed: " << alice.months_unemployed << "\n";
    cout << "Promotions: " << alice.promotions << "\n";
    cout << "Jobs lost: " << alice.dismissals << "\n";
    cout << "Months with side work: " << alice.side_months << "\n";
    cout << "Side income before tax: " << alice.total_side_income << " RUB\n";
}


void alice_print_pets() {
    cout << "\n--- Pets ---\n";
    if (alice.has_dog) {
        cout << "Dog adopted in month " << alice.dog_month << "\n";
        cout << "Dog food: " << alice.total_dog_food << " RUB\n";
        cout << "Dog checkups: " << alice.dog_visits << "\n";
        cout << "Dog checkup costs: " << alice.total_dog_vet << " RUB\n";
    }
    else {
        cout << "No dog\n";
    }

    if (alice.has_cat) {
        cout << "Cat adopted in month " << alice.cat_month << "\n";
        cout << "Cat food: " << alice.total_cat_food << " RUB\n";
        cout << "Cat litter: " << alice.total_litter << " RUB\n";
        cout << "Cat checkups: " << alice.cat_visits << "\n";
        cout << "Cat checkup costs: " << alice.total_cat_vet << " RUB\n";
    }
    else {
        cout << "No cat\n";
    }

    RUB total = alice.total_dog_food + alice.total_cat_food + alice.total_litter;
    total += alice.total_dog_vet + alice.total_cat_vet;
    cout << "Total spent on pets: " << total << " RUB\n";
    cout << "VAT included in pet expenses: " << alice.total_pet_nds << " RUB\n";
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
    alice_print_work();
    alice_print_pets();
}

    alice_print_results();
}
