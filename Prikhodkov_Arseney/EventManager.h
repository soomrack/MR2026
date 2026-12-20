#pragma once
#include "Person.h"

class EventManager{
    private:
        std::vector<double> disease_weights;
    
    public:
    
        EventManager(Person person, unsigned int month);
        void set_chances();
        void start();
        void check_diseases();
        int create_diseases();
        void check_random_negative_financial_events();
        void check_random_positive_financial_events();
        void check_scheduled_financial_events();
        void check_career_events();
        void check_suicide();
        void check_death();
}