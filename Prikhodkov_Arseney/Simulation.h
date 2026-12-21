#pragma once
#include "Person.h"
#include "EventManager.h"
#include "BankAccount.h"
#include "Logger.h"
#include "TaxSystem.h"

class Simulation{
    private:
        EventManager event_manager;
        EventResults event_results;
        BankAccount bank_account;
        TaxSystem system;
        Logger logger;


    public:
        unsigned duration;
        Person person;
        int month;
        int year;
    
        Simulation(unsigned duration, Person person, int  start_month = 10, int start_year = 2026);

        void start();
        void step();
        void process_events();
        void update_people();
        void make_decisions();
        void process_economy();
        void logging();

        const BankAccount& get_bank_account() const;
        const TaxSystem& get_tax_system() const;
        const EventResults& get_event_results() const;
};