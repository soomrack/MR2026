#pragma once

#include <map>
#include <string>
#include <vector>
#include "struct_mortgage.h"
#include "struct_flat.h"
#include "struct_work.h"

using RUB = long long int;
using PERCENT = unsigned int;

using YEARS = unsigned int;
using MONTHES = unsigned int;

using HP = double;
using MP = int;

struct Person {
    // Болезни и здоровье
    YEARS age;
    HP health;
    int count_cold;
    int count_angina;
    int count_broken_bone;
    int count_heart_attack;
    RUB month_expenses_on_healing;
    std::string last_damage_source;
    std::map<std::string, int> damage_counts;
    std::vector<std::string>month_damage_sources;

    // Менталка
    MP mental;
    double mental_factor;
    MP month_mental;
    MP month_mental_loss;
    MP month_mental_plus;
    std::vector<std::string> month_mental_losses;
    std::vector<std::string> month_mental_pluses;
    MP birthday_mental_bonus;

    // Развлечения
    RUB month_expenses_on_entertainment;
    MONTHES birthday_month;
    RUB birthday_expenses;
    bool vacation_self;

    // Семья
    bool girlfriend;
    bool girlfriend_possibility;
    bool married;
    unsigned int girlfriend_time;
    unsigned int married_time;
    unsigned int childs;
    unsigned int first_child_age;
    unsigned int second_child_age;
    unsigned int dependent_childs;
    
    // Доходы
    RUB cash;
    RUB salary_first_work;
    RUB salary_second_work;
    RUB pension;
    RUB month_income;
    RUB month_salary_income;
    RUB month_pension;
    YEARS retirement_age;

    MONTHES vacation_month;
    RUB month_rent_income;
    unsigned int number_of_promotions;
    bool month_promotion;
    bool dismissioned;
    bool retired;

    Work first_work;
    Work second_work;

    // Налоги
    RUB year_taxable_income;
    RUB year_rent_income;
    RUB rent_tax_due;
    RUB property_tax_due;
    RUB transport_tax_due;
    RUB month_salary_tax;
    RUB salary_tax_last_year = 0;
    RUB tax_deduction_purchase = 0;
    RUB tax_deduction_interest = 0;
    RUB tax_refunded = 0;
    RUB month_tax_refund = 0;
    RUB month_rent_tax;
    RUB month_property_tax;
    RUB month_transport_tax;
    RUB month_flat_insurance;
    RUB month_car_insurance;
    MONTHES car_insurance_months_left;

    
    RUB month_mortgage_payment;
    RUB month_expenses;
    RUB salary_this_month;
    RUB second_salary_this_month;
    RUB month_expenses_on_food;
    RUB month_expenses_on_car;
    RUB month_expenses_on_agama;
    bool month_dismissed;
    bool month_mortgage_paid_off;
    std::vector<Mortgage> mortgages;
    std::vector<Flat> flats;
    RUB month_down_payment;
    RUB month_parent_help;
    std::vector<RUB> living_expenses_history;

    RUB month_expenses_playing_airsoft;
    RUB month_expenses_dating;
    RUB month_expenses_chids_entertainment;
    RUB month_expenses_birthdays;
    bool agama;
    MONTHES agama_months_left;


    bool car;
    MONTHES car_months;
    RUB month_car_purchase;
    bool month_agama_died;
    bool month_car_replaced;
    unsigned int flat;
    unsigned int flat_roomcount;
};

extern Person peter;

void peter_init();
void peter_reset_month_stats();

void peter_girlfriend();
void peter_married();
void peter_childrens();

void peter_food();
void peter_entertainment();
void peter_mentality();

void peter_add_mental(MP amount, const std::string& person);
void peter_remove_mental(MP amount, const std::string& person);

void peter_disease_cold();
void peter_disease_angina();
void peter_disease_broken_bone();
void peter_disease_heart_attack();
void peter_disease_caries();

void peter_salary();
void peter_salary_tax();
void peter_tax_refund();
void peter_salary_after_promotion();
void peter_pension();

void peter_month_expenses();
void peter_agama();
void peter_car();

void peter_promotion_at_work();
void peter_dismissial_from_work();
void peter_find_work();
void peter_find_second_work();
void peter_month_income();

void peter_month_rent_income();
void peter_vacation();

void peter_damage(HP amount, const std::string& source);
void vacation_august_2028();
