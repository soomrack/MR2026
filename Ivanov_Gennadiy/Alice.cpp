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

    // Аренда.
    bool is_renting;
    RUB rent;
    RUB rent_debt;
    RUB total_rent;
    int months_rented;
    int late_rent_months;

    // Покупка квартиры.
    RUB flat_price;
    RUB purchase_price;
    int purchase_month;
    int purchase_year;
    int deposit_percent;
    RUB down_payment;

    // Ипотека.
    int mortgage_term;
    int mortgage_rate;
    int mortgage_months;
    int payoff_month;
    RUB original_loan;
    RUB mortgage_debt;
    RUB monthly_principal;
    RUB total_principal;
    RUB total_interest;

    // Просрочки и годовые расходы.
    RUB overdue_interest;
    RUB overdue_principal;
    int late_mortgage_months;
    RUB housing_year;
    RUB unpaid_at_start;

    // Болезни и больничные.
    bool is_sick;
    int colds;
    int serious_cases;
    int sick_months;
    int sick_pay_percent;
    RUB total_sick_pay;
    RUB lost_salary;
    RUB cold_cost;
    RUB serious_cost;
    RUB treatment_cost;
    int illness_damage;
    RUB total_treatment;
    int missed_treatments;

    bool has_chronic_disease;
    RUB medicine_cost;
    RUB total_medicine;
    int missed_medicine;

    // Медицинская страховка и учебные ставки НДС.
    bool has_insurance;
    int coverage;
    RUB insurance_cost;
    int insurance_months;
    RUB total_insurance;
    RUB total_covered;
    int medical_nds;
    int service_nds;

    // Стресс и отдых.
    int stress;
    int max_stress;
    int high_stress_months;
    RUB psychologist_cost;
    int psychologist_visits;
    RUB total_psychologist;

    bool took_vacation;
    int vacations;
    int min_vacation_cost;
    int max_vacation_cost;
    RUB total_vacation;

    // Привычки.
    bool is_smoking;
    RUB smoking_expense;
    int smoking_months;
    int times_quit;
    RUB total_smoking;

    bool goes_to_gym;
    RUB gym_expense;
    int gym_months;
    RUB total_gym;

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

    alice.is_renting = true;
    alice.rent = 20000;
    alice.rent_debt = 0;
    alice.total_rent = 0;
    alice.months_rented = 0;
    alice.late_rent_months = 0;

    alice.flat_price = 1500000;
    alice.purchase_price = 0;
    alice.purchase_month = 0;
    alice.purchase_year = 0;
    alice.deposit_percent = 20;
    alice.down_payment = 0;

    alice.mortgage_term = 180;
    alice.mortgage_rate = 9;
    alice.mortgage_months = 0;
    alice.payoff_month = 0;
    alice.original_loan = 0;
    alice.mortgage_debt = 0;
    alice.monthly_principal = 0;
    alice.total_principal = 0;
    alice.total_interest = 0;

    alice.overdue_interest = 0;
    alice.overdue_principal = 0;
    alice.late_mortgage_months = 0;
    alice.housing_year = 0;
    alice.unpaid_at_start = 0;

    alice.is_sick = false;
    alice.colds = 0;
    alice.serious_cases = 0;
    alice.sick_months = 0;
    alice.sick_pay_percent = 70;
    alice.total_sick_pay = 0;
    alice.lost_salary = 0;
    alice.cold_cost = 2000;
    alice.serious_cost = 15000;
    alice.treatment_cost = 0;
    alice.illness_damage = 0;
    alice.total_treatment = 0;
    alice.missed_treatments = 0;

    alice.has_chronic_disease = false;
    alice.medicine_cost = 1800;
    alice.total_medicine = 0;
    alice.missed_medicine = 0;

    alice.has_insurance = false;
    alice.coverage = 80;
    alice.insurance_cost = 3000;
    alice.insurance_months = 0;
    alice.total_insurance = 0;
    alice.total_covered = 0;
    alice.medical_nds = 10;
    alice.service_nds = 20;

    alice.stress = 10;
    alice.max_stress = 10;
    alice.high_stress_months = 0;
    alice.psychologist_cost = 3500;
    alice.psychologist_visits = 0;
    alice.total_psychologist = 0;

    alice.took_vacation = false;
    alice.vacations = 0;
    alice.min_vacation_cost = 30000;
    alice.max_vacation_cost = 100000;
    alice.total_vacation = 0;

    alice.is_smoking = false;
    alice.smoking_expense = 4000;
    alice.smoking_months = 0;
    alice.times_quit = 0;
    alice.total_smoking = 0;

    alice.goes_to_gym = false;
    alice.gym_expense = 2300;
    alice.gym_months = 0;
    alice.total_gym = 0;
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


void alice_change_stress(int change) {
    alice.stress += change;

    if (alice.stress < 0) {
        alice.stress = 0;
    }
    if (alice.stress > 100) {
        alice.stress = 100;
    }
    if (alice.stress > alice.max_stress) {
        alice.max_stress = alice.stress;
    }
}


void alice_change_health(int change) {
    if (!alice.is_alive) {
        return;
    }

    alice.health += change;

    if (alice.health > 100) {
        alice.health = 100;
    }
    if (alice.health <= 0) {
        alice.health = 0;
        alice.is_alive = false;
    }
}


// Каждый месяц проверяем риск новой болезни до начисления зарплаты.
int alice_disease_chance() {
    int risk = 5;

    if (alice.stress > 70) {
        risk += 12;
    }
    if (alice.is_smoking) {
        risk += 5;
    }
    if (alice.health < 50) {
        risk += 5;
    }

    return risk;
}


void alice_disease() {
    alice.is_sick = chance(alice_disease_chance());
    alice.treatment_cost = 0;
    alice.illness_damage = 0;

    if (!alice.is_sick) {
        return;
    }

    alice_change_stress(10);

    if (chance(25)) {
        ++alice.serious_cases;
        alice.treatment_cost = alice.serious_cost;
        alice.illness_damage = 20;

        if (!alice.has_chronic_disease and chance(20)) {
            alice.has_chronic_disease = true;
        }
    }
    else {
        ++alice.colds;
        alice.treatment_cost = alice.cold_cost;
        alice.illness_damage = 5;
    }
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
        alice_change_stress(25);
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
            alice_change_stress(-10);
        }
        alice.next_review += 12;
    }

    RUB income = alice.salary;
    if (alice.is_sick) {
        income = (alice.salary * alice.sick_pay_percent + 50) / 100;
        ++alice.sick_months;
        alice.total_sick_pay += income;
        alice.lost_salary += alice.salary - income;
    }

    alice_receive_income(income);
    ++alice.months_at_job;
    ++alice.months_worked;
}


// Проценты за один месяц начисляются только на остаток основного долга.
// Например, при 9 процентах годовых с 100000 рублей получится 750 рублей.
RUB mortgage_interest(RUB debt) {
    return (debt * alice.mortgage_rate + 600) / 1200;
}


// Делим долг на равные части, округляя платёж вверх до рубля.
RUB mortgage_part(RUB debt) {
    return (debt + alice.mortgage_term - 1) / alice.mortgage_term;
}


RUB mortgage_principal_due() {
    RUB due = alice.overdue_principal + alice.monthly_principal;

    // Последний платёж может быть меньше обычного.
    if (due > alice.mortgage_debt) {
        due = alice.mortgage_debt;
    }

    return due;
}


RUB housing_bill() {
    if (alice.is_renting) {
        return alice.rent + alice.rent_debt;
    }

    if (alice.mortgage_debt == 0) {
        return 0;
    }

    RUB interest = mortgage_interest(alice.mortgage_debt);
    return mortgage_principal_due() + interest + alice.overdue_interest;
}


// Списываем только доступную сумму. Остаток счёта переносится на следующий месяц.
RUB alice_pay_housing(RUB amount) {
    RUB paid = amount;
    if (paid > alice.cash) {
        paid = alice.cash;
    }

    alice.cash -= paid;
    alice.expense_year += paid;
    alice.housing_year += paid;
    return paid;
}


void alice_rent() {
    ++alice.months_rented;

    RUB bill = alice.rent + alice.rent_debt;
    RUB paid = alice_pay_housing(bill);

    alice.total_rent += paid;
    alice.rent_debt = bill - paid;

    if (alice.rent_debt > 0) {
        ++alice.late_rent_months;
    }
}


void alice_mortgage() {
    if (alice.mortgage_debt == 0) {
        return;
    }

    ++alice.mortgage_months;

    // Сначала платим проценты, включая оставшиеся с прошлого месяца.
    RUB interest = mortgage_interest(alice.mortgage_debt);
    interest += alice.overdue_interest;

    RUB paid_interest = alice_pay_housing(interest);
    alice.total_interest += paid_interest;
    alice.overdue_interest = interest - paid_interest;

    // Затем погашаем основной долг.
    RUB principal = mortgage_principal_due();
    RUB paid_principal = alice_pay_housing(principal);

    alice.total_principal += paid_principal;
    alice.mortgage_debt -= paid_principal;

    // Просроченная часть уже входит в остаток долга.
    alice.overdue_principal = principal - paid_principal;

    if (alice.overdue_principal > 0 or alice.overdue_interest > 0) {
        ++alice.late_mortgage_months;
    }

    if (alice.mortgage_debt == 0) {
        alice.payoff_month = alice.months_lived + 1;
    }
}


void alice_housing() {
    if (alice.is_renting) {
        alice_rent();
    }
    else {
        alice_mortgage();
    }
}


RUB first_payment(RUB loan) {
    return mortgage_part(loan) + mortgage_interest(loan);
}


// Берём расходы зимнего месяца, чтобы в запас входило отопление.
RUB alice_required_reserve(RUB loan) {
    RUB monthly = living_cost(1);
    monthly += pet_monthly_cost(alice.has_dog, alice.has_cat);
    monthly += first_payment(loan);
    if (alice.has_chronic_disease) {
        monthly += alice.medicine_cost;
    }

    RUB reserve = monthly * 3;

    // Добавляем осмотры, которые попадут в ближайшие три месяца.
    int last_month = alice.months_lived + 1 + 3;
    if (alice.has_dog and alice.dog_next_visit <= last_month) {
        reserve += pet_price(alice.vet_price);
    }
    if (alice.has_cat and alice.cat_next_visit <= last_month) {
        reserve += pet_price(alice.vet_price);
    }

    return reserve;
}


bool alice_can_buy_flat(RUB deposit, RUB loan) {
    if (!alice.is_renting or !alice.has_job) {
        return false;
    }

    if (alice.rent_debt > 0 or alice.unpaid_bills > alice.unpaid_at_start) {
        return false;
    }

    RUB reserve = alice_required_reserve(loan);
    return alice.cash >= deposit + reserve;
}


// Покупку оформляем в конце последнего оплаченного месяца аренды.
// Первый платёж по ипотеке будет в следующем месяце.
void alice_buy_flat(int year, int month) {
    if (!alice.is_renting) {
        return;
    }

    RUB deposit = (alice.flat_price * alice.deposit_percent + 50) / 100;
    RUB loan = alice.flat_price - deposit;

    if (!alice_can_buy_flat(deposit, loan)) {
        return;
    }

    alice.down_payment = alice_pay_housing(deposit);
    alice.is_renting = false;
    alice.purchase_month = month;
    alice.purchase_year = year;
    alice.purchase_price = alice.flat_price;

    // Банк переводит заём продавцу напрямую.
    alice.original_loan = loan;
    alice.mortgage_debt = loan;
    alice.monthly_principal = mortgage_part(loan);
}


void alice_side_job(int month) {
    RUB bills = living_cost(month);
    bills += housing_bill();
    bills += pet_monthly_cost(alice.has_dog, alice.has_cat);

    if (alice.has_dog and alice.months_lived + 1 >= alice.dog_next_visit) {
        bills += pet_price(alice.vet_price);
    }
    if (alice.has_cat and alice.months_lived + 1 >= alice.cat_next_visit) {
        bills += pet_price(alice.vet_price);
    }

    // Подработка длится один месяц. В следующем месяце ищем снова.
    alice.has_side_job = false;
    if (!alice.is_sick and alice.cash < bills and chance(60)) {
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
    if (alice.rent_debt > 0 or alice.overdue_principal > 0 or alice.overdue_interest > 0) {
        return false;
    }
    reserve += housing_bill();
    if (alice.has_chronic_disease) {
        reserve += alice.medicine_cost;
    }
    reserve += alice.treatment_cost;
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
        alice_change_health(-12);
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
        alice_change_health(-4);
    }
}


// Покупки для здоровья и отдыха учитываем в общих расходах один раз.
// Цены уже включают НДС. Сумму налога выделяем из оплаченной части.
bool alice_pay_for_health(RUB price, int nds) {
    if (alice.cash < price) {
        return false;
    }

    alice.cash -= price;
    alice.expense_year += price;
    alice.nds_year += calculate_nds(price, nds);
    return true;
}


RUB alice_medical_share(RUB price) {
    if (!alice.has_insurance) {
        return price;
    }

    RUB covered = (price * alice.coverage + 50) / 100;
    return price - covered;
}


void alice_treatment() {
    if (!alice.is_sick) {
        return;
    }

    // Подводим итоги болезни после начисления больничного.
    int damage = alice.illness_damage;
    RUB price = alice_medical_share(alice.treatment_cost);
    if (alice_pay_for_health(price, alice.medical_nds)) {
        alice.total_treatment += price;
        alice.total_covered += alice.treatment_cost - price;
    }
    else {
        ++alice.missed_treatments;
        alice.unpaid_bills += price;
        damage += 10;
    }
    alice_change_health(-damage);
}


void alice_medicine() {
    if (!alice.has_chronic_disease) {
        return;
    }

    RUB price = alice_medical_share(alice.medicine_cost);
    if (alice_pay_for_health(price, alice.medical_nds)) {
        alice.total_medicine += price;
        alice.total_covered += alice.medicine_cost - price;
    }
    else {
        ++alice.missed_medicine;
        alice.unpaid_bills += price;
        alice_change_health(-5);
    }
}


// Эта сумма нужна на следующий месяц после оплаты текущих счетов.
// Лекарства закладываем по полной цене на случай отказа от страховки.
RUB alice_month_reserve() {
    RUB reserve = living_cost(1) + housing_bill();
    reserve += pet_monthly_cost(alice.has_dog, alice.has_cat);

    if (alice.has_chronic_disease) {
        reserve += alice.medicine_cost;
    }

    if (alice.has_dog and alice.dog_next_visit <= alice.months_lived + 2) {
        reserve += pet_price(alice.vet_price);
    }
    if (alice.has_cat and alice.cat_next_visit <= alice.months_lived + 2) {
        reserve += pet_price(alice.vet_price);
    }

    return reserve;
}


bool alice_has_money_for(RUB price) {
    if (alice.unpaid_bills > alice.unpaid_at_start) {
        return false;
    }

    if (alice.rent_debt > 0 or alice.overdue_principal > 0 or alice.overdue_interest > 0) {
        return false;
    }

    return alice.cash >= price + alice_month_reserve();
}


// Полис на следующий месяц покупаем заранее.
// Сегодняшние расходы покрывает полис, оплаченный в прошлом месяце.
void alice_insurance() {
    bool renew = alice.has_insurance;
    alice.has_insurance = false;

    if (!alice_has_money_for(alice.insurance_cost)) {
        return;
    }

    if (!renew and !alice.has_chronic_disease) {
        if (alice.cash < 3 * alice_month_reserve() or !chance(10)) {
            return;
        }
    }

    if (alice_pay_for_health(alice.insurance_cost, alice.service_nds)) {
        alice.has_insurance = true;
        alice.total_insurance += alice.insurance_cost;
        ++alice.insurance_months;
    }
}


void alice_financial_stress() {
    if (alice.has_job and alice.has_side_job) {
        alice_change_stress(5);
    }

    if (alice.overdue_principal > 0 or alice.overdue_interest > 0) {
        alice_change_stress(15);
    }
    if (alice.rent_debt > 0) {
        alice_change_stress(10);
    }
    if (alice.unpaid_bills > alice.unpaid_at_start) {
        alice_change_stress(8);
    }

    if (alice.has_dog) {
        alice_change_stress(-2);
    }
    if (alice.has_cat) {
        alice_change_stress(-2);
    }
}


void alice_psychologist() {
    if (alice.stress < 40 or alice.cash < alice.psychologist_cost + alice.food_expense) {
        return;
    }

    if (alice_pay_for_health(alice.psychologist_cost, alice.service_nds)) {
        ++alice.psychologist_visits;
        alice.total_psychologist += alice.psychologist_cost;
        alice_change_stress(-15);
    }
}


void alice_vacation(int month) {
    if (alice.took_vacation or alice.is_sick or !alice.has_job) {
        return;
    }

    // Летом шанс поездки выше. При сильном стрессе отдых возможен весь год.
    if (month >= 6 and month <= 8) {
        if (!chance(35)) {
            return;
        }
    }
    else if (alice.stress <= 70 or !chance(20)) {
        return;
    }

    RUB cost = get_random_int(alice.min_vacation_cost, alice.max_vacation_cost);
    // Для поездки оставляем запас на три месяца обязательных расходов.
    if (!alice_has_money_for(cost) or alice.cash < cost + 3 * alice_month_reserve()) {
        return;
    }

    if (alice_pay_for_health(cost, alice.service_nds)) {
        alice.took_vacation = true;
        ++alice.vacations;
        alice.total_vacation += cost;
        alice_change_health(10);
        alice_change_stress(-35);
    }
}


void alice_gym() {
    if (alice.is_sick or !alice_has_money_for(alice.gym_expense) or
        alice.cash < 2 * alice_month_reserve() + alice.gym_expense) {
        alice.goes_to_gym = false;
        return;
    }

    if (!alice.goes_to_gym and !chance(12)) {
        return;
    }

    if (alice_pay_for_health(alice.gym_expense, alice.service_nds)) {
        alice.goes_to_gym = true;
        ++alice.gym_months;
        alice.total_gym += alice.gym_expense;
        alice_change_health(2);
        alice_change_stress(-3);
    }
}


void alice_smoking() {
    if (alice.is_smoking) {
        int quit_chance = 5;
        if (alice.goes_to_gym) {
            quit_chance = 25;
        }

        if (chance(quit_chance)) {
            alice.is_smoking = false;
            ++alice.times_quit;
            return;
        }
    }
    else if (alice.stress >= 60 and chance(20)) {
        alice.is_smoking = true;
    }

    if (!alice.is_smoking) {
        return;
    }

    if (alice_pay_for_health(alice.smoking_expense, alice.service_nds)) {
        ++alice.smoking_months;
        alice.total_smoking += alice.smoking_expense;
        alice_change_health(-3);
    }
}


void alice_recovery() {
    if (alice.stress > 90) {
        ++alice.high_stress_months;
        alice_change_health(-5);
        return;
    }

    if (alice.is_sick or alice.is_smoking or alice.stress > 70) {
        return;
    }

    if (alice.unpaid_bills == alice.unpaid_at_start) {
        alice_change_health(1);
    }
}


void alice_health_and_rest(bool last_month, int month) {
    alice_treatment();
    if (!alice.is_alive) {
        return;
    }

    alice_medicine();
    if (!alice.is_alive) {
        return;
    }

    alice_financial_stress();

    if (!last_month) {
        alice_insurance();
    }

    alice_psychologist();
    alice_vacation(month);
    alice_gym();
    alice_smoking();
    alice_recovery();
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

    alice.cold_cost = round(alice.cold_cost * price_growth);
    alice.serious_cost = round(alice.serious_cost * price_growth);
    alice.medicine_cost = round(alice.medicine_cost * price_growth);
    alice.insurance_cost = round(alice.insurance_cost * price_growth);
    alice.psychologist_cost = round(alice.psychologist_cost * price_growth);
    alice.min_vacation_cost = round(alice.min_vacation_cost * price_growth);
    alice.max_vacation_cost = round(alice.max_vacation_cost * price_growth);
    alice.smoking_expense = round(alice.smoking_expense * price_growth);
    alice.gym_expense = round(alice.gym_expense * price_growth);

    if (alice.is_renting) {
        alice.rent = round(alice.rent * price_growth);
        alice.flat_price = round(alice.flat_price * price_growth);
    }

    alice.starting_salary = round(alice.starting_salary * salary_growth);
    alice.side_salary = round(alice.side_salary * salary_growth);
    alice.salary = round(alice.salary * salary_growth);
}


void alice_table_header() {
    cout << "\nAlice's life simulation\n";
    cout << "Initial cash: " << alice.start_cash << " RUB\n\n";
    cout << "Year\tEarned\tSpent\tHousing\tCash\tNDFL\tVAT\tHealth\tStress\tAlive\n";
}


void alice_print_status() {
    cout << alice.health << "\t";
    cout << alice.stress << "\t";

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
    cout << alice.housing_year << "\t";
    cout << alice.cash << "\t";
    cout << alice.ndfl_year << "\t";
    cout << alice.nds_year << "\t";
    alice_print_status();

    // Начинаем считать доходы и расходы следующего года.
    alice.housing_year = 0;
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

        if (month == 1) {
            alice.took_vacation = false;
        }

        alice_check_job();
        alice_disease();

        alice_salary();
        alice.unpaid_at_start = alice.unpaid_bills;
        alice_side_job(month);
        alice_food();
        if (alice.is_alive) {
            alice_utilities(month);
        }

        if (alice.is_alive) {
            alice_housing();
            alice_adopt_pets();
            alice_feed_pets();
            alice_vet_visits();

            bool last_month = year == end_year and month + 1 == end_month;
            alice_health_and_rest(last_month, month);
        }

        if (alice.is_alive) {
            alice_buy_flat(year, month);
        }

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


RUB total_housing_cost() {
    RUB total = alice.total_rent + alice.down_payment;
    total += alice.total_principal + alice.total_interest;
    return total;
}


void alice_print_rent() {
    cout << "\n--- Rent ---\n";
    cout << "Months rented: " << alice.months_rented << "\n";
    cout << "Rent paid: " << alice.total_rent << " RUB\n";
    cout << "Months with rent arrears: " << alice.late_rent_months << "\n";
    cout << "Rent still due: " << alice.rent_debt << " RUB\n";
}


void alice_print_flat() {
    cout << "\n--- Flat ---\n";

    if (alice.is_renting) {
        cout << "Alice is renting a flat.\n";
        return;
    }

    cout << "Purchase date (month/year): ";
    cout << alice.purchase_month << "/" << alice.purchase_year << "\n";
    cout << "Purchase price: " << alice.purchase_price << " RUB\n";
    cout << "Down payment: " << alice.down_payment << " RUB\n";
    cout << "Original loan: " << alice.original_loan << " RUB\n";
}


void alice_print_mortgage() {
    if (alice.is_renting) {
        return;
    }

    cout << "\n--- Mortgage ---\n";
    cout << "Term in months: " << alice.mortgage_term << "\n";
    cout << "Annual rate in percent: " << alice.mortgage_rate << "\n";
    cout << "Months since purchase: " << alice.mortgage_months << "\n";
    cout << "Principal paid: " << alice.total_principal << " RUB\n";
    cout << "Interest paid: " << alice.total_interest << " RUB\n";
    cout << "Months with overdue payments: " << alice.late_mortgage_months << "\n";

    if (alice.mortgage_debt == 0) {
        cout << "Mortgage paid off in simulation month " << alice.payoff_month << "\n";
        return;
    }

    cout << "Remaining principal: " << alice.mortgage_debt << " RUB\n";
    cout << "Overdue part of principal: " << alice.overdue_principal << " RUB\n";
    cout << "Unpaid interest: " << alice.overdue_interest << " RUB\n";

    RUB debt = alice.mortgage_debt + alice.overdue_interest;
    cout << "Total mortgage debt: " << debt << " RUB\n";
    cout << "Next payment including arrears: " << housing_bill() << " RUB\n";
}


void alice_print_housing() {
    alice_print_rent();
    alice_print_flat();
    alice_print_mortgage();

    cout << "\nHousing payments including rent: ";
    cout << total_housing_cost() << " RUB\n";
}


void alice_print_health() {
    cout << "\n--- Health and sick leave ---\n";
    cout << "Colds: " << alice.colds << "\n";
    cout << "Serious illnesses: " << alice.serious_cases << "\n";
    cout << "Paid sick months: " << alice.sick_months << "\n";
    cout << "Sick pay before tax: " << alice.total_sick_pay << " RUB\n";
    cout << "Salary lost before tax: " << alice.lost_salary << " RUB\n";

    if (alice.has_chronic_disease) {
        cout << "Chronic illness: Yes\n";
    }
    else {
        cout << "Chronic illness: No\n";
    }

    cout << "Missed treatments: " << alice.missed_treatments << "\n";
    cout << "Months without required medicine: " << alice.missed_medicine << "\n";
    cout << "Treatment paid by Alice: " << alice.total_treatment << " RUB\n";
    cout << "Medicine paid by Alice: " << alice.total_medicine << " RUB\n";
    cout << "Months of insurance purchased: " << alice.insurance_months << "\n";
    cout << "Insurance premiums: " << alice.total_insurance << " RUB\n";
    cout << "Paid by insurer: " << alice.total_covered << " RUB\n";
}


void alice_print_lifestyle() {
    cout << "\n--- Stress and lifestyle ---\n";
    cout << "Final stress: " << alice.stress << "/100\n";
    cout << "Highest stress: " << alice.max_stress << "/100\n";
    cout << "Months ending above 90: " << alice.high_stress_months << "\n";
    cout << "Psychologist visits: " << alice.psychologist_visits << "\n";
    cout << "Psychologist fees: " << alice.total_psychologist << " RUB\n";
    cout << "Vacations: " << alice.vacations << "\n";
    cout << "Vacation expenses: " << alice.total_vacation << " RUB\n";
    cout << "Gym months: " << alice.gym_months << "\n";
    cout << "Gym fees: " << alice.total_gym << " RUB\n";
    cout << "Months buying cigarettes: " << alice.smoking_months << "\n";
    cout << "Times Alice quit smoking: " << alice.times_quit << "\n";
    cout << "Smoking expenses: " << alice.total_smoking << " RUB\n";
}


void alice_print_results() {
    cout << "Total" << "\t";
    cout << alice.total_income << "\t";
    cout << alice.total_expense << "\t";
    cout << total_housing_cost() << "\t";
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
    cout << "Unpaid bills excluding housing: " << alice.unpaid_bills << " RUB\n";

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
    alice_print_housing();
    alice_print_health();
    alice_print_lifestyle();
    return 0;
}
