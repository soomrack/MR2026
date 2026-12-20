#include "Simulation.h"
#include "Person.h"
#include "Transaction.h"
#include "Employment.h"
#include <iostream>
#include <random>
#include <string>
#include <vector>
#include <map>
#include <string>


std::mt19937 gen(std::random_device{}());


Simulation::Simulation(unsigned duration, Person person, int  start_month = 10, int start_year = 2026){
    this->duration = duration;
    this->person = person;
    this->start_month = start_month;
    this->start_year = start_year;
    this->event_manager;
    this->event_results;
    this->bank_account(0, person.passport_id, 80000)
}


void Simulation::step(){
    if (start_month<12)
    {
        start_month++;
    }
    else if (start_month==12){
        start_month = 1;
        start_year++;
    }
    process_events();
    if (!person.alive)
        return;
    update_people();
    make_decisions();
    process_economy();
    get_command();
}


void Simulation::start() {
    for (unsigned stepper = 0; stepper < duration; stepper++) {
        if(person.is_alive) 
            step();
    }
}


void Simulation::process_events(){
    event_results = event_manager.start(person, start_month, gen);
    if (event_results.is_daed)
        person.is_alive = false;
}


void Simulation::update_people(){

}


void Simulation::make_decisions(){

}


void Simulation::process_economy(){
    for(unsigned long long transaction: event_results.financial_events){
        Transaction transaction(0, "", person.inn, transaction.ammount, transaction.type, transaction.category, start_month, start_year)
        if(transaction.type = income){
            bank_account.deposit(transaction)
        } else {
            if(!bank_account.withdraw(transaction)){
                std::cout << "You're bankrot" << endl;
                people.is_alive = false;
                return;
            }
        }
    }
    for (Employment contract: person.contracts){
        gross = contract.calculate_gross(person.experience, event_results.passes)
        Employer* employer = get_employer_by_id(contract.get_employer_id());
        if (employer != nullptr) {
            Transaction transaction(0, employer.inn, person.inn, gross, income, salary, start_month, start_year)
            bank_account.deposit(transaction)
        }
        else{
            std::cout << "WTF?" << std::endl;
        }
    }
}


void Simulation::get_command(){

}


const Employer* Simulation::get_employer_by_id(unsigned int id){
    for (const auto& employer : person.employers) {
        if (employer.get_id() == id) {
            return &employer;
        }
    }

    return nullptr;
}