#include "Simulation.h"
#include "Person.h"
#include "Transaction.h"
#include "Employment.h"
#include "EventManager.h"
#include "TaxSystem.h"
#include "Expense.h"
#include "TaxDeduction.h"
#include <iostream>
#include <random>
#include <string>
#include <vector>
#include <string>


std::mt19937 gen(std::random_device{}());


Simulation::Simulation(unsigned duration, Person person, int start_month, int start_year)
  : event_manager(),
    event_results(),
    bank_account(0, person.passport_id, 80000),
    logger(),
    system(0.13, start_year)
{
    this->duration = duration;
    this->person = person;
    this->month = start_month;
    this->year = start_year;
    system.close_tax_year();
}


void Simulation::step(){
    if (month<12)
    {
        month++;
    }
    else if (month==12){
        month = 1;
        year++;
    }
    event_results.messages.clear();
    process_events();

    event_results.messages.insert(
        event_results.messages.begin(),
        "############" + std::to_string(month) +
        "-" + std::to_string(year) + "############"
    );
    if (!person.is_alive)
    {
        logging();
        return;
    }
    update_people();
    make_decisions();
    process_economy();
    logging();
}


void Simulation::start() {
    logger.clear_comments();
    logger.clear_simulation_logs();
    for (unsigned stepper = 0; stepper < duration; stepper++) {
        if(person.is_alive) 
            step();
    }
}


void Simulation::process_events(){
    this->event_results = event_manager.start(person, month, year, gen);
    if (event_results.is_dead)
        person.is_alive = false;
}


void Simulation::update_people(){

}


void Simulation::make_decisions(){

}


void Simulation::process_economy(){

    for(FinancialEvent& event: event_results.financial_events){
        Transaction transaction(0, "", person.INN, event.amount, 
                        event.type, event.category, month, year);
        if(transaction.type == TransactionType::income){
            if (transaction.category == TransactionCategory::salary){
                system.register_income(transaction.ammount);
                unsigned long long tax = system.calculate_withholding(transaction.ammount);
                system.register_tax_withheld(tax);
                transaction.ammount -= tax;
            }
            bank_account.deposit(transaction);
        } else {
            if(!bank_account.withdraw(transaction)){
                event_results.messages.push_back(
                    "[" + std::to_string(month) + "-" + std::to_string(year) + "] " +
                    "You're bankrot"
                );
                person.is_alive = false;
                logging();
                return;
            }
            if (transaction.category == TransactionCategory::medicine){
                TaxDeduction medicine(0, DeductionType::medical, transaction.ammount, month, year);
                system.register_expense(medicine);
            }
        }
    }


    for (Employment contract: person.contracts){
        unsigned long long gross = contract.calculate_gross(person.experience, event_results.passes, gen);
        std::string employer_inn = "";
        for (const auto& employer : person.employers) {
        if (employer.id == contract.get_employer_id()) {
            employer_inn = employer.inn;
        }
        if (!employer_inn.empty()) {
            Transaction transaction(0, employer_inn, person.INN, gross, TransactionType::income, TransactionCategory::salary, month, year);
            system.register_income(transaction.ammount);
            unsigned long long tax = system.calculate_withholding(transaction.ammount);
            system.register_tax_withheld(tax);
            transaction.ammount -= tax;
            bank_account.deposit(transaction);
        }
        else{
            event_results.messages.push_back(
                    "[" + std::to_string(month) + "-" + std::to_string(year) + "] " +
                    "WTF?"
                );
            }
        }
    }


    for (Expense expense: person.expenses){
        expense.update_with_inflation(1.013); // рассчитывал, как корень со степенью 12 при ставке 17% годовых
        Transaction transaction(0, "", person.INN, expense.get_amount(), 
                                TransactionType::expense, expense.category, month, year);
        if(!bank_account.withdraw(transaction)){
            event_results.messages.push_back(
                    "[" + std::to_string(month) + "-" + std::to_string(year) + "] " +
                    "You're bankrot"
                );
                person.is_alive = false;
                logging();
                return;
        }
        if(expense.category == TransactionCategory::sport){
            TaxDeduction sport(0, DeductionType::sport, transaction.ammount, month, year);
            system.register_expense(sport);
        }
    }


    Transaction parents_scholarship(0, "", person.INN, 20000, TransactionType::income, 
                                    TransactionCategory::other, month, year);
    bank_account.deposit(parents_scholarship);


    Transaction scholarship(0, "", person.INN, 3000, TransactionType::income, 
                            TransactionCategory::other, month, year);
    system.register_income(scholarship.ammount);
    unsigned long long tax = system.calculate_withholding(scholarship.ammount);
    system.register_tax_withheld(tax);
    scholarship.ammount -= tax;
    bank_account.deposit(scholarship);

    if (month == 12){
        unsigned long long refund = system.close_tax_year();
        Transaction refunder(0, "", person.INN, refund, TransactionType::income, 
                            TransactionCategory::other, month, year);
        bank_account.deposit(refunder);
        event_results.messages.push_back(
                    "[" + std::to_string(month) + "-" + std::to_string(year) + "] " +
                    "Your refund is: " + std::to_string(refund)
                );
    }
}


void Simulation::logging(){
    logger.log_person_state(person, bank_account, month, year);
    logger.log_step(event_results, month,year);
    logger.log_transaction(bank_account.get_transactions());
    logger.log_comments(event_results.messages);
    logger.log_tax_history(system.get_year_history());
}

const BankAccount& Simulation::get_bank_account() const{
    return bank_account;
}

const TaxSystem& Simulation::get_tax_system() const{
    return system;
}

const EventResults& Simulation::get_event_results() const{
    return event_results;
}