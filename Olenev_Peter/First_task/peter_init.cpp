#include "struct_peter.h"
#include "struct_world.h"



void peter_init()
{
    peter.age = 21;
    peter.mental = 100;
    peter.mental_factor = peter.mental / 100.0;

    peter.month_mental = 0;
    peter.month_mental_loss = 0;
    peter.month_mental_plus = 0;
    peter.health = int_number_generator(40, 60);
    peter.count_cold = 0;
    peter.count_angina = 0;
    peter.count_broken_bone = 0;
    peter.count_heart_attack = 0;
    peter.last_damage_source = "старость";

    peter.vacation_self = false;

    peter.year_taxable_income = 0;
    peter.salary_tax_last_year = 0;
    peter.tax_deduction_purchase = 0;
    peter.tax_deduction_interest = 0;
    peter.tax_refunded = 0;
    peter.year_rent_income = 0;
    peter.rent_tax_due = 0;
    peter.property_tax_due = 0;
    peter.transport_tax_due = 0;
    peter.car_insurance_months_left = 0;
    peter.cash = 0;
    peter.salary_first_work = 40000;
    peter.salary_second_work = 0;
    peter.second_work.active = false;
    peter.pension = 30000;
    peter.month_pension = 0;
    peter.month_rent_income = 0;
    peter.birthday_month = 3;
    peter.birthday_expenses = 10000;
    peter.birthday_mental_bonus = 8;
    peter.number_of_promotions = 0;
    peter.month_promotion = false;
    peter.dismissioned = false;
    peter.retired = false;
    peter.retirement_age = 70;

    peter.girlfriend = false;
    peter.girlfriend_possibility = true;
    peter.married = false;
    peter.girlfriend_time = 0;
    peter.married_time = 0;
    peter.childs = 0;
    peter.first_child_age = 0;
    peter.second_child_age = 0;

    peter.agama = false;
    peter.agama_months_left = 0;
    peter.car = false;
    peter.car_months = 0;
    peter.flat = 0;
    peter.flat_roomcount = 0;
    peter.mortgages.clear();
    peter.flats.clear();
    peter.living_expenses_history.clear();
    peter_vacation();
}


void peter_reset_month_stats()
{
    // Доходы
    peter.month_income = 0;
    peter.month_rent_income = 0;
    peter.month_salary_income = 0;
    peter.month_pension = 0;
    peter.salary_this_month = 0;
    peter.second_salary_this_month = 0;
    peter.month_promotion = false;
    peter.month_dismissed = false;

    // Менталка
    peter.month_mental = 0;
    peter.month_mental_loss = 0;
    peter.month_mental_plus = 0;
    peter.month_mental_losses.clear();
    peter.month_mental_pluses.clear();

    // Налог
    peter.month_salary_tax = 0;
    peter.month_tax_refund = 0;
    peter.month_rent_tax = 0;
    peter.month_property_tax = 0;
    peter.month_transport_tax = 0;
    peter.month_flat_insurance = 0;
    peter.month_car_insurance = 0;

    // Расходы
    peter.month_expenses_on_food = 0;
    peter.month_expenses_on_entertainment = 0;
    peter.month_expenses_on_car = 0;
    peter.month_expenses_on_agama = 0;
    peter.month_expenses = 0;

    peter.month_car_purchase = 0;
    peter.month_agama_died = false;
    peter.month_car_replaced = false;

    // Болезни
    peter.month_expenses_on_healing = 0;

    // Ипотека
    peter.month_down_payment = 0;
    peter.month_parent_help = 0;
    peter.month_mortgage_payment = 0;
    peter.month_mortgage_paid_off = false;

    // Развлечения
    peter.month_expenses_playing_airsoft = 0;
    peter.month_expenses_dating = 0;
    peter.month_expenses_chids_entertainment = 0;
    peter.month_expenses_birthdays = 0;
}
