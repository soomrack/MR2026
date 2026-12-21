#include "Simulation.h"
#include "Person.h"
#include "Transaction.h"
#include <iostream>
#include <random>
#include <string>
#include <vector>
#include <string>

int passes;
bool is_dead = false;
std::vector<FinancialEvent> financial_events;

EventManager::EventManager()
    : results()
{
    set_chances();
}

void EventManager::set_chances()
{
    disease_weights.resize(100, 0.0);

    disease_weights[0] = 473.89;

    for (int i = 1; i <= 20; i++)
        disease_weights[i] = 9.397 - i * 0.463;

    for (int i = 21; i <= 60; i++)
        disease_weights[i] = 2.439 - (i - 21) * 0.061;

    for (int i = 61; i <= 80; i++)
        disease_weights[i] = 0.0699 - (i - 61) * 0.0021;

    for (int i = 81; i <= 90; i++)
        disease_weights[i] = 0.0204 - (i - 81) * 0.0016;

    for (int i = 91; i <= 99; i++)
        disease_weights[i] = 0.0164 - (i - 91) * 0.00013;

    phone_broken_chance = 0.04;
    lost_something_expensive_chanse = 0.16;
    taxi_chase = 0.25;
    someones_birthday_present = 0.25;
    royalty_chanse = 0.33;
    tradein_chanse = 0.5;
}

EventResults EventManager::start(Person& person, int month, int year, std::mt19937& gen)
{
    this->person = person;
    this->month = month;
    this->year = year;
    passes = 0;
    financial_events.clear();
    results.messages.clear();
    check_diseases(gen);
    check_random_negative_financial_events(gen);
    check_random_positive_financial_events(gen);
    check_scheduled_financial_events();
    check_career_events();
    check_suicide(gen);
    results.passes = passes;
    results.financial_events = financial_events;
    results.is_dead = is_dead;
    return results;
}


int EventManager::create_diseases(std::mt19937& gen)
{
    std::discrete_distribution<int> dist(
        disease_weights.begin(),
        disease_weights.end()
    );

    return dist(gen);
}

void EventManager::check_diseases(std::mt19937& gen)
{
    
    int disease = create_diseases(gen);
    if (disease == 0)
        passes = 0;

    else if (disease <= 20)
    {   
        results.messages.push_back(
            "[" + std::to_string(month) + "-" + std::to_string(year) + "] " +
            "Just cold, never mind"
        );
        passes = 0;
    }
    else if (disease <= 60)
    {   
        results.messages.push_back(
            "[" + std::to_string(month) + "-" + std::to_string(year) + "] " +
            "You should take some days off and go to doctor"
        );
        passes = 3;
    }
    else if (disease <= 80)
    {   
        results.messages.push_back(
            "[" + std::to_string(month) + "-" + std::to_string(year) + "] " +
            "You should go to hospital!"
        );
        passes = 14;
    }
    else if (disease <= 90)
    {   
        results.messages.push_back(
            "[" + std::to_string(month) + "-" + std::to_string(year) + "] " +
            "Maybe you will die..."
        );
        passes = 30;
    }
    else
    {
        results.messages.push_back(
            "[" + std::to_string(month) + "-" + std::to_string(year) + "] " +
            "This is extremely serious!"
        );
    }

    std::uniform_real_distribution<double> death_dist(0.0, 1.0);

    if (death_dist(gen) < disease / 100.0)
    {   
        results.messages.push_back(
            "[" + std::to_string(month) + "-" + std::to_string(year) + "] " +
            "Game over, you die"
        );
        is_dead = true;
    }
}


void EventManager::check_scheduled_financial_events(){
    if (month == 6 || month == 10 || month == 3){
        results.messages.push_back(
            "[" + std::to_string(month) + "-" + std::to_string(year) + "] " +
            "You have conduct classes"
        );
       financial_events.push_back({20000, TransactionType::income, TransactionCategory::salary});
    }
    if (month == 1){
        results.messages.push_back(
            "[" + std::to_string(month) + "-" + std::to_string(year) + "] " +
            "You have new year present"
        );
        financial_events.push_back({5000, TransactionType::income, TransactionCategory::gift});
    }
    if (month == 6){
        results.messages.push_back(
            "[" + std::to_string(month) + "-" + std::to_string(year) + "] " +
            "You have birthday present"
        );
        financial_events.push_back({5000, TransactionType::income, TransactionCategory::gift});
    }
}


void EventManager::check_random_negative_financial_events(std::mt19937& gen){
    if (std::uniform_real_distribution<double>(0.0, 1.0)(gen) < phone_broken_chance) {
        results.messages.push_back(
            "[" + std::to_string(month) + "-" + std::to_string(year) + "] " +
            "Your phone was broken"
        );
        financial_events.push_back({16000, TransactionType::expense, TransactionCategory::other});
    }
    if (std::uniform_real_distribution<double>(0.0, 1.0)(gen) < lost_something_expensive_chanse) {
        results.messages.push_back(
            "[" + std::to_string(month) + "-" + std::to_string(year) + "] " +
            "You lost something expensive"
        );
        financial_events.push_back({3000, TransactionType::expense, TransactionCategory::other});
    }
    if (passes!=0){
        results.messages.push_back(
            "[" + std::to_string(month) + "-" + std::to_string(year) + "] " +
            "You need to buy some pills"
        );
        unsigned long long lpasses = passes;
        financial_events.push_back({lpasses*100, TransactionType::expense, TransactionCategory::medicine});
    }
    if (std::uniform_real_distribution<double>(0.0, 1.0)(gen) < taxi_chase) {
        results.messages.push_back(
            "[" + std::to_string(month) + "-" + std::to_string(year) + "] " +
            "You should go buy taxy"
        );
        financial_events.push_back({1000, TransactionType::expense, TransactionCategory::transport});
    }
    if (std::uniform_real_distribution<double>(0.0, 1.0)(gen) < someones_birthday_present) {
        results.messages.push_back(
            "[" + std::to_string(month) + "-" + std::to_string(year) + "] " +
            "You should buy present forsomeone's birthday"
        );
        financial_events.push_back({2000, TransactionType::expense, TransactionCategory::gift});
    }
}


void EventManager::check_random_positive_financial_events(std::mt19937& gen){
    if (std::uniform_real_distribution<double>(0.0, 1.0)(gen) < royalty_chanse) {
        results.messages.push_back(
            "[" + std::to_string(month) + "-" + std::to_string(year) + "] " +
            "You take royalty from your projects"
        );
        financial_events.push_back({5000, TransactionType::income, TransactionCategory::royalty});
    }
    if (std::uniform_real_distribution<double>(0.0, 1.0)(gen) < tradein_chanse) {
        results.messages.push_back(
            "[" + std::to_string(month) + "-" + std::to_string(year) + "] " +
            "You have some trading profit"
        );
        financial_events.push_back({1000, TransactionType::income, TransactionCategory::trading});
    }
}


void EventManager::check_career_events(){

}


void EventManager::check_suicide(std::mt19937& gen){
    if (month == 1){
        if (std::uniform_real_distribution<double>(0.0, 1.0)(gen) < person.suicide_chance + 0.2){
            results.messages.push_back(
            "[" + std::to_string(month) + "-" + std::to_string(year) + "] " +
            "You have commited suicide"
            );
            is_dead = true;
        }
    } else if( month == 5){
        if (std::uniform_real_distribution<double>(0.0, 1.0)(gen) < person.suicide_chance + 0.5){
            results.messages.push_back(
            "[" + std::to_string(month) + "-" + std::to_string(year) + "] " +
            "You have commited suicide"
            );
            is_dead = true;
        }
    } else if (std::uniform_real_distribution<double>(0.0, 1.0)(gen) < person.suicide_chance){
            results.messages.push_back(
            "[" + std::to_string(month) + "-" + std::to_string(year) + "] " +
            "You have commited suicide"
            );
            is_dead= true;
        }
}