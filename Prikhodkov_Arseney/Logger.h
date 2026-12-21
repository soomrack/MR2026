#pragma once
#include <vector>
#include <string>
#include "Transaction.h"
#include "Person.h"
#include "BankAccount.h"
#include "EventManager.h"
#include "TaxYear.h"

class Logger {
public:
    void log_person_state(
        const Person& person,
        const BankAccount& account,
        int month,
        int year
    );

    void log_step(
        const EventResults& results,
        int month,
        int year
    );

    void log_transaction(const std::vector<Transaction>& transactions);

    void log_tax_history(const std::vector<TaxYear>& years);
    
    void log_comments(std::vector<std::string>& messages);
    void clear_comments();
    void clear_simulation_logs();
};