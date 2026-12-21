#pragma once
#include <string>
#include <vector>
#include "Employment.h"
#include "Employer.h"
#include "Expense.h"

class Person {
public:
    std::string name;
    int age;
    unsigned int passport_id;
    unsigned long long money;
    bool is_single;
    bool is_alive;
    double relationship_chance;
    double free_week_time;
    double deth_chance;
    int experience;
    double suicide_chance;
    std::vector<Employment> contracts;
    std::vector<Employer> employers;
    std::vector<Expense> expenses;
    std::string INN;
    int BankID;
};