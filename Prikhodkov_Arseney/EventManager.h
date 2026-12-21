#pragma once
#include "Person.h"
#include "Transaction.h"
#include <vector>
#include <string>
#include <random>


struct FinancialEvent {
    unsigned long long amount;
    TransactionType type;
    TransactionCategory category;
};


struct EventResults{
    int passes;
    std::vector<FinancialEvent> financial_events;
    bool is_dead;
    std::vector<std::string> messages;
};


class EventManager{
    private:
        std::vector<double> disease_weights;
        double phone_broken_chance;
        double lost_something_expensive_chanse;
        double taxi_chase;
        double someones_birthday_present;
        double royalty_chanse;
        double tradein_chanse;
        EventResults results;
        bool is_in_relationship = false;

    
    public:
        Person person;
        int month;
        int year;

        EventManager();
        void set_chances();
        EventResults start(Person& person, int month, int year, std::mt19937& gen);
        void check_diseases(std::mt19937& gen);
        int create_diseases(std::mt19937& gen);
        void check_random_negative_financial_events(std::mt19937& gen);
        void check_random_positive_financial_events(std::mt19937& gen);
        void check_scheduled_financial_events();
        void check_career_events();
        void check_suicide(std::mt19937& gen);

        void check_self_development_events(std::mt19937& gen);
        void check_household_events(std::mt19937& gen);
        void check_relationship_events(std::mt19937& gen);
        void check_relaxation_events(std::mt19937& gen);
        void check_social_events(std::mt19937& gen);

        void check_accidents(std::mt19937& gen);
};