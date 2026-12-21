#pragma once
#include "Person.h"
#include "EventManager.h"
#include "BankAccount.h"
#include "Logger.h"

class Simulation{
    private:
        EventManager event_manager;
        EventResults event_results;
        BankAccount bank_account;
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
        // void get_person_by_id();
        void get_command();
        // const Employer* get_employer_by_id(unsigned int id);
        void logging();
};