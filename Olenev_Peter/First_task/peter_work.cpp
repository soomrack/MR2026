#include "struct_peter.h"
#include "struct_world.h"
#include "struct_log.h"


void peter_vacation()
{
    peter.vacation_month = int_number_generator(1, 12);
}


void peter_promotion_at_work()
{
    if (peter.dismissioned or peter.retired) {
        return;
        }

    if (peter.number_of_promotions == 0 and !peter.month_promotion) {
        if (int_number_generator(1, static_cast<int>(5 / peter.mental_factor)) == 1) {
            peter.number_of_promotions += 1;
            peter.month_promotion = true;
            peter_salary_after_promotion();
        }
    }

    if (peter.number_of_promotions == 1 and !peter.month_promotion) {
        if (int_number_generator(1, static_cast<int>(24 / peter.mental_factor)) == 1) {
            peter.number_of_promotions += 1;
            peter.month_promotion = true;
            peter_salary_after_promotion();
        }
    }

    if (peter.number_of_promotions == 2 and !peter.month_promotion) {
        if ((int_number_generator(1, static_cast<int>(48 / peter.mental_factor)) == 1)) {
            peter.number_of_promotions += 1;
            peter.month_promotion = true;
            peter_salary_after_promotion();
        }
    }

    if (peter.number_of_promotions == 3 and !peter.month_promotion) {
        if ((int_number_generator(1, static_cast<int>(96 / peter.mental_factor)) == 1)) {
            peter.number_of_promotions += 1;
            peter.month_promotion = true;
            peter_salary_after_promotion();
        }
    }

    if (peter.number_of_promotions == 4 and !peter.month_promotion) {
        if ((int_number_generator(1, static_cast<int>(96 / peter.mental_factor)) == 1)) {
            peter.number_of_promotions += 1;
            peter.month_promotion = true;
            peter_salary_after_promotion();
        }
    }

    if (peter.month_promotion) {
        log_event("получил повышение %u", peter.number_of_promotions);
    }
}


void peter_dismissial_from_work()
{
    if (!peter.dismissioned and !peter.retired) {
        if (int_number_generator(1, static_cast<int>(600 * peter.mental_factor)) == 1) {
            peter.dismissioned = true;
            peter.month_dismissed = true;
            log_event("уволен с работы");
        }
    }
}


void peter_find_work()
{
    if (peter.dismissioned and !peter.retired) {
        if (int_number_generator(1, static_cast<int>(3 / peter.mental_factor)) == 1) {
            peter.dismissioned = false;
            log_event("нашёл новую работу");
        }
    }
}

void peter_find_second_work()
{
    if (!peter.retired && !peter.dismissioned && !peter.second_work.active
        && peter.number_of_promotions >= 4
        && int_number_generator(1, static_cast<int>(12 / peter.mental_factor)) == 1) {
        peter.second_work.active = true;
        peter.salary_second_work = int_number_generator(
            peter.second_work.teamlead_salary_min, peter.second_work.teamlead_salary_max);
        log_event("нашёл вторую работу тимлидом");
    }
}


void peter_salary()
{
    if (!peter.retired && peter.vacation_self == false) {
        if (peter.second_work.active) {
            peter.second_salary_this_month = peter.salary_second_work;
            peter_remove_mental(2, "нагрузка на второй работе");
        }
        if (peter.dismissioned) {
            peter.salary_this_month = 0;
        }

        else if (!peter.retired) {
            peter.salary_this_month = peter.salary_first_work;
            peter_remove_mental(2, "рабочая нагрузка");
        }
    }
}


void peter_pension()
{
    if (peter.age >= 70 and !peter.retired) {
        peter.retired = true;
        peter.dismissioned = false;
    }
}


void peter_month_income()
{
    if (peter.retired) {
        peter.month_pension = peter.pension;
    }
    else {
        peter.month_salary_income = peter.salary_this_month + peter.second_salary_this_month;
    }
    RUB income = peter.month_salary_income + peter.month_pension + peter.month_rent_income;
    peter.month_income += income;
    peter.cash += income;
}
