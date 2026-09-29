#pragma once
#include <string>
#include <vector>
#include "Employer.h"

class Person {
public:
    std::string name;
    int age;
    unsigned long long money;
    bool is_single;
    double relationship_chance;
    bool is_illness;
    double free_week_time;
    double deth_chance;
    unsigned long long monthly_expenses;
    int experience;
    double suicide_chance;
    std::vector<Employer> Jobs;
};