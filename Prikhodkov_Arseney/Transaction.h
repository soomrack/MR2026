#pragma once
#include <string>

enum class TransactionCategory {
    salary,
    royalty,
    trading,
    gift,
    transport,
    food,
    medicine,
    other
};


enum class TransactionType {
    income,
    expense
};


struct Transaction{
    int id;
    std::string sender_inn;
    std::string reciever_inn;
    unsigned long long ammount;
    TransactionType type;
    TransactionCategory category;
    int month;
    int year;

    Transaction(int id, int sender_inn, int reciever_inn, unsigned long long ammount,
                TransactionType type, TransactionCategory category, int month, int year);
};