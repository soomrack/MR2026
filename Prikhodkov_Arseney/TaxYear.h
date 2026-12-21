
#pragma once

#include <cstdint>
#include <vector>
#include "TaxDeduction.h"

class TaxYear {
private:
    int year;

    uint64_t taxable_income;
    uint64_t tax_withheld;

    std::vector<TaxDeduction> deductions;
    uint64_t deduction_amount;

    uint64_t tax_after_deduction;

    uint64_t refund;

    bool is_closed;

public:
    TaxYear(
        int year,
        uint64_t taxable_income,
        uint64_t tax_withheld,
        const std::vector<TaxDeduction>& deductions,
        uint64_t deduction_amount,
        uint64_t tax_after_deduction,
        uint64_t refund
    );

    int get_year() const;

    uint64_t get_taxable_income() const;
    uint64_t get_tax_withheld() const;

    const std::vector<TaxDeduction>& get_deductions() const;
    uint64_t get_deduction_amount() const;


    uint64_t get_tax_after_deduction() const;

    uint64_t get_refund() const;

    bool get_is_closed() const;
};
