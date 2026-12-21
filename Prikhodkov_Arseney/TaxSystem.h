#pragma once
#include <vector>
#include <string>
#include "Transaction.h"
#include "BankAccount.h"
#include "TaxDeduction.h"
#include "TaxYear.h"


struct deductionresult{
    unsigned long long deduct;
    unsigned long long taxable_income_after_deduct;
    unsigned long long tax_withheld_after_deduct;
    unsigned long long refund;
};


class TaxSystem{
    private:
        unsigned long long taxable_income;
        unsigned long long tax_withheld;
        int last_deduction_id=0;

        deductionresult calculate_annual_refund();

        std::vector<TaxDeduction> deductions;
        std::vector<TaxYear> year_history;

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

        const std::vector<TaxYear>& get_year_history() const;
};