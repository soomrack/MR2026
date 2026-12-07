#include "struct_peter.h"
#include "struct_world.h"
#include "struct_time.h"
#include <algorithm>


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

    if (x == 0) {
        peter.salary_first_work = static_cast<RUB>(int_number_generator(j_min, j_max));
    }
    else if (x == 1) {
        peter.salary_first_work = static_cast<RUB>(int_number_generator(m_min, m_max));
    }
    else if (x == 2) {
        peter.salary_first_work = static_cast<RUB>(int_number_generator(s_min, s_max));
    }
    else if (x >= 3) {
        peter.salary_first_work = static_cast<RUB>(int_number_generator(t_min, t_max));
    }

}

void peter_salary_tax()
{
    for (RUB salary : {peter.salary_this_month, peter.second_salary_this_month}) {
        if (salary * 12 <= 2400000) {
            peter.month_salary_tax += static_cast<RUB>(salary * world.work_tax_24);
        }
        else if (salary * 12 <= 5000000) {
            peter.month_salary_tax += static_cast<RUB>(salary * world.work_tax_50);
        }
        else if (salary * 12 <= 20000000) {
            peter.month_salary_tax += static_cast<RUB>(salary * world.work_tax_200);
        }
        else if (salary * 12 <= 50000000) {
            peter.month_salary_tax += static_cast<RUB>(salary * world.work_tax_500);
        }
        else {
            peter.month_salary_tax += static_cast<RUB>(salary * world.work_tax_max);
        }
    }
    peter.cash -= peter.month_salary_tax;
    peter.month_expenses += peter.month_salary_tax;
    peter.salary_tax_last_year += peter.month_salary_tax;
}

void peter_tax_refund()
{
    if (time.month != 1) {
        return;
    }

    RUB available = (peter.tax_deduction_purchase + peter.tax_deduction_interest) * 13 / 100
                    - peter.tax_refunded;
    peter.month_tax_refund = std::min(peter.salary_tax_last_year, available);
    peter.cash += peter.month_tax_refund;
    peter.month_income += peter.month_tax_refund;
    peter.tax_refunded += peter.month_tax_refund;
    peter.salary_tax_last_year = 0;
}
