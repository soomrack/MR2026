#include <string>
#include <vector>
#include "Person.h"
#include "Simulation.h"
#include "Employer.h"
#include "Expense.h"

using RUB = unsigned long long;

int main()
{
    Employer liceum{0, "000 000 000 001"};
    Employment teacher(0, 0, 0, 20000, 0, 12, 6, 2026, 2027, true);

std::vector<Expense> expenses{
    Expense("food", 15000, TransactionCategory::food, true),
    Expense("gym", 3000, TransactionCategory::sport, true),
    Expense("funny_time", 5000, TransactionCategory::entertainment, true),
    Expense("home_help", 2000, TransactionCategory::other, true),
    Expense("services", 1000, TransactionCategory::other, true),
    Expense("transport_card", 1800, TransactionCategory::transport, true)
};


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
    person.expenses = expenses;
    Simulation sim(12, person);
    sim.start();
    
    return 0;
}