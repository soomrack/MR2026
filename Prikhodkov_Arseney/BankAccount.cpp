#include "BankAccount.h"
#include "Transaction.h"
#include <vector>

BankAccount::BankAccount(int id, int owner_id, unsigned long long balance)
{
    this->id = id;
    this->owner_id = owner_id;
    this->balance = balance;
    this->last_transaction_id = 0;
}


void BankAccount::deposit(Transaction transaction){
    if (transaction.type != TransactionType::income)
        return;
    this->balance += transaction.ammount;
    this->transactions.push_back(transaction);
    transaction.id = ++last_transaction_id;
}


bool BankAccount::withdraw(Transaction transaction){
    if (transaction.ammount > balance)
        return false;
    this->balance -= transaction.ammount;
    transaction.id = ++last_transaction_id;
    this->transactions.push_back(transaction);
    return true;
}


const std::vector<Transaction>& BankAccount::get_transactions() const{
    return transactions;
}


unsigned long long BankAccount::get_balance() const{
    return balance;
}
