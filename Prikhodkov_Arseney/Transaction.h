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
    entertainment,
    sport,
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

    Transaction(int id, std::string sender_inn, std::string reciever_inn, unsigned long long amount,
                TransactionType type, TransactionCategory category, int month, int year);
};