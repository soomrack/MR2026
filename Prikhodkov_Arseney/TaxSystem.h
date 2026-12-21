#pragma once
#include <vector>
#include <string>
#include "Transaction.h"
#include "BankAccount.h"
#include "TaxDeduction.h"


class TaxSystem{
    private:
        unsigned long long taxable_income;
        unsigned long long tax_withheld;
        int last_deduction_id;

        unsigned long long calculate_annual_refund();

        std::vector<TaxDeduction> deductions;

    public:
        double tax_rate;
        int year;

        TaxSystem(double tax_rate, int year);

        void register_income(unsigned long long  amount);
        unsigned long long  calculate_withholding(unsigned long long  gross);
        void register_tax_withheld(unsigned long long  amount);

        void register_expense(TaxDeduction deduction);
        unsigned long long calculate_deduction();

        unsigned long long close_tax_year();
};