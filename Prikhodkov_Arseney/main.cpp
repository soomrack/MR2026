#include <stdio.h>
#include <string>
#include <vector>
#include "Person.h"
#include "Simulation.h"
#include "Employer.h"

using RUB = unsigned long long;

int main()
{
    Employer teacher(5, 2027, 20'000, 6);

    Person person;
    person.name = "Arseney";
    person.age = 20;
    person.money = 10'000;
    person.monthly_expenses = 20'000;
    person.deth_chance = 0.001;
    person.suicide_chance = 0.001;
    person.Jobs.push_back(teacher);
    person.is_alive = true;

    Simulation sim(12, person);
    sim.start();
    
    return 0;
}