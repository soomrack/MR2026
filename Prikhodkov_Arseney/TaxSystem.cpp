#include "TaxSystem.h"


TaxSystem::TaxSystem(double tax_rate, int year){
    this->tax_rate = tax_rate;
    this->year = year;
}


void TaxSystem::register_income(unsigned long long  amount){
    taxable_income += amount;
}


unsigned long long TaxSystem::calculate_withholding(unsigned long long  gross){
    return gross * tax_rate;
}

void TaxSystem::register_tax_withheld(unsigned long long  amount){
    tax_withheld += amount;
}

// void register_expense(){

// }

void TaxSystem::close_tax_year(){
    taxable_income = 0;
    tax_withheld = 0;
    year++;
}