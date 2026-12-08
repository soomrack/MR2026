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
    RUB salary = peter.salary_this_month + peter.second_salary_this_month;
    RUB income_before = peter.year_taxable_income;

    if (income_before < 2400000) {
        RUB taxable_salary = std::min(salary, 2400000 - income_before);
        peter.month_salary_tax += static_cast<RUB>(taxable_salary * world.work_tax_24);
        salary -= taxable_salary;
        income_before += taxable_salary;
    }

    if (salary > 0 and income_before < 5000000) {
        RUB taxable_salary = std::min(salary, 5000000 - income_before);
        peter.month_salary_tax += static_cast<RUB>(taxable_salary * world.work_tax_50);
        salary -= taxable_salary;
        income_before += taxable_salary;
    }

    if (salary > 0 and income_before < 20000000) {
        RUB taxable_salary = std::min(salary, 20000000 - income_before);
        peter.month_salary_tax += static_cast<RUB>(taxable_salary * world.work_tax_200);
        salary -= taxable_salary;
        income_before += taxable_salary;
    }

    if (salary > 0 and income_before < 50000000) {
        RUB taxable_salary = std::min(salary, 50000000 - income_before);
        peter.month_salary_tax += static_cast<RUB>(taxable_salary * world.work_tax_500);
        salary -= taxable_salary;
    }

    peter.year_taxable_income += peter.salary_this_month + peter.second_salary_this_month;
    peter.month_salary_tax += static_cast<RUB>(salary * world.work_tax_max);
    peter.cash -= peter.month_salary_tax;
    peter.month_expenses += peter.month_salary_tax;
    peter.salary_tax_last_year += peter.month_salary_tax;
}

void peter_tax_refund()
{
    if (time.month != 1) {
        return;
    }

    RUB purchase_deduction = peter.tax_deduction_purchase;
    RUB interest_deduction = peter.tax_deduction_interest;

    if (purchase_deduction < 0) {
        purchase_deduction = 0;
    }
    else if (purchase_deduction > 2000000) {
        purchase_deduction = 2000000;
    }

    if (interest_deduction < 0) {
        interest_deduction = 0;
    }
    else if (interest_deduction > 3000000) {
        interest_deduction = 3000000;
    }

    RUB maximum_refund = (purchase_deduction + interest_deduction) * 13 / 100;
    RUB available = maximum_refund - peter.tax_refunded;
    if (available < 0) {
        available = 0;
    }

    RUB paid_tax = peter.salary_tax_last_year;
    if (paid_tax < 0) {
        paid_tax = 0;
    }

    peter.month_tax_refund = std::min(paid_tax, available);
    peter.cash += peter.month_tax_refund;
    peter.month_income += peter.month_tax_refund;
    peter.tax_refunded += peter.month_tax_refund;
    peter.salary_tax_last_year = 0;
}

void vacation_august_2028()
{
   if (time.month == 4 && time.year == 2028) {
    peter.vacation_self = true;
   }
}