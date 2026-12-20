#pragma once


enum class TransactionType {
    income,
    expense
};


struct Transaction{
    int id;
    int sender_inn;
    int reciever_inn;
    unsigned long long ammount;
    TransactionType type;
    int month;
    int year;
};