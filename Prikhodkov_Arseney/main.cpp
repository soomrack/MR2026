#include <string>
#include <vector>
#include "Person.h"
#include "Simulation.h"
#include "Employer.h"

using RUB = unsigned long long;

int main()
{
    Employer liceum{0, "000 000 000 001"};
    Employment teacher(0, 0, 0, 20000, 0, 12, 6, 2026, 2027, true);

    Person person;
    person.name = "Arseney";
    person.passport_id = 0;
    person.age = 20;
    person.deth_chance = 0.001;
    person.suicide_chance = 0.001;
    person.experience = 7;
    person.contracts.push_back(teacher);
    person.employers.push_back(liceum);
    person.is_alive = true;
    person.INN  = "100 000 000 000";
    person.BankID = 0;
    Simulation sim(12, person);
    sim.start();
    
    return 0;
}