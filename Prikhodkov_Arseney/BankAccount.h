#pragma once
#include <vector>
#include "Transaction.h"


class BankAccount{
    private:
        std::vector<Transaction> transactions;
        unsigned long long balance;
        int id;
        int owner_id;
        int last_transaction_id;


    public:
        BankAccount(int id, int owner_id, unsigned long long balance);
        void deposit(Transaction transaction);
        bool withdraw(Transaction transaction);
        const std::vector<Transaction>& get_transactions() const;
        unsigned long long get_balance() const;

};