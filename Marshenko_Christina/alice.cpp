#include <stdio.h>
#include <stdlib.h>
#include <random>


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
    int family_type;

    int social_level;
    RUB socialization_expense;
    int popularity;           
    string popularity_source; 
    RUB reputation_expense;   
    bool has_public_scandal;

    bool has_partner;
    int partner_months;
    RUB relationship_expense;

    bool is_married;
    int marriage_months;
    RUB wedding_cost;

    bool on_maternity_leave;
    int maternity_months;
    RUB partner_salary;

    bool has_child;
    int child_age_months;
    RUB child_expense;
    double inflation_child;

    bool is_studying;
    RUB education_cost;
    bool education_is_free;
    int exam_score;

    bool has_job;
    bool has_second_job;
    string job_title;
    int years_at_current_job;
    bool is_seeking_new_job;
    RUB salary;
    RUB salary_cap;
    RUB salary_second_job;
    RUB cash;
    int work_experience;
    bool has_credit;
    RUB credit_amount;
    RUB monthly_payment;

    bool owns_pvz;
    RUB pvz_monthly_income;
    int pvz_months_active;
    RUB pvz_rent_cost;      
    bool pvz_is_profitable;

    bool has_savings_account;
    RUB savings_balance;
    double savings_interest_rate;
    RUB savings_monthly_deposit;

    bool has_investments;
    RUB investment_balance;
    double investment_return_rate;
    int investment_months_active;
    bool investment_is_profitable;

    bool is_renting;
    RUB rent_expense;
    bool has_mortgage;
    bool mortgage_was_taken;
    RUB mortgage_debt;
    RUB mortgage_payment;
    int mortgage_paid_year;
    RUB housing_expense;
    double inflation_housing;
    double inflation_utility;

    int health;
    RUB treatment_cost;
    double inflation_medical;
    RUB chronic_cost;
    int stress;
    bool took_vacation_this_year;
    bool visits_psychologist;
    RUB psychologist_cost;
    int bad_habit_level;
    string bad_habit_type;
    RUB bad_habit_monthly_cost;

    RUB ndfl_paid_year;
    RUB ndfl_deductible_medical;
    RUB ndfl_deductible_psychologist;
    RUB ndfl_deductible_education;
    RUB ndfl_deductible_mortgage_principal;
    RUB ndfl_deductible_mortgage_interest;
    RUB ndfl_deductible_child;

    RUB food_expense;
    double inflation_food;

    bool has_car;
    RUB car_expense;
    RUB car_monthly_expense;
    RUB car_repair_cost;
    int car_last_repair_month;

    bool has_pet;
    string pet_type;
    int pet_age_months;
    int pet_max_age_months;
    RUB pet_expense;
};


struct Person alice;

void alice_init() {
    alice.birth_year = 2026;
    alice.birth_month = 9;
    alice.age = 0;
    alice.family_type = 0;

    alice.social_level = 50;
    alice.socialization_expense = 0;
    alice.popularity = 0;
    alice.popularity_source = "None";
    alice.reputation_expense = 0;
    alice.has_public_scandal = false;

    alice.has_partner = false;
    alice.partner_months = 0;
    alice.relationship_expense = 0;

    alice.is_married = false;
    alice.marriage_months = 0;
    alice.wedding_cost = 0;

    alice.on_maternity_leave = false;
    alice.maternity_months = 0;
    alice.partner_salary = 0;

    alice.has_child = false;
    alice.child_age_months = 0;
    alice.child_expense = 0;
    alice.inflation_child = 0.008;

    alice.is_studying = false;
    alice.education_cost = 0;
    alice.education_is_free = false;
    alice.exam_score = 0;

    alice.has_job = false;
    alice.has_second_job = false;
    alice.job_title = "Unemployed";
    alice.years_at_current_job = 0;
    alice.is_seeking_new_job = false;
    alice.salary = 0;
    alice.salary_cap = 0;
    alice.salary_second_job = 0;
    alice.cash = 0;
    alice.work_experience = 0;
    alice.has_credit = false;
    alice.credit_amount = 0;
    alice.monthly_payment = 0;

    alice.owns_pvz = false;
    alice.pvz_monthly_income = 0;
    alice.pvz_months_active = 0;
    alice.pvz_rent_cost = 25000;
    alice.pvz_is_profitable = false;

    alice.has_savings_account = false;
    alice.savings_balance = 0;
    alice.savings_interest_rate = 0.05;
    alice.savings_monthly_deposit = 0;

    alice.has_investments = false;
    alice.investment_balance = 0;
    alice.investment_return_rate = 0.0;
    alice.investment_months_active = 0;
    alice.investment_is_profitable = false;

    alice.is_renting = false;
    alice.rent_expense = 20000;
    alice.has_mortgage = false;
    alice.mortgage_was_taken = false;
    alice.mortgage_debt = 0;
    alice.mortgage_payment = 0;
    alice.mortgage_paid_year = 0;
    alice.housing_expense = 0;
    alice.inflation_housing = 0.01;
    alice.inflation_utility = 0.005;

    alice.health = 100;
    alice.treatment_cost = 5000;
    alice.inflation_medical = 0.01;
    alice.chronic_cost = 2000;
    alice.stress = 0;
    alice.took_vacation_this_year = false;
    alice.visits_psychologist = false;
    alice.psychologist_cost = 5000;
    alice.bad_habit_level = 0;
    alice.bad_habit_type = "None";
    alice.bad_habit_monthly_cost = 0;

    alice.ndfl_paid_year = 0;
    alice.ndfl_deductible_medical = 0;
    alice.ndfl_deductible_psychologist = 0;
    alice.ndfl_deductible_education = 0;
    alice.ndfl_deductible_mortgage_principal = 0;
    alice.ndfl_deductible_mortgage_interest = 0;
    alice.ndfl_deductible_child = 0;

    alice.food_expense = 0;
    alice.inflation_food = 0.001;

    alice.has_car = false;
    alice.car_expense = 0;
    alice.car_monthly_expense = 8000;
    alice.car_repair_cost = 0;
    alice.car_last_repair_month = 0;

    alice.has_pet = false;
    alice.pet_type = "";
    alice.pet_age_months = 0;
    alice.pet_max_age_months = 0;
    alice.pet_expense = 3000;
}


void randomize_birth() {
    int rand_val = get_random_int(0, 99);
    if (rand_val < 30) {
        alice.family_type = 3;
        alice.cash = 20000;
        printf("Year %d, Month %d: Alice was born into a average family. Initial capital: %llu RUB.\n", alice.birth_year, alice.birth_month, alice.cash);
    }
    else if (rand_val < 90) {
        alice.family_type = 2;
        alice.cash = 50000;
        printf("Year %d, Month %d: Alice was born into an wealthy family. Starting capital: %llu RUB.\n", alice.birth_year, alice.birth_month, alice.cash);
    }
    else {
        alice.family_type = 1;
        alice.cash = 200000;
        printf("Year %d, Month %d: Alice is the daughter of influential people. Starting capital: %llu RUB.\n", alice.birth_year, alice.birth_month, alice.cash);
    }
}


void alice_food(const int year, const int month) {
    if (alice.has_job or alice.is_renting) {
        alice.food_expense = 15000;
    }
    if (alice.cash >= alice.food_expense) {
        alice.cash -= alice.food_expense;
        alice.food_expense = alice.food_expense * (1.0 + alice.inflation_food);
    }
    else {
        alice.health -= 5;
        printf("Year %d, Month %d: Alice is starving. Health: %d \n", year, month, alice.health);
    }
}


void alice_utilities(const int year, const int month) {
    if (!alice.is_renting and !alice.has_mortgage and alice.age <= 18) {
        return;
    }

    RUB electricity = 3000;
    RUB water = 1500;
    RUB heating = 2000;
    RUB internet = 800;
    RUB phone = 600;

    if (month >= 10 or month <= 3) {
        heating *= 1.5;
    }
    else if (month >= 4 and month <= 5) {
        heating *= 0.7;
    }
    else {
        heating *= 1.2;
    }

    RUB total_utilities = electricity + water + heating + internet + phone;

    total_utilities = total_utilities * (1.0 + alice.inflation_utility);

    if (alice.cash >= total_utilities) {
        alice.cash -= total_utilities;

        if (chance(3)) {
            RUB repair_cost = get_random_int(2000, 10000);
            if (alice.cash >= repair_cost) {
                alice.cash -= repair_cost;
                printf("Year %d, Month %d: Emergency utility repair needed. Cost: %llu RUB.\n", year, month, repair_cost);
            }
            else {
                alice.stress += 5;
                printf("Year %d, Month %d: Can't afford emergency utility repair! Stress: %d\n", year, month, alice.stress);
            }
        }
    }
    else {
        alice.health -= 2;
        alice.stress += 8;
        printf("Year %d, Month %d: Can't pay utilities! Health: %d, Stress: %d\n", year, month, alice.health, alice.stress);
    }
}


void alice_salary(const int year, const int month) {

    if (!alice.has_job) {
        alice.salary = 0;
        if (alice.family_type == 3 and alice.age >= 16) {
            if (chance(70)) {
                alice.has_job = true;
                alice.salary = 20000;
                printf("Year %d, Month %d: Alice started working part-time. Salary: %llu RUB.\n", year, month, alice.salary);
            }
        }
        else if (alice.age >= 18) {
            alice.has_job = true;
            alice.salary = 50000;
            printf("Year %d, Month %d: Alice started her first serious job. Salary: %llu RUB.\n", year, month, alice.salary);
        }
    }
    if (!alice.has_second_job and alice.age >= 20 and alice.cash < 50000) {
        if (chance(30)) {
            alice.has_second_job = true;
            alice.salary_second_job = 30000;
            printf("Year %d, Month %d: Alice started her second job. Salary: %llu RUB.\n", year, month, alice.salary_second_job);
        }
    }
    if (alice.has_job and !alice.on_maternity_leave) {
        alice.cash += alice.salary;
        ++alice.work_experience;
        RUB ndfl_from_salary = alice.salary * 0.13;
        alice.ndfl_paid_year += ndfl_from_salary;
    }
    if (alice.has_second_job and !alice.on_maternity_leave) {
        alice.cash += alice.salary_second_job;
        RUB ndfl_from_second = alice.salary_second_job * 0.13;
        alice.ndfl_paid_year += ndfl_from_second;
        ++alice.work_experience;
    }
}


void alice_pvz_business(const int year, const int month) {
    if (!alice.owns_pvz and alice.on_maternity_leave and alice.partner_salary > 60000) {
        if (chance(8)) { 
            RUB startup_cost = get_random_int(250000, 450000); 

            if (alice.cash >= startup_cost + alice.pvz_rent_cost * 2) {
                alice.cash -= startup_cost;

                bool hired_staff = chance(40);
                RUB staff_salary;
                string setup_msg;

                if (hired_staff) {
                    staff_salary = 30000;
                    setup_msg = "with hired staff";
                }
                else {
                    staff_salary = 0;
                    setup_msg = "managing personally";
                }

                alice.owns_pvz = true;
                alice.pvz_months_active = 0;
                alice.pvz_rent_cost += staff_salary; 

                alice.stress += 10; 

                printf("Year %d, Month %d: Alice opened PVZ during maternity leave (%s)! Cost: %llu RUB.\n", year, month, setup_msg.c_str(), startup_cost);
            }
        }
    }

    if (!alice.owns_pvz and alice.has_job and alice.salary < 50000 and !alice.has_credit) {
        if (chance(2)) {
            RUB loan_amount = get_random_int(400000, 700000);
            RUB startup_cost = get_random_int(300000, 600000);

            if (loan_amount >= startup_cost + alice.pvz_rent_cost) {
                alice.cash += loan_amount;
                alice.cash -= startup_cost;

                alice.has_credit = true;
                alice.credit_amount = loan_amount;
                alice.monthly_payment = loan_amount / 36;

                alice.has_job = false;
                alice.job_title = "PVZ Owner";
                alice.salary = 0;
                alice.owns_pvz = true;
                alice.pvz_months_active = 0;
                alice.stress += 30;

                printf("Year %d, Month %d: Alice took risky loan (%llu RUB) for PVZ! Stress +30.\n", year, month, loan_amount);
            }
        }
    }

    if (!alice.owns_pvz and alice.has_job and alice.salary > 80000 and alice.cash > 500000) {
        if (chance(5)) {
            RUB startup_cost = get_random_int(300000, 600000);

            if (alice.cash >= startup_cost + alice.pvz_rent_cost * 3) {
                alice.cash -= startup_cost;
                alice.has_job = false;
                alice.job_title = "PVZ Owner";
                alice.salary = 0;
                alice.owns_pvz = true;
                alice.pvz_months_active = 0;
                alice.stress += 20;

                printf("Year %d, Month %d: Alice quit job and opened PVZ safely! Cost: %llu RUB.\n", year, month, startup_cost);
            }
        }
    }

    if (alice.owns_pvz) {
        ++alice.pvz_months_active;

        RUB base_income = 40000;
        if (month == 9 or month == 12) base_income *= 2;
        else if (month == 1 or month == 2) base_income *= 0.7;
        if (alice.popularity_source == "Neighborhood" and alice.popularity > 60) base_income *= 1.2;

        if (alice.health < 60) base_income *= 0.8;
        if (alice.health < 40) base_income *= 0.5;

        alice.pvz_monthly_income = base_income;
        RUB net_profit = alice.pvz_monthly_income - alice.pvz_rent_cost;

        if (net_profit > 0) {
            alice.cash += net_profit;
            alice.pvz_is_profitable = true;
            alice.stress -= 2;
        }
        else {
            alice.pvz_is_profitable = false;
            alice.stress += 5;
            printf("Year %d, Month %d: PVZ loss: %llu RUB. Stress +5.\n", year, month, net_profit);
        }

        int fail_chance = 10;
        if (alice.has_credit) fail_chance = 15;
        if (alice.on_maternity_leave) fail_chance = 5; 

        if (!alice.pvz_is_profitable and alice.pvz_months_active > 12 and chance(fail_chance)) {
            alice.owns_pvz = false;
            alice.job_title = "Unemployed";
            alice.stress += 20;
            printf("Year %d, Month %d: PVZ closed! Debt remains if any. Stress +20.\n", year, month);
        }
    }
}


void alice_career_progression(const int year, const int month) {
    if (!alice.has_job or alice.on_maternity_leave) return;

    ++alice.years_at_current_job;

    bool can_promote = false;
    string new_title = "";
    RUB raise_amount = 0;

    if (alice.job_title == "Junior Specialist" and alice.years_at_current_job >= 2 and (alice.education_is_free or !alice.is_studying and chance(20))) {
        can_promote = true;
        alice.salary_cap = 70000;
        new_title = "Middle Specialist";
        raise_amount = get_random_int(8000, 15000);
    }

    else if (alice.job_title == "Middle Specialist" and alice.years_at_current_job >= 3 and alice.social_level > 60 and chance(15)) {
        can_promote = true;
        alice.salary_cap = 140000;
        new_title = "Senior Specialist";
        raise_amount = get_random_int(12000, 25000);
    }

    else if (alice.job_title == "Senior Specialist" and alice.years_at_current_job >= 4 and !alice.has_second_job and chance(10)) {
        can_promote = true;
        alice.salary_cap = 200000;
        new_title = "Team Lead";
        raise_amount = get_random_int(20000, 40000);
    }

    if (can_promote) {
        alice.salary += raise_amount;

        if (alice.salary > alice.salary_cap) {
            alice.salary = alice.salary_cap;
        }

        alice.job_title = new_title;
        alice.years_at_current_job = 0;
        printf("Year %d, Month %d: Promoted to %s! Salary %llu RUB.\n", year, month, new_title.c_str(), alice.salary);
        return;
    }

    if (alice.years_at_current_job >= 3 and !alice.is_seeking_new_job) {
        if (chance(15)) {
            alice.is_seeking_new_job = true;
            printf("Year %d, Month %d: Alice started looking for a new job.\n", year, month);
        }
    }

    if (alice.is_seeking_new_job) {
        int offer_chance = 5;

        if (!alice.is_studying and alice.exam_score >= 40) offer_chance += 10;
        if (alice.social_level > 50) offer_chance += 5;
        if (alice.stress < 40) offer_chance += 3;
        if (alice.popularity > 50) offer_chance += 10;

        if (chance(offer_chance)) {
            RUB new_salary = alice.salary * (1.0 + get_random_int(10, 30) / 100.0);
            alice.salary = new_salary;
            alice.years_at_current_job = 0;
            alice.is_seeking_new_job = false;

            alice.stress += get_random_int(5, 15);
            printf("Year %d, Month %d: Changed job! New salary: %llu RUB. Adaptation stress applied.\n", year, month, new_salary);
        }
    }
}


void alice_exams(const int year, const int month) {
    if (alice.age == 18 and month == 6) {
        int base_score = 50;
        if (alice.family_type == 1) base_score += 20;
        else if (alice.family_type == 2) base_score += 10;
        base_score += alice.social_level / 5;

        alice.exam_score = base_score + get_random_int(-15, 15);

        if (alice.exam_score < 0) alice.exam_score = 0;
        if (alice.exam_score > 100) alice.exam_score = 100;

        printf("Year %d, Month %d: Alice took exams. Score: %d\n", year, month, alice.exam_score);

        if (alice.exam_score >= 80) {
            alice.education_is_free = true;
            printf("Year %d, Month %d: Alice got a budget spot! Free education.\n", year, month);
        }
        else if (alice.exam_score >= 40) {
            alice.education_is_free = false;
            printf("Year %d, Month %d: Alice didn't get budget spot. Paid education only.\n", year, month);
        }
        else {
            alice.education_is_free = false;
            alice.is_studying = false;
            printf("Year %d, Month %d: Alice failed exams. No university this year.\n", year, month);
        }
    }
}


void alice_education(const int year, const int month) {
    if (!alice.is_studying and alice.age == 18 and month == 9 and alice.exam_score >= 40) {
        alice.is_studying = true;
        if (!alice.education_is_free) {
            alice.education_cost = get_random_int(100000, 300000);
            printf("Year %d, Month %d: Alice entered university (paid). Annual cost: %llu RUB.\n", year, month, alice.education_cost);
        }
        else {
            alice.education_cost = 0;
            printf("Year %d, Month %d: Alice entered university (budget). Free!\n", year, month);
        }
    }

    if (alice.is_studying and month == 9 and !alice.education_is_free) {
        if (alice.cash >= alice.education_cost) {
            alice.cash -= alice.education_cost;
            alice.ndfl_deductible_education += alice.education_cost;
            printf("Year %d, Month %d: Alice paid for education: %llu RUB.\n", year, month, alice.education_cost);
        }
        else {
            alice.is_studying = false;
            alice.stress += 10;
            printf("Year %d, Month %d: Alice can't afford education and dropped out. Stress: %d\n", year, month, alice.stress);
        }
    }

    if (alice.is_studying and alice.age == 22 and month == 6) {
        alice.is_studying = false;

        if (alice.has_job) {
            alice.salary += 15000;
        }

        printf("Year %d, Month %d: Alice graduated from university!\n", year, month);
    }
}


void alice_rent(const int year, const int month) {
    RUB base_rent_expense = 25000;
    if (alice.age > 18 and !alice.is_renting and !alice.mortgage_was_taken and !alice.has_mortgage) {
        if (alice.cash >= 12 * base_rent_expense) {
            alice.rent_expense = base_rent_expense;
            alice.cash -= alice.rent_expense;
            alice.is_renting = true;
            printf("Year %d, Month %d: Alice started living on her own.\n", year, month);
        }
    }
    else if (alice.is_renting) {
        if (alice.cash >= alice.rent_expense) {
            alice.cash -= alice.rent_expense;
            alice.rent_expense = alice.rent_expense * (1.0 + alice.inflation_housing);
        }
        else if (alice.is_renting and alice.cash < alice.rent_expense) {
            alice.stress += 5;
            alice.rent_expense = 0;
            alice.is_renting = false;
            printf("Year %d, Month %d: Alice ran out of money and moved back in with her parents. Stress: %d\n", year, month, alice.stress);
        }
    }
}


void alice_mortgage(const int year, const int month) {
    if (!alice.has_mortgage and alice.age > 25 and alice.cash >= 1100000 and !alice.mortgage_was_taken) {
        alice.cash -= 1000000;
        alice.mortgage_debt = 4000000;
        alice.mortgage_payment = 35000;
        alice.has_mortgage = true;
        alice.is_renting = false;
        printf("Year %d, Month %d: Alice took a mortgage! Initial debt: %llu RUB.\n", year, month, alice.mortgage_debt);
    }

    if (alice.has_mortgage) {
        if (alice.cash >= alice.mortgage_payment) {
            alice.cash -= alice.mortgage_payment;

            RUB interest_part = alice.mortgage_debt * 0.08 / 12;
            RUB principal_part = alice.mortgage_payment - interest_part;

            alice.ndfl_deductible_mortgage_principal += principal_part;
            alice.ndfl_deductible_mortgage_interest += interest_part;

            if (alice.mortgage_debt <= principal_part) {
                alice.mortgage_debt = 0;
                alice.mortgage_paid_year = year;
                printf("Year %d, Month %d: Alice fully paid off the mortgage!\n", year, month);
                alice.mortgage_was_taken = true;
                alice.has_mortgage = false;
            }
            else {
                alice.mortgage_debt -= principal_part;
            }
        }
        else {
            alice.mortgage_debt = alice.mortgage_debt * 1.02;
            printf("Year %d, Month %d: Alice missed mortgage payment. Debt increased!\n", year, month);
        }
    }
}


void alice_car(const int year, const int month) {
    int rand_val = get_random_int(0, 99);

    if (!alice.has_car and alice.has_job and alice.cash > 500000) {
        if (rand_val < 20) {
            int car_choice = get_random_int(0, 1);
            if (car_choice == 0) {
                alice.cash -= 300000;
                alice.has_car = true;
                alice.car_monthly_expense = 8000;
                printf("Year %d, Month %d: Alice bought a Renault Twingo\n", year, month);
            }
            else {
                alice.cash -= 450000;
                alice.has_car = true;
                alice.car_monthly_expense = 12000;
                printf("Year %d, Month %d: Alice bought a Suzuki Swift\n", year, month);
            }
        }
    }

    if (alice.has_car) {

        if (alice.cash >= alice.car_monthly_expense) {
            alice.cash -= alice.car_monthly_expense;
            alice.car_monthly_expense = (alice.car_monthly_expense * (1.0 + alice.inflation_utility));
        }
        else {
            int car_cost = 300000 * rand_val / 100;
            printf("Year %d, Month %d: Alice can't afford to keep the car and sells it for %d.\n", year, month, car_cost);
            alice.has_car = false;
            alice.cash += car_cost;
        }

        if (chance(2)) {
            RUB fine = get_random_int(500, 5000);
            if (alice.cash >= fine) {
                alice.cash -= fine;
                printf("Year %d, Month %d: Alice got a traffic fine: %llu RUB.\n", year, month, fine);
            }
            else {
                alice.stress += 3;
                printf("Year %d, Month %d: Alice got a fine but can't pay! Stress: %d\n", year, month, alice.stress);
            }
        }

        if (chance(5)) {
            RUB repair_cost = get_random_int(10000, 50000);
            if (alice.cash >= repair_cost) {
                alice.cash -= repair_cost;
                printf("Year %d, Month %d: Alice repaired her car. Cost: %llu RUB.\n", year, month, repair_cost);
            }
            else {
                alice.stress -= 5;
                printf("Year %d, Month %d: Alice can't afford car repair! Selling car. Stress: %d\n", year, month, alice.stress);
                alice.has_car = false;
                alice.cash += 150000;
            }
        }
    }
}


void alice_relationship(const int year, const int month) {
    if (!alice.has_partner and alice.age >= 18 and alice.social_level > 30) {
        if (chance(3)) {
            alice.has_partner = true;
            alice.partner_months = 0;
            printf("Year %d, Month %d: Alice started a relationship.\n", year, month);
        }
    }

    if (alice.has_partner) {
        alice.partner_months++;

        RUB date_cost = get_random_int(2000, 6000);

        if (alice.cash >= date_cost) {
            alice.cash -= date_cost;
            alice.relationship_expense = date_cost;
            alice.stress -= 2;
            alice.social_level += 1;
        }

        if (alice.social_level > 60) {
            alice.stress -= 1;
        }

        int breakup_chance = 2;
        if (alice.stress > 70) breakup_chance += 5;
        if (alice.cash < 10000) breakup_chance += 3;

        if (chance(breakup_chance)) {
            alice.has_partner = false;
            alice.partner_months = 0;
            alice.stress += 15;
            alice.social_level -= 10;
            printf("Year %d, Month %d: Alice broke up with her partner. Stress: %d\n", year, month, alice.stress);
        }
    }
}


void alice_marriage(const int year, const int month) {
    if (alice.has_partner and !alice.is_married and alice.partner_months >= 24) {
        if (chance(10)) {
            alice.wedding_cost = get_random_int(200000, 500000);
            if (alice.cash >= alice.wedding_cost) {
                alice.cash -= alice.wedding_cost;
                alice.is_married = true;
                alice.marriage_months = 0;
                printf("Year %d, Month %d: Alice got married! Wedding cost: %llu RUB.\n", year, month, alice.wedding_cost);
            }
            else {
                printf("Year %d, Month %d: Alice was proposed but can't afford wedding.\n", year, month);
            }
        }
    }

    if (alice.is_married) {
        alice.marriage_months++;
    }
}


void alice_child(const int year, const int month) {
    if (alice.has_partner and !alice.has_child and alice.age >= 22 and alice.partner_months >= 24) {
        int child_chance = 0;
        if (alice.is_married) {
            child_chance = 5;
        }
        else {
            child_chance = 1;
        }

        if (chance(child_chance)) {
            alice.has_child = true;
            alice.child_age_months = 0;
            alice.child_expense = 15000;
            printf("Year %d, Month %d: Alice had a child! Monthly expense: %llu RUB.\n", year, month, alice.child_expense);
        }
    }

    if (alice.has_child) {
        alice.child_age_months++;

        if (alice.child_age_months < 36) {
            alice.child_expense = 15000;
        }
        else if (alice.child_age_months < 84) {
            alice.child_expense = 20000;
        }
        else if (alice.child_age_months < 240) {
            alice.child_expense = 25000;
        }
        else {
            alice.child_expense = 0;
        }

        alice.child_expense = alice.child_expense * (1.0 + alice.inflation_child);

        if (alice.cash >= alice.child_expense) {
            alice.cash -= alice.child_expense;
            alice.ndfl_deductible_child += 1400;
        }
        else {
            alice.health -= 3;
            alice.stress += 5;
            printf("Year %d, Month %d: Alice can't afford child expenses. Health: %d, Stress: %d\n", year, month, alice.health, alice.stress);
        }

        alice.stress -= 1;
        if (alice.has_job and !alice.on_maternity_leave) {
            alice.stress += 2;
        }
    }
}


void alice_maternity(const int year, const int month) {
    if (alice.has_child and alice.is_married and !alice.on_maternity_leave and alice.child_age_months == 0) {
        if (chance(70)) {
            alice.on_maternity_leave = true;
            alice.maternity_months = 0;
            alice.partner_salary = get_random_int(60000, 120000);
            printf("Year %d, Month %d: Alice went on maternity leave. Partner salary: %llu RUB.\n", year, month, alice.partner_salary);
        }
    }

    if (alice.on_maternity_leave) {
        alice.maternity_months++;

        alice.cash += alice.partner_salary;
        RUB ndfl_from_partner = alice.partner_salary * 0.13;
        alice.ndfl_paid_year += ndfl_from_partner;

        int return_chance = 0;
        if (alice.maternity_months >= 18) {
            return_chance = 5;
        }
        if (alice.maternity_months >= 36) {
            return_chance = 30;
        }

        if (chance(return_chance)) {
            alice.on_maternity_leave = false;
            printf("Year %d, Month %d: Alice returned to work after maternity leave.\n", year, month);
        }
    }
}


void alice_socialization(const int year, const int month) {
    if (alice.age >= 16 and alice.cash > 5000) {
        RUB base_social = get_random_int(2000, 5000);
        if (alice.cash >= base_social) {
            alice.cash -= base_social;
            alice.socialization_expense = base_social;
            alice.social_level += get_random_int(1, 3);
        }
    }

    if (alice.has_pet) {
        alice.social_level += 1;
        alice.stress -= 1;
    }

    if (alice.family_type <= 2 and alice.age < 25) {
        alice.social_level += 1;
    }

    if (alice.social_level > 70 and alice.stress > 0) {
        alice.stress -= 1;
    }

    if (alice.social_level < 20) {
        alice.stress += 1;
    }

    if (alice.social_level < 0) {
        alice.social_level = 0;
    }
    if (alice.social_level > 100) {
        alice.social_level = 100;
    }
}


void alice_popularity_system(const int year, const int month) {
    if (alice.has_public_scandal) {
        alice.popularity -= get_random_int(15, 30);
        alice.stress += 10;
        printf("Year %d, Month %d: Public scandal aftermath! Popularity -%d. Stress +10.\n", year, month, get_random_int(15, 30));

        if (chance(10)) {
            alice.has_public_scandal = false;
            printf("Year %d, Month %d: Scandal faded from public memory.\n", year, month);
        }
    }

    if ((alice.job_title == "PVZ Owner" or alice.job_title == "Team Lead") and !alice.has_public_scandal) {
        int work_pop_chance = 10;
        if (alice.pvz_is_profitable) work_pop_chance += 15;
        if (alice.salary > 150000) work_pop_chance += 10;

        if (chance(work_pop_chance)) {
            alice.popularity += get_random_int(3, 8);
            alice.popularity_source = "Work";
            alice.reputation_expense = get_random_int(2000, 5000);

            if (alice.cash >= alice.reputation_expense) {
                alice.cash -= alice.reputation_expense;
                printf("Year %d, Month %d: Gained work popularity! Spent %llu RUB on networking.\n", year, month, alice.reputation_expense);
            }
            else {
                alice.popularity -= 2; 
                printf("Year %d, Month %d: Can't afford work networking. Popularity -2.\n", year, month);
            }
        }
    }

    if ((alice.is_renting or alice.mortgage_was_taken) and !alice.has_public_scandal) {
        if (chance(5)) {
            alice.popularity += get_random_int(2, 6);
            alice.popularity_source = "Neighborhood";
            alice.reputation_expense = get_random_int(1000, 3000);

            if (alice.cash >= alice.reputation_expense) {
                alice.cash -= alice.reputation_expense;
                printf("Year %d, Month %d: Gained neighborhood popularity! Spent %llu RUB on community events.\n", year, month, alice.reputation_expense);
            }
        }
    }

    if (alice.age < 35 and alice.social_level > 60 and !alice.has_public_scandal) {
        if (chance(8)) {
            alice.popularity += get_random_int(4, 10);
            alice.popularity_source = "Social Media";
            alice.reputation_expense = get_random_int(3000, 8000);

            if (alice.cash >= alice.reputation_expense) {
                alice.cash -= alice.reputation_expense;
                printf("Year %d, Month %d: Viral content! Social media popularity +. Spent %llu RUB.\n", year, month, alice.reputation_expense);
            }
        }
    }

    if (alice.popularity > 70 and alice.stress < 30 and chance(3)) {
        alice.has_public_scandal = true;
        alice.popularity -= 20;
        alice.stress += 15;
        printf("Year %d, Month %d: PUBLIC SCANDAL! Popularity -20. Stress +15.\n", year, month);
    }

    if (alice.popularity < 0) alice.popularity = 0;
    if (alice.popularity > 100) alice.popularity = 100;
}


void alice_disease(const int year, const int month) {
    if (alice.family_type == 3 and alice.age == 0 and chance(15)) {
        printf("Year %d, Month %d: Alice was born with a chronic illness. Monthly cost: %llu RUB. \n", year, month, alice.chronic_cost);
        if (alice.cash >= alice.chronic_cost) {
            alice.cash -= alice.chronic_cost;
        }
        else {
            alice.health -= 2;
            printf("Year %d, Month %d: Alice have a chronic illness but can't afford treatment. Health: %d\n", year, month, alice.health);
        }
    }

    if (chance(2)) {
        RUB cost = get_random_int(1000, 3000);
        if (alice.cash >= cost) {
            alice.cash -= cost;
            alice.health -= 1;
            printf("Year %d, Month %d: Alice got sick. Health: %d. Cost: %llu RUB.\n", year, month, alice.health, cost);
        }
        else {
            alice.health -= 20;
            printf("Year %d, Month %d: Alice got sick but can't afford treatment. Health: %d\n", year, month, alice.health);
        }
    }
    if (alice.age > 40 and chance(1) and alice.health < 50) {
        if (alice.cash >= alice.chronic_cost) {
            alice.cash -= alice.chronic_cost;
            alice.health -= 1;
            printf("Year %d, Month %d: Alice developed a chronic illness. Monthly cost: %llu RUB. Health: %d\n", year, month, alice.chronic_cost, alice.health);
        }
        else {
            alice.health -= 6;
            printf("Year %d, Month %d: Alice developed a chronic illness and can't afford it. Health: %d\n", year, month, alice.health);
        }
    }
}


void alice_treatment(const int year, const int month) {
    if (alice.health < 80) {
        int random_factor = get_random_int(100, 200);
        RUB actual_cost = (alice.treatment_cost * random_factor) / 100;

        bool parents_pay = (alice.age < 16);

        if (!parents_pay and alice.cash >= actual_cost) {
            alice.ndfl_deductible_medical += actual_cost;

            int health_restore = (actual_cost * 100) / alice.treatment_cost;
            alice.health += health_restore;
            if (alice.health > 100) alice.health = 100;

            alice.treatment_cost = alice.treatment_cost * (1.0 + alice.inflation_medical);

            if (parents_pay) {
                printf("Year %d, Month %d: Parents paid for Alice's treatment. Health restored to %d. Cost: %llu RUB.\n", year, month, alice.health, actual_cost);
            }
            else {
                printf("Year %d, Month %d: Alice visited a doctor. Health restored to %d. Cost: %llu RUB.\n", year, month, alice.health, actual_cost);
            }
        }
        else {
            alice.health -= 3;
            printf("Year %d, Month %d: Alice needs medical help but cannot afford it (%llu RUB needed). Health drops to %d.\n", year, month, actual_cost, alice.health);
        }
    }
}


void alice_health_insurance(const int year, const int month) {
    if (alice.age < 18) return;

    if (!alice.has_job) return;

    RUB insurance_cost = 5000;

    if (alice.cash >= insurance_cost) {
        alice.cash -= insurance_cost;

        if (chance(5)) {
            alice.health += 2;
            printf("Year %d, Month %d: Insurance covered a preventive checkup. Health +2.\n", year, month);
        }

        if (alice.health < 80 and chance(50)) {
            RUB saved = alice.treatment_cost / 2;
            alice.ndfl_deductible_medical += saved;
            printf("Year %d, Month %d: Insurance covered half of medical costs (%llu RUB saved).\n", year, month, saved);
        }
    }
    else {
        if (chance(10)) {
            printf("Year %d, Month %d: Alice couldn't afford health insurance this month.\n", year, month);
            alice.stress += 2;
        }
    }
}


void alice_stress(const int year, const int month) {
    if (alice.has_job and alice.work_experience > 12) {
        alice.stress += get_random_int(1, 3);
    }

    if (alice.has_second_job) {
        alice.stress += get_random_int(2, 5);
    }

    if (alice.has_credit or alice.has_mortgage) {
        alice.stress += get_random_int(1, 2);
    }

    if (alice.cash < 10000 and alice.age > 18) {
        alice.stress += 2;
    }

    if (alice.stress > 70) {
        alice.health -= 2;
        printf("Year %d, Month %d: High stress affecting health. Stress: %d, Health: %d\n", year, month, alice.stress, alice.health);
    }

    if (alice.stress > 90 and chance(10)) {
        alice.health -= 5;
        printf("Year %d, Month %d: Severe stress caused health problems! Health: %d\n", year, month, alice.health);
    }

    if (alice.cash > 50000 and alice.stress > 0) {
        alice.stress -= 1;
    }

    if (alice.stress < 0) alice.stress = 0;
    if (alice.stress > 100) alice.stress = 100;
}


void alice_psychologist(const int year, const int month) {
    if (!alice.visits_psychologist and alice.stress > 60 and alice.age > 18) {
        if (chance(20)) {
            alice.visits_psychologist = true;
            printf("Year %d, Month %d: Alice started seeing a psychologist. Cost: %llu RUB/month.\n", year, month, alice.psychologist_cost);
        }
    }

    if (alice.visits_psychologist) {
        if (alice.cash >= alice.psychologist_cost) {
            alice.cash -= alice.psychologist_cost;
            alice.ndfl_deductible_psychologist += alice.psychologist_cost;
            alice.stress -= get_random_int(10, 20);

            alice.psychologist_cost = alice.psychologist_cost * 1.0005;

            if (alice.stress < 30 and chance(30)) {
                alice.visits_psychologist = false;
                printf("Year %d, Month %d: Alice feels better and stopped seeing the psychologist.\n", year, month);
            }
        }
        else {
            alice.visits_psychologist = false;
            printf("Year %d, Month %d: Alice can't afford the psychologist anymore.\n", year, month);
        }
    }
}


void alice_bad_habits(const int year, const int month) {
    if (alice.age < 18) return;

    if (alice.bad_habit_level == 0 and (alice.stress > 60 or alice.social_level < 25)) {
        if (chance(3)) {
            int habit_roll = get_random_int(0, 2);
            if (habit_roll == 0) {
                alice.bad_habit_type = "Smoking";
                alice.bad_habit_monthly_cost = 3000;
            }
            else if (habit_roll == 1) {
                alice.bad_habit_type = "Alcohol";
                alice.bad_habit_monthly_cost = 5000;
            }
            else {
                alice.bad_habit_type = "Gaming";
                alice.bad_habit_monthly_cost = 2000;
            }
            alice.bad_habit_level = 1;
            printf("Year %d, Month %d: Alice started %s due to stress. Level: %d\n", year, month, alice.bad_habit_type.c_str(), alice.bad_habit_level);
        }
    }

    if (alice.bad_habit_level > 0) {
        RUB current_cost = alice.bad_habit_monthly_cost * alice.bad_habit_level;

        if (alice.cash >= current_cost) {
            alice.cash -= current_cost;
            alice.stress -= (alice.bad_habit_level * 2);
            alice.health -= (alice.bad_habit_level / 2 + 1);

            if (alice.stress > 70 and chance(10) and alice.bad_habit_level < 10) {
                alice.bad_habit_level++;
                printf("Year %d, Month %d: %s addiction worsened! Level: %d\n", year, month, alice.bad_habit_type.c_str(), alice.bad_habit_level);
            }
        }
        else {
            alice.stress += (alice.bad_habit_level * 3);
            alice.health -= 1;
            printf("Year %d, Month %d: Can't afford %s! Withdrawal symptoms. Stress: %d\n", year, month, alice.bad_habit_type.c_str(), alice.stress);
        }
    }

    if (alice.bad_habit_level > 0 and alice.stress < 40 and alice.social_level > 65) {
        if (chance(5 + (10 - alice.bad_habit_level))) {
            printf("Year %d, Month %d: Alice overcame %s addiction! Health recovering.\n", year, month, alice.bad_habit_type.c_str());
            alice.bad_habit_level = 0;
            alice.bad_habit_type = "None";
            alice.bad_habit_monthly_cost = 0;
            alice.health += 5;
            alice.stress += 3;
        }
    }
}


void alice_vacation(const int year, const int month) {
    if (!alice.has_job or month < 6 or month > 8) return;

    if (month == 1) alice.took_vacation_this_year = false;
    if (alice.took_vacation_this_year) return;

    bool got_company_trip = false;

    if (alice.job_title == "Team Lead" and chance(40)) got_company_trip = true;
    else if (alice.job_title == "Senior Specialist" and alice.years_at_current_job >= 3 and chance(25)) got_company_trip = true;
    else if (alice.years_at_current_job >= 5 and chance(10)) got_company_trip = true;

    if (got_company_trip) {
        int stress_relief = get_random_int(30, 50);
        int health_boost = get_random_int(5, 10);

        alice.stress -= stress_relief;
        alice.health += health_boost;
        alice.social_level += 2;
        alice.took_vacation_this_year = true;

        printf("Year %d, Month %d: Company provided a free vacation trip! Stress -%d, Health +%d.\n", year, month, stress_relief, health_boost);
        return;
    }

    RUB base_cost = (alice.salary + alice.salary_second_job) * get_random_int(100, 200) / 100;

    bool is_family_vacation = (alice.has_partner or alice.has_child);
    string trip_type;
    int stress_relief;
    int health_boost;
    int social_boost;

    if (is_family_vacation) {
        base_cost = base_cost * 1.5;
        trip_type = "family vacation";
        stress_relief = get_random_int(40, 60);
        health_boost = get_random_int(8, 15);
        social_boost = get_random_int(3, 6);
    }
    else {
        trip_type = "solo vacation";
        stress_relief = get_random_int(25, 45);
        health_boost = get_random_int(5, 10);
        social_boost = get_random_int(2, 5);
    }

    bool can_afford = (alice.cash >= base_cost + 30000);

    int vacation_chance = 20;
    if (alice.stress > 60) vacation_chance += 30;
    if (alice.social_level > 60) vacation_chance += 10;
    if (alice.has_credit and alice.credit_amount > 100000) vacation_chance -= 20;

    if (can_afford and chance(vacation_chance)) {
        alice.cash -= base_cost;

        alice.stress -= stress_relief;
        alice.health += health_boost;
        alice.social_level += social_boost;

        alice.took_vacation_this_year = true;

        printf("Year %d, Month %d: Alice went on %s! Cost: %llu RUB. Stress -%d, Health +%d.\n", year, month, trip_type.c_str(), base_cost, stress_relief, health_boost);
    }
}


void alice_savings_account(const int year, const int month) {
    if (!alice.has_savings_account and alice.age >= 18 and alice.cash > 20000) {
        if (chance(15)) {
            alice.has_savings_account = true;
            RUB initial_deposit = alice.cash * 0.3;

            if (initial_deposit > 100000) {
                initial_deposit = 100000;
            }

            alice.cash -= initial_deposit;
            alice.savings_balance = initial_deposit;
            alice.savings_monthly_deposit = get_random_int(2000, 5000);

            printf("Year %d, Month %d: Alice opened a savings account! Initial deposit: %llu RUB. Monthly auto-deposit: %llu RUB.\n", year, month, initial_deposit, alice.savings_monthly_deposit);
            return;
        }
    }

    if (!alice.has_savings_account) {
        return;
    }

    double monthly_rate = alice.savings_interest_rate / 12.0;
    RUB monthly_interest = alice.savings_balance * monthly_rate;

    if (monthly_interest > 0) {
        alice.savings_balance += monthly_interest;

        if (month == alice.birth_month and chance(10)) {
            printf("Year %d, Month %d: Savings account earned interest: %llu RUB. Balance: %llu RUB.\n", year, month, monthly_interest, alice.savings_balance);
        }
    }

    if (alice.savings_monthly_deposit > 0 and alice.cash >= alice.savings_monthly_deposit) {
        alice.cash -= alice.savings_monthly_deposit;
        alice.savings_balance += alice.savings_monthly_deposit;
    }

    if (alice.age > 20) {
        if (alice.has_job and alice.work_experience > 12 and alice.cash > 100000) {
            if (chance(10)) {
                alice.savings_monthly_deposit += get_random_int(1000, 5000);
                printf("Year %d, Month %d: Alice increased savings deposit to %llu RUB/month.\n", year, month, alice.savings_monthly_deposit);
            }
        }

        if (alice.stress > 60 or alice.cash < 20000) {
            if (chance(15)) {
                alice.savings_monthly_deposit = 0;
                printf("Year %d, Month %d: Alice paused savings deposits due to financial stress.\n", year, month);
            }
        }
    }

    if (alice.cash < 5000 and alice.savings_balance > 10000 and alice.age > 18) {
        if (chance(20)) {
            RUB withdrawal = alice.savings_balance * 0.5;
            alice.savings_balance -= withdrawal;
            alice.cash += withdrawal;
            printf("Year %d, Month %d: Alice made emergency withdrawal from savings: %llu RUB.\n", year, month, withdrawal);
        }
    }

    if (alice.savings_balance < 1000 and alice.savings_monthly_deposit == 0) {
        if (chance(30)) {
            alice.cash += alice.savings_balance;
            printf("Year %d, Month %d: Alice closed her empty savings account. Remaining: %llu RUB.\n", year, month, alice.savings_balance);
            alice.has_savings_account = false;
            alice.savings_balance = 0;
        }
    }
}


void alice_investments(const int year, const int month) {
    if (!alice.has_investments and alice.age >= 18 and alice.cash > 50000) {
        if (chance(8)) {
            RUB initial_investment = alice.cash * 0.2;

            if (initial_investment > 200000) {
                initial_investment = 200000;
            }

            alice.cash -= initial_investment;
            alice.investment_balance = initial_investment;
            alice.investment_return_rate = get_random_int(-5, 15) / 100.0;
            alice.has_investments = true;
            alice.investment_months_active = 0;

            printf("Year %d, Month %d: Alice started investing! Initial investment: %llu RUB. Expected return: %.1f%%\n", year, month, initial_investment, alice.investment_return_rate * 100);
            return;
        }
    }

    if (!alice.has_investments) {
        return;
    }

    ++alice.investment_months_active;

    double monthly_change = (get_random_int(-300, 400) / 100.0) + alice.investment_return_rate;
    RUB change_amount = alice.investment_balance * monthly_change / 100.0;

    alice.investment_balance += change_amount;

    if (change_amount > 0) {
        alice.investment_is_profitable = true;
        if (month == alice.birth_month and chance(15)) {
            printf("Year %d, Month %d: Investments gained %llu RUB. Balance: %llu RUB.\n", year, month, change_amount, alice.investment_balance);
        }
    }
    else {
        alice.investment_is_profitable = false;
        alice.stress += 1;
        if (month == alice.birth_month and chance(10)) {
            printf("Year %d, Month %d: Investments lost %llu RUB. Balance: %llu RUB. Stress +1.\n", year, month, change_amount, alice.investment_balance);
        }
    }

    if (alice.investment_balance < 10000 and alice.investment_months_active > 12) {
        if (chance(20)) {
            alice.cash += alice.investment_balance;
            printf("Year %d, Month %d: Alice closed losing investments. Remaining: %llu RUB.\n", year, month, alice.investment_balance);
            alice.has_investments = false;
            alice.investment_balance = 0;
            alice.investment_months_active = 0;
        }
    }

    if (alice.age > 25 and alice.has_job and alice.work_experience > 24) {
        if (chance(5) and alice.cash > 30000) {
            RUB additional_investment = get_random_int(5000, 20000);
            if (alice.cash >= additional_investment) {
                alice.cash -= additional_investment;
                alice.investment_balance += additional_investment;
                printf("Year %d, Month %d: Alice added %llu RUB to investments.\n", year, month, additional_investment);
            }
        }
    }

    if (alice.stress > 70 and alice.investment_balance > 50000) {
        if (chance(10)) {
            RUB emergency_withdrawal = alice.investment_balance * 0.3;
            alice.investment_balance -= emergency_withdrawal;
            alice.cash += emergency_withdrawal;
            printf("Year %d, Month %d: Emergency withdrawal from investments: %llu RUB due to stress.\n", year, month, emergency_withdrawal);
        }
    }
}


void alice_credit(const int year, const int month) {

    if (alice.age >= 18 and chance(3) and !alice.has_credit) {
        if (alice.cash < 10000 and alice.has_job) {
            alice.credit_amount = get_random_int(50000, 200000);
            int credit_months = get_random_int(12, 36);
            alice.monthly_payment = alice.credit_amount / credit_months;
            alice.has_credit = true;
            alice.cash += alice.credit_amount;
            printf("Year %d, Month %d: Alice took a credit of %llu RUB. Monthly payment: %llu RUB.\n", year, month, alice.credit_amount, alice.monthly_payment);
        }
    }

    if (alice.has_credit) {

        if (alice.cash >= alice.monthly_payment) {
            alice.cash -= alice.credit_amount;
            if (alice.credit_amount <= alice.monthly_payment) {
                alice.cash += (alice.monthly_payment - alice.credit_amount);
                alice.credit_amount = 0;
                alice.has_credit = false;
                printf("Year %d, Month %d: Alice paid off the credit!\n", year, month);
            }
            else {
                alice.credit_amount -= alice.monthly_payment;
            }
        }
        else {
            alice.credit_amount *= 1.01;
            alice.health -= 2;
            printf("Year %d, Month %d: Alice missed credit payment. Debt increased! Health: %d\n", year, month, alice.health);
        }
    }
}


void alice_ndfl_return(const int year, const int month) {
    if (month != alice.birth_month) {
        return;
    }

    RUB social_deductible = alice.ndfl_deductible_medical + alice.ndfl_deductible_psychologist + alice.ndfl_deductible_education;
    RUB max_social_base = 150000;
    RUB actual_social_base;

    if (social_deductible < max_social_base) {
        actual_social_base = social_deductible;
    }
    else {
        actual_social_base = max_social_base;
    }

    RUB social_refund = actual_social_base * 0.13;

    RUB max_principal_base = 2000000;
    RUB max_interest_base = 3000000;
    RUB actual_principal;

    if (alice.ndfl_deductible_mortgage_principal < max_principal_base) {
        actual_principal = alice.ndfl_deductible_mortgage_principal;
    }
    else {
        actual_principal = max_principal_base;
    }

    RUB actual_interest;

    if (alice.ndfl_deductible_mortgage_interest < max_interest_base) {
        actual_interest = alice.ndfl_deductible_mortgage_interest;
    }
    else {
        actual_interest = max_interest_base;
    }

    RUB property_refund = (actual_principal + actual_interest) * 0.13;
    RUB child_refund = alice.ndfl_deductible_child * 0.13;

    RUB total_calculated = social_refund + property_refund + child_refund;
    RUB refund;

    if (total_calculated < alice.ndfl_paid_year) {
        refund = total_calculated;
    }
    else {
        refund = alice.ndfl_paid_year;
    }

    if (refund > 0) {
        alice.cash += refund;
        printf("Year %d, Month %d: Alice received tax refund: %llu RUB.\n", year, month, refund);

        alice.ndfl_deductible_medical = 0;
        alice.ndfl_deductible_psychologist = 0;
        alice.ndfl_deductible_education = 0;
        alice.ndfl_deductible_mortgage_principal = 0;
        alice.ndfl_deductible_mortgage_interest = 0;
        alice.ndfl_deductible_child = 0;
        alice.ndfl_paid_year = 0;
    }
}


void alice_pet(const int year, const int month) {
    if (!alice.has_pet and alice.cash > 10000 and alice.age > 14) {
        if (chance(3)) {
            if (chance(50)) {
                alice.pet_type = "Cat";
                alice.pet_expense = 2500;
                alice.pet_max_age_months = get_random_int(120, 180);
            }
            else if (chance(90)) {
                alice.pet_type = "Dog";
                alice.pet_expense = 4500;
                alice.pet_max_age_months = get_random_int(130, 200);
            }
            else {
                alice.pet_type = "Lizard";
                alice.pet_expense = 7000;
                alice.pet_max_age_months = get_random_int(50, 300);
            }

            alice.has_pet = true;
            alice.pet_age_months = 0;
            printf("Year %d, Month %d: Alice got a %s! Monthly expense: %llu RUB.\n", year, month, alice.pet_type.c_str(), alice.pet_expense);
        }
    }

    if (alice.has_pet) {
        if (alice.cash >= alice.pet_expense) {
            alice.cash -= alice.pet_expense;
            alice.pet_expense = alice.pet_expense * (1.0 + alice.inflation_food);
            alice.pet_age_months++;

            int vet_chance = 5;
            if (alice.pet_age_months > alice.pet_max_age_months * 0.7) vet_chance += 10;

            if (chance(vet_chance)) {
                RUB vet_cost = get_random_int(3000, 15000);
                if (alice.cash >= vet_cost) {
                    alice.cash -= vet_cost;
                    printf("Year %d, Month %d: Vet visit for %s. Cost: %llu RUB.\n", year, month, alice.pet_type.c_str(), vet_cost);
                }
                else {
                    alice.stress += 5;
                    alice.health -= 2;
                    printf("Year %d, Month %d: Can't afford vet for %s! Health drops. Stress: %d\n", year, month, alice.pet_type.c_str(), alice.stress);
                }
            }

            if (chance(15) and alice.cash > 5000) {
                RUB toy_cost = get_random_int(500, 2000);
                alice.cash -= toy_cost;
                alice.stress -= 1;
                printf("Year %d, Month %d: Bought toys/treats for %s. Cost: %llu RUB.\n", year, month, alice.pet_type.c_str(), toy_cost);
            }

            if (alice.pet_age_months >= alice.pet_max_age_months) {
                printf("Year %d, Month %d: Alice's %s passed away at age %d months. She is grieving.\n", year, month, alice.pet_type.c_str(), alice.pet_max_age_months);
                alice.has_pet = false;
                alice.pet_type = "None";
                alice.pet_expense = 0;
                alice.health -= 10;
            }
        }
        else {
            alice.stress += 10;
            printf("Year %d, Month %d: Alice can't afford her %s and had to give it to a shelter. Stress: %d\n", year, month, alice.pet_type.c_str(), alice.stress);
            alice.has_pet = false;
            alice.pet_type = "None";
            alice.pet_expense = 0;
        }
    }
}


void alice_hobbies(const int year, const int month) {
    if (alice.age < 10) {
        return;
    }

    RUB hobby_expense = 0;
    string hobby_name = "";

    if (chance(8)) {
        int hobby_type = get_random_int(0, 4);

        switch (hobby_type) {
        case 0:
            hobby_expense = get_random_int(1000, 3000);
            hobby_name = "reading books";
            break;
        case 1:
            hobby_expense = get_random_int(3000, 8000);
            hobby_name = "gym membership";
            break;
        case 2:
            hobby_expense = get_random_int(2000, 6000);
            hobby_name = "creative arts";
            break;
        case 3:
            hobby_expense = get_random_int(5000, 15000);
            hobby_name = "travel";
            break;
        case 4:
            hobby_expense = get_random_int(2000, 7000);
            hobby_name = "gaming";
            break;
        }

        if (alice.cash >= hobby_expense) {
            alice.cash -= hobby_expense;
            alice.social_level += get_random_int(1, 3);
            alice.stress -= get_random_int(3, 8);
            printf("Year %d, Month %d: Alice started %s. Cost: %llu RUB.\n", year, month, hobby_name.c_str(), hobby_expense);
        }
    }

    if (alice.social_level > 40 and chance(15)) {
        RUB monthly_hobby = get_random_int(1000, 4000);
        if (alice.cash >= monthly_hobby) {
            alice.cash -= monthly_hobby;
            alice.stress -= 2;
            alice.social_level += 1;
        }
    }
}


void alice_gifts(const int year, const int month) {
    if (month == alice.birth_month and alice.age > 0) {
        RUB gift_received = get_random_int(3000, 15000);

        int receive_chance = 20;
        if (alice.social_level > 60) receive_chance += 30;
        if (alice.has_partner or alice.is_married) receive_chance += 20;
        if (alice.has_child) receive_chance += 10;

        if (chance(receive_chance)) {
            alice.cash += gift_received;
            alice.stress -= 5;
            printf("Year %d, Month %d: Birthday! Received gifts worth %llu RUB. Stress -5.\n", year, month, gift_received);
        }
        else {
            alice.stress -= 2;
            printf("Year %d, Month %d: Alice's birthday. Quiet celebration. Stress -2.\n", year, month);
        }

        RUB party_cost = get_random_int(4000, 10000);
        if (alice.cash >= party_cost) {
            alice.cash -= party_cost;
            alice.social_level += get_random_int(2, 5);
            printf("Year %d, Month %d: Spent %llu RUB on birthday celebration.\n", year, month);
        }
        else {
            alice.stress += 3;
            printf("Year %d, Month %d: Can't afford birthday party. Stress +3.\n", year, month);
        }
    }

    if (month == 12 ) {
        RUB ny_expense = get_random_int(10000, 40000);

        bool is_family_ny = (alice.has_partner or alice.has_child or alice.is_married);
        int stress_relief;
        int social_boost;
        string event_type;

        if (is_family_ny) {
            ny_expense *= 2;
            stress_relief = get_random_int(15, 30);
            social_boost = get_random_int(5, 10);
            event_type = "Family New Year";
        }
        else {
            stress_relief = get_random_int(5, 15);
            social_boost = get_random_int(1, 3);
            event_type = "Solo New Year";
        }

        if (alice.cash >= ny_expense) {
            alice.cash -= ny_expense;

            alice.stress -= stress_relief;
            alice.social_level += social_boost;

            printf("Year %d, Month %d: %s celebration! Cost: %llu RUB. Stress -%d, Social +%d.\n", year, month, event_type.c_str(), ny_expense, stress_relief, social_boost);
        }
        else {
            alice.stress += 10;
            printf("Year %d, Month %d: No money for New Year celebration. Stress +10.\n", year, month);
        }
    }

    if (alice.age > 18 and (alice.has_partner or alice.has_child)) {
        if (chance(5)) {
            RUB family_gift = get_random_int(3000, 10000);
            if (alice.cash >= family_gift) {
                alice.cash -= family_gift;
                alice.stress -= 3;

                string recipient = "";
                if (alice.has_child and chance(50)) recipient = "child";
                else if (alice.has_partner) recipient = "partner";
                else recipient = "parents";

                printf("Year %d, Month %d: Bought a gift for %s. Cost: %llu RUB. Stress -3.\n", year, month, recipient.c_str(), family_gift);
            }
        }
    }
}


void alice_life_quality_assessment(const int year, const int month) {
    printf("\n========== LIFE QUALITY ASSESSMENT ==========\n");
    printf("Year: %d, Month: %d, Age: %d\n", year, month, alice.age);

    int financial_score = 50;
    RUB total_wealth = alice.cash + alice.savings_balance;
    if (total_wealth > 500000) financial_score += 30;
    else if (total_wealth > 200000) financial_score += 20;
    else if (total_wealth > 100000) financial_score += 10;
    else if (total_wealth < 20000) financial_score -= 20;
    else if (total_wealth < 50000) financial_score -= 10;

    if (alice.has_mortgage and !alice.mortgage_was_taken) financial_score -= 10;
    if (alice.mortgage_was_taken) financial_score += 15;
    if (alice.has_credit) financial_score -= 15;
    if (alice.has_savings_account and alice.savings_balance > 50000) financial_score += 10;

    int career_score = 50;
    if (alice.has_job) career_score += 10;
    if (alice.salary > 80000) career_score += 15;
    else if (alice.salary > 60000) career_score += 10;
    else if (alice.salary < 30000) career_score -= 10;

    if (alice.has_second_job) career_score += 5;
    if (alice.work_experience > 60) career_score += 10;
    else if (alice.work_experience > 24) career_score += 5;

    int health_score = alice.health;
    if (alice.health > 80) health_score += 10;
    else if (alice.health < 40) health_score -= 10;

    if (alice.stress < 30) health_score += 10;
    else if (alice.stress > 70) health_score -= 15;
    else if (alice.stress > 50) health_score -= 5;

    if (alice.visits_psychologist) health_score += 5;
    if (alice.has_pet) health_score += 5;

    int social_score = alice.social_level;
    if (alice.has_partner) social_score += 10;
    if (alice.is_married) social_score += 15;
    if (alice.has_child) social_score += 10;

    if (alice.social_level > 70) social_score += 10;
    else if (alice.social_level < 30) social_score -= 10;

    int housing_score = 50;
    if (alice.has_mortgage and !alice.mortgage_was_taken) housing_score += 20;
    if (alice.mortgage_was_taken) housing_score += 30;
    if (alice.is_renting) housing_score += 10;
    if (!alice.is_renting and !alice.has_mortgage && alice.age > 25) housing_score -= 20;

    if (financial_score < 0) financial_score = 0;
    if (financial_score > 100) financial_score = 100;
    if (career_score < 0) career_score = 0;
    if (career_score > 100) career_score = 100;
    if (health_score < 0) health_score = 0;
    if (health_score > 100) health_score = 100;
    if (social_score < 0) social_score = 0;
    if (social_score > 100) social_score = 100;
    if (housing_score < 0) housing_score = 0;
    if (housing_score > 100) housing_score = 100;

    int overall_score = (financial_score + career_score + health_score + social_score + housing_score) / 5;

    printf("\n--- Detailed Scores ---\n");
    printf("Financial Health:    %d/100 ", financial_score);
    if (financial_score >= 80) printf("EXCELLENT\n");
    else if (financial_score >= 60) printf("GOOD\n");
    else if (financial_score >= 40) printf("AVERAGE\n");
    else if (financial_score >= 20) printf("POOR\n");
    else printf("CRITICAL\n");

    printf("Career & Education:  %d/100 ", career_score);
    if (career_score >= 80) printf("EXCELLENT\n");
    else if (career_score >= 60) printf("GOOD\n");
    else if (career_score >= 40) printf("AVERAGE\n");
    else if (career_score >= 20) printf("POOR\n");
    else printf("CRITICAL\n");

    printf("Health & Wellness:   %d/100 ", health_score);
    if (health_score >= 80) printf("EXCELLENT\n");
    else if (health_score >= 60) printf("GOOD\n");
    else if (health_score >= 40) printf("AVERAGE\n");
    else if (health_score >= 20) printf("POOR\n");
    else printf("CRITICAL\n");

    printf("Social Life:         %d/100 ", social_score);
    if (social_score >= 80) printf("EXCELLENT\n");
    else if (social_score >= 60) printf("GOOD\n");
    else if (social_score >= 40) printf("AVERAGE\n");
    else if (social_score >= 20) printf("POOR\n");
    else printf("CRITICAL\n");

    printf("Housing Stability:   %d/100 ", housing_score);
    if (housing_score >= 80) printf("EXCELLENT\n");
    else if (housing_score >= 60) printf("GOOD\n");
    else if (housing_score >= 40) printf("AVERAGE\n");
    else if (housing_score >= 20) printf("POOR\n");
    else printf("CRITICAL\n");

    printf("\n--- Overall Life Quality ---\n");
    printf("Overall Score: %d/100 ", overall_score);

    if (overall_score >= 85) {
        printf("EXCELLENT LIFE\n");
        printf("Alice is thriving! She has achieved great success in multiple areas of life.\n");
    }
    else if (overall_score >= 70) {
        printf("GOOD LIFE\n");
        printf("Alice is doing well overall with some room for improvement.\n");
    }
    else if (overall_score >= 50) {
        printf("AVERAGE LIFE\n");
        printf("Alice's life is balanced but unremarkable. Some areas need attention.\n");
    }
    else if (overall_score >= 30) {
        printf("DIFFICULT LIFE\n");
        printf("Alice is struggling in several areas and needs significant changes.\n");
    }
    else {
        printf("CRISIS LIFE\n");
        printf("Alice's life is in crisis. Immediate intervention needed in multiple areas.\n");
    }

    printf("\n--- Key Statistics ---\n");
    printf("Total Wealth: %llu RUB (Cash: %llu, Savings: %llu)\n", alice.cash + alice.savings_balance, alice.cash, alice.savings_balance);
    printf("Monthly Income: %llu RUB\n", alice.salary + alice.salary_second_job);
    printf("Stress Level: %d/100\n", alice.stress);
    printf("Health: %d/100\n", alice.health);
    printf("Social Level: %d/100\n", alice.social_level);

    if (alice.has_job) {
        printf("Work Experience: %d months\n", alice.work_experience);
    }
    if (alice.is_married) {
        printf("Marriage Duration: %d months\n", alice.marriage_months);
    }
    if (alice.has_child) {
        printf("Child Age: %d months\n", alice.child_age_months);
    }

    printf("=============================================\n\n");
}


void simulation() {
    int year = 2026;
    int month = 9;
    int end_year = 2080;
    int end_month = 9;

    while (not (year == end_year and month == end_month)) {

        if (year > alice.birth_year and month == alice.birth_month) {
            ++alice.age;
        }

        alice_food(year, month);
        alice_utilities(year, month);
        alice_pvz_business(year, month);
        alice_salary(year, month);
        alice_career_progression(year, month);
        alice_exams(year, month);
        alice_education(year, month);
        alice_rent(year, month);
        alice_mortgage(year, month);
        alice_car(year, month);
        alice_relationship(year, month);
        alice_marriage(year, month);
        alice_child(year, month);
        alice_maternity(year, month);
        alice_socialization(year, month);
        alice_popularity_system(year, month);
        alice_disease(year, month);
        alice_treatment(year, month);
        alice_health_insurance(year, month);
        alice_stress(year, month);
        alice_psychologist(year, month);
        alice_bad_habits(year, month);
        alice_vacation(year, month);
        alice_savings_account(year, month);
        alice_investments(year, month);
        alice_credit(year, month);
        alice_ndfl_return(year, month);
        alice_pet(year, month);
        alice_hobbies(year, month);
        alice_gifts(year, month);

        if (alice.health <= 0) {
            printf("Year %d, Month %d: Alice couldn't take it anymore.\n", year, month);
            break;
        }

        if (year == end_year and month == end_month - 1) {
            alice_life_quality_assessment(year, month);
        }

        ++month;
        if (month == 13) {
            ++year;
            month = 1;
        }
    }
}


void alice_printf() {
    printf("\n--- Simulation Results ---\n");

    if (alice.has_credit) {
        printf("  Credit Debt: %llu RUB\n", alice.credit_amount);
    }

    printf("\nHousing Status:\n");
    if (alice.mortgage_was_taken and !alice.has_mortgage) {
        printf("  Mortgage FULLY PAID in Year %d!\n", alice.mortgage_paid_year);
    }
    else if (alice.has_mortgage) {
        printf("  Active Mortgage: %llu RUB debt, %llu RUB/month\n", alice.mortgage_debt, alice.mortgage_payment);
    }
    else if (alice.is_renting) {
        printf("  Renting: %llu RUB/month\n", alice.rent_expense);
    }
    else {
        printf("  Living with parents / No housing expenses\n");
    }

    printf("\nCurrent Monthly Expenses:\n");
    printf("  Food: %llu RUB\n", alice.food_expense);

    if (alice.bad_habit_level > 0) {
        printf("  Bad Habits (%s): %llu RUB\n", alice.bad_habit_type.c_str(), alice.bad_habit_monthly_cost * alice.bad_habit_level);
    }
}


int main()
{
    alice_init();
    randomize_birth();
    simulation();
    alice_printf();
}
