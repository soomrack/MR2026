
#include "TaxYear.h"

TaxYear::TaxYear(
    int year,
    uint64_t taxable_income,
    uint64_t tax_withheld,
    const std::vector<TaxDeduction>& deductions,
    uint64_t deduction_amount,
    uint64_t tax_after_deduction,
    uint64_t refund
) {
    this->year = year;
    this->taxable_income = taxable_income;
    this->tax_withheld = tax_withheld;
    this->deductions = deductions;
    this->deduction_amount = deduction_amount;
    this->tax_after_deduction = tax_after_deduction;
    this->refund = refund;
    this->is_closed = true;
}

int TaxYear::get_year() const {
    return year;
}

uint64_t TaxYear::get_taxable_income() const {
    return taxable_income;
}

uint64_t TaxYear::get_tax_withheld() const {
    return tax_withheld;
}

const std::vector<TaxDeduction>& TaxYear::get_deductions() const {
    return deductions;
}

uint64_t TaxYear::get_deduction_amount() const {
    return deduction_amount;
}

uint64_t TaxYear::get_tax_after_deduction() const {
    return tax_after_deduction;
}

uint64_t TaxYear::get_refund() const {
    return refund;
}

bool TaxYear::get_is_closed() const {
    return is_closed;
}
