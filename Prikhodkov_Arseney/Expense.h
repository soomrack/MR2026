#pragma once
#include <string>
#include "Transaction.h"


class Expense{
    private:
        unsigned long long amount;
        bool is_available;

    public:
        std::string name;
        TransactionCategory category;

        Expense(std::string name, unsigned long long amount, TransactionCategory category, bool is_available);
        
        void update_with_inflation(double inflation_rate);
        void update_status(bool new_status);
        unsigned long long get_amount();
};