#pragma once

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

    void log_transaction(const Transaction& transaction);
};