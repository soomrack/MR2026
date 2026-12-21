#include "Expense.h"

Expense::Expense(std::string name, unsigned long long amount, 
                    TransactionCategory category, bool is_available){
        this->name = name;
        this->amount= amount;
        this->category = category;
        this->is_available = is_available;
}


void Expense::update_with_inflation(double inflation_rate){
    amount *= inflation_rate;
}


void Expense::update_status(bool new_status){
    is_available = new_status;
}


unsigned long long Expense::get_amount(){
    return amount;
}