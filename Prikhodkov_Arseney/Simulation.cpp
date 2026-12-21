#include "Simulation.h"
#include "Person.h"
#include "Transaction.h"
#include "Employment.h"
#include "EventManager.h"
#include <iostream>
#include <random>
#include <string>
#include <vector>
#include <map>
#include <string>


std::mt19937 gen(std::random_device{}());


Simulation::Simulation(unsigned duration, Person person, int start_month, int start_year)
  : event_manager(),
    event_results(),
    bank_account(0, person.passport_id, 80000),
    logger()
{
    this->duration = duration;
    this->person = person;
    this->month = start_month;
    this->year = start_year;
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
        Transaction transaction(0, "", person.INN, event.amount, event.type, event.category, month, year);
        if(transaction.type == TransactionType::income){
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
}


void Simulation::get_command(){

}


void Simulation::logging(){
    logger.log_person_state(person, bank_account, month, year);
    logger.log_step(event_results, month,year);
    logger.log_transaction(bank_account.get_transactions());
    logger.log_comments(event_results.messages);
}