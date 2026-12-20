#include "BankAccount.h"
#include "Transaction.h"


BankAccount::BankAccount(int id, int owner_id, unsigned long long balance)
{
    this->id = id;
    this->owner_id = owner_id;
    this->balance = balance;
}


void BankAccount::deposit(Transaction transaction){
    if (transaction.type != TransactionType::income)
        return;
    this->balance += transaction.ammount;
    this->transactions.push_back(transaction);
    transaction.id = ++last_transaction_id;
}


bool BankAccount::withdraw(Transaction transaction){
    if (transaction.type != TransactionType::expense)
        return;
    if (transaction.ammount > balance)
        return false
    this->balance -= transaction.ammount;
    this->transactions.push_back(transaction);
    transaction.id = ++last_transaction_id;
    return true
}


std::vector<Transaction> BankAccount::get_transactions(){
    return transactions;
}


unsigned long long BankAccount::get_balance(){
    return balance;
}