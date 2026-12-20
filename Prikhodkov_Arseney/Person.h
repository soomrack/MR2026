#pragma once
#include <string>
#include <vector>
#include "Employment.h"
#include "Employer.h"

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
    unsigned long long monthly_expenses;
    int experience;
    double suicide_chance;
    std::vector<Employment> contracts;
    std::vector<Employer> employers;
    std::string INN;
    int BankID;
};