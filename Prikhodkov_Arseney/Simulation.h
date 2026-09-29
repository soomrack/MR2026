#pragma once
#include "Person.h"

class Simulation{
    public:
        unsigned duration;
        Person person;
        int month;
        int year;

        Simulation(unsigned duration, Person person, int  start_month = 10, int start_year = 2026);

        void RandomEventsChance();
        void step();
        void DesigionMake();
        void start();
        unsigned long long check_money();
};