#pragma once
#include "Person.h"

class EventManager{
    private:
    std::vector<double> disease_weights;

    EventManager(Person person, unsigned int month);
    void set_chances();
    void start();
    int check_diseases();
    void check_financial_events();
    void check_career_events();
    void check_suicide();
    void check_death();
}