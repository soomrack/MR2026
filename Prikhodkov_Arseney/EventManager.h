#pragma once
#include "Person.h"
#include <vector>


struct EventResults{
    int passes;
    std::vector<unsigned long long> expenses;
    std::vector<unsigned long long> incomes;
    bool is_dead;
};
class EventManager{
    private:
        std::vector<double> disease_weights;
    
    public:
        Person person;
        int month;
    
        EventManager(Person person, unsigned int month);
        void set_chances();
        EventResults start();
        void check_diseases();
        int create_diseases(std::mt19937& gen);
        void check_random_negative_financial_events();
        void check_random_positive_financial_events();
        void check_scheduled_financial_events();
        void check_career_events();
        void check_suicide();
};