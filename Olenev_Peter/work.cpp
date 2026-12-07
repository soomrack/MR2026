#include "struct_peter.h"
#include "struct_world.h"
#include "struct_time.h"
extern Person peter;
extern World world;
extern Time time;


void peter_search_first_work()
{
    if (peter.first_work.active == false) {
        if (int_number_generator(1, static_cast<int>(3 / peter.mental_factor)) == 1) {
            peter.first_work.active = true
            log_event("нашёл работу");
        }
    }
}


void peter_search_second_work()
{
    if (peter.second_work.active == false
    && peter.first_work.number_of_promotion == 4
    && int_number_generator(1, static_cast<int>(12 / peter.mental_factor)) == 1) {
        peter.second_work.active = true
        log_event("повысили до тимлмида второй команды (вторая работа)");
    }
}



void peter_salary_after_promotion()
{
    unsigned int x = peter.number_of_promotions;

    RUB j_min = peter.first_work.junior_salary_min;
    RUB j_max = peter.first_work.junior_salary_max;
    RUB m_min = peter.first_work.middle_salary_min;
    RUB m_max = peter.first_work.middle_salary_max;
    RUB s_min = peter.first_work.senior_salary_min;
    RUB s_max = peter.first_work.senior_salary_max;
    RUB t_min = peter.first_work.teamlead_salary_min;
    RUB t_max = peter.first_work.teamlead_salary_max;

    RUB st_min = peter.second_work.teamlead_salary_min;
    RUB st_max = peter.second_work.teamlead_salary_max;

    if (x == 0) {
        peter.salary_first_work = static_cast<RUB>(int_number_generator(j_min, j_max));
    }
    else if (x == 1) {
        peter.salary_first_work = static_cast<RUB>(int_number_generator(m_min, m_max));
    }
    else if (x == 2) {
        peter.salary_first_work = static_cast<RUB>(int_number_generator(s_min, s_max));
    }
    else if (x == 3) {
        peter.salary_first_work = static_cast<RUB>(int_number_generator(t_min, t_max));
    }

    if (peter.second_work.active = true) {
        peter.salary_second_work = static_cast<RUB>(int_number_generator(st_min, st_max));
    }
}

void peter_salary_tax()
{
    for (RUB salary : {peter.salary_first_work, peter.salary_second_work}) {
        if (salary * 12 <= 2400000) {
            peter.expenses += static_cast<RUB>(salary * world.work_tax_24);
        }
        else if (salary * 12 <= 5000000) {
            peter.expenses += static_cast<RUB>(salary * world.work_tax_50);
        }
        else if (salary * 12 <= 20000000) {
            peter.expenses += static_cast<RUB>(salary * world.work_tax_200);
        }
        else if (salary * 12 <= 50000000) {
            peter.expenses += static_cast<RUB>(salary * world.work_tax_500);
        }
        else {
            peter.expenses += static_cast<RUB>(salary * world.work_tax_max);
        }
    }

    if (time.month == 12)
}

RUB calculate_salary_tax(RUB income)
{
    if (income <= 2400000) {
        return static_cast<RUB>(income * world.work_tax_24);
    }
    else if (income <= 5000000) {
        return static_cast<RUB>(income * world.work_tax_50);
    }
    else if (income <= 20000000) {
        return static_cast<RUB>(income * world.work_tax_200);
    }
    else if (income <= 50000000) {
        return static_cast<RUB>(income * world.work_tax_500);
    }
    else {
        return static_cast<RUB>(income * world.work_tax_max);
    }
}

void peter_salary_tax_year_end()
{
    RUB total_tax = calculate_salary_tax(peter.salary_income_this_year);

    if (total_tax > peter.salary_tax_paid_this_year) {
        RUB additional_tax = total_tax - peter.salary_tax_paid_this_year;
        peter.expenses += additional_tax;
    }

    peter.salary_income_this_year = 0;
    peter.salary_tax_paid_this_year = 0;
}
