#pragma once

#include <cstdint>

enum class DeductionType {
    medical,
    sport
};

class TaxDeduction {
private:
    DeductionType type;

    uint64_t amount;

    int month;
    int year;

    bool is_used;

public:
    TaxDeduction(
        unsigned int id,
        DeductionType type,
        uint64_t amount,
        int month,
        int year
    );

    unsigned int id;
    unsigned int get_id();
    DeductionType get_type();
    uint64_t get_amount();

    int get_month();
    int get_year();

    bool get_is_used();

    void mark_as_used();
};