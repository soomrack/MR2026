#include "Transaction.h"
#include <string>

Transaction::Transaction(
    int id,
    std::string sender_inn,
    std::string receiver_inn,
    unsigned long long ammount,
    TransactionType type,
    TransactionCategory category,
    int month,
    int year
) {
    this->id = id;
    this->sender_inn = sender_inn;
    this->reciever_inn = receiver_inn;
    this->ammount = ammount;
    this->type = type;
    this->category = category;
    this->month = month;
    this->year = year;
}