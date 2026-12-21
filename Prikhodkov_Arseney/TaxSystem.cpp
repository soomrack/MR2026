#include "TaxSystem.h"
#include "TaxYear.h"


TaxSystem::TaxSystem(double tax_rate, int year){
    this->tax_rate = tax_rate;
    this->year = year;
}


void TaxSystem::register_income(unsigned long long  amount){
    taxable_income += amount;
    if (taxable_income > 2400000 && taxable_income < 5000000)
        tax_rate = 0.15;
    if (taxable_income > 5000000 && taxable_income < 20000000)
        tax_rate = 0.18;
    if (taxable_income > 20000000 && taxable_income < 50000000)
        tax_rate = 0.2;
    if (taxable_income > 50000000)
        tax_rate = 0.22;
}


unsigned long long TaxSystem::calculate_withholding(unsigned long long  gross){
    return gross * tax_rate;
}

void TaxSystem::register_tax_withheld(unsigned long long  amount){
    tax_withheld += amount;
}

void TaxSystem::register_expense(TaxDeduction deduction){
    deduction.id = last_deduction_id;
    deductions.push_back(deduction);
    last_deduction_id ++;
}

unsigned long long TaxSystem::close_tax_year(){
    deductionresult result = calculate_annual_refund();
    TaxYear closed_year(year, taxable_income, tax_withheld, deductions, result.deduct, result.taxable_income_after_deduct, result.refund);
    year_history.push_back(closed_year);
    taxable_income = 0;
    tax_withheld = 0;
    deductions.clear();
    year++;
    return result.refund;
}

deductionresult TaxSystem::calculate_annual_refund(){
    deductionresult result;
    result.deduct = calculate_deduction();
    result.taxable_income_after_deduct = taxable_income - result.deduct;
    result.tax_withheld_after_deduct = result.taxable_income_after_deduct * tax_rate;
    result.refund = tax_withheld - result.tax_withheld_after_deduct;
    return result;
}

unsigned long long TaxSystem::calculate_deduction(){
    unsigned long long deduct = 0;
    for (TaxDeduction deduction: deductions){
        deduct += deduction.get_amount();
        deduction.mark_as_used();
    }
    if (deduct >= 150000){
        deduct = 150000;
    }
    return deduct;
}

const std::vector<TaxYear>&  TaxSystem::get_year_history() const {
    return year_history;
}