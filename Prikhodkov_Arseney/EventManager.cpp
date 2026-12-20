#include "Simulation.h"
#include "Person.h"
#include <iostream>
#include <random>
#include <string>
#include <vector>
#include <map>
#include <string>

std::mt19937 gen(std::random_device{}());

int passes;
bool is_dead = false;
std::vector<unsigned long long> expenses;
std::vector<unsigned long long> incomes;

EventManager::EventManager(Person person, unsigned int month){
    this->person = person;
    this->month = month;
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

EventResults start(){
    passes = 0;
    incomes.clear();
    expenses.clear();
    EventResults results;
    check_diseases();
    check_random_negative_financial_events();
    check_random_positive_financial_events();
    check_scheduled_financial_events();
    check_career_events();
    check_suicide();
    results.passes = passes;
    results.expenses = expenses;
    results.incomes = incomes;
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

void EventManager::check_diseases()
{
    
    int dist = create_diseases(gen);
    if (disease == 0)
        passes = 0;

    if (disease <= 20)
    {
        std::cout << "Just cold, never mind" << std::endl;
        passes = 0;
    }
    else if (disease <= 60)
    {
        std::cout << "You should take some days off and go to doctor"
                  << std::endl;
        passes = 3;
    }
    else if (disease <= 80)
    {
        std::cout << "You should go to hospital!" << std::endl;
        passes = 14;
    }
    else if (disease <= 90)
    {
        std::cout << "Maybe you will die..." << std::endl;
        passes = 30;
    }
    else
    {
        std::cout << "This is extremely serious!" << std::endl;
        passes = 90;
    }

    std::uniform_real_distribution<double> death_dist(0.0, 1.0);

    if (death_dist(gen) < disease / 100.0)
    {
        std::cout << "Game over, you die" << std::endl;
        is_dead = true;
    }
}


void EventManager::check_scheduled_financial_events(){
    if (month == 6 || month == 10 || month == 3){
       cout<<"You have conduct classes"<<endl;
       incomes.push_back(17 000);
    }
    if (month == 1){
        cout<<"You have new year present"<<endl;
        incomes.push_back(5 000);
    }
    if (month == 6){
        cout<<"You have birthday present"<<endl;
        incomes.push_back(5 000);
    }
}


void EventManager::check_random_negative_financial_events(){
    if (std::uniform_real_distribution<double>(0.0, 1.0)(gen) < phone_broken_chance) {
        cout << "Your phone was broken" << endl;
        expenses.push_back(16 000);
    }
    if (std::uniform_real_distribution<double>(0.0, 1.0)(gen) < lost_something_expensive_chanse) {
        cout << "You lost something expensive" << endl;
        expenses.push_back(3 000);
    }
    if (passes!=0){
        cout << "Your need to buy some pills" << endl;
        expenses.push_back(passes * 100);
    }
    if (std::uniform_real_distribution<double>(0.0, 1.0)(gen) < taxi_chase) {
        cout << "Your should go buy taxy" << endl;
        expenses.push_back(1 000);
    }
    if (std::uniform_real_distribution<double>(0.0, 1.0)(gen) < someones_birthday_present) {
        cout << "Your should buy present forsomeone's birthday" << endl;
        expenses.push_back(2 000);
    }
}


void EventManager::check_random_positive_financial_events(){
    if (std::uniform_real_distribution<double>(0.0, 1.0)(gen) < royalty_chanse) {
        cout << "Your take royalty from your projects" << endl;
        incomes.push_back(5 000);
    }
    if (std::uniform_real_distribution<double>(0.0, 1.0)(gen) < tradein_chanse) {
        cout << "You have some trading profit" << endl;
        incomes.push_back(1 000);
    }
}


void EventManager::check_career_events(){

}


void EventManager::check_suicide(){
    if (month == 1){
        if (std::uniform_real_distribution<double>(0.0, 1.0)(gen) < person.suicide_chance + 0.2){
            cout << "You have commited suicide" << endl;
            is_dead = true;
        }
    } else if( month == 5){
        if (std::uniform_real_distribution<double>(0.0, 1.0)(gen) < person.suicide_chance + 0.5){
            cout << "You have commited suicide" << endl;
            is_dead = true;
        }
    } else if (std::uniform_real_distribution<double>(0.0, 1.0)(gen) < person.suicide_chance){
            cout << "You have commited suicide" << endl;
            is_dead= true;
        }
}