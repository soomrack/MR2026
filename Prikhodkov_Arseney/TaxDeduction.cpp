#include "TaxDeduction.h"


TaxDeduction::TaxDeduction(
    unsigned int id,
    DeductionType type,
    uint64_t amount,
    int month,
    int year
) {
    this->id = id;
    this->type = type;
    this->amount = amount;
    this->month = month;
    this->year = year;
    this->is_used = false;
}

unsigned int TaxDeduction::get_id()  {
    return id;
}

DeductionType TaxDeduction::get_type()  {
    return type;
}

uint64_t TaxDeduction::get_amount()  {
    return amount;
}

int TaxDeduction::get_month()  {
    return month;
}

int TaxDeduction::get_year()  {
    return year;
}


bool TaxDeduction::get_is_used()  {
    return is_used;
}

void TaxDeduction::mark_as_used() {
    is_used = true;
}