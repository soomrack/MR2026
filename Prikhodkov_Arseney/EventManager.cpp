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
bool is_death = false;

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
}

void start(){
    passes = 0;
}


int EventManager::crate_diseases(std::mt19937& gen)
{
    std::discrete_distribution<int> dist(
        disease_weights.begin(),
        disease_weights.end()
    );

    return dist(gen);
}

void EventManager::check_diseases()
{
    int disease = generate_disease_severity(gen);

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
        passses = 3;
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
        is_death = true;
    }
}


void EventManager::check_scheduled_financial_events(){
    if (month == 6 || month == 10 || month == 3){
        // курсы у детей
    }
    if (month == 1){
        // Подарок на нг
    }
    if (month == 6){
        // ПОдарок на др
    }
}


void EventManager::check_random_negative_financial_events(){
    if (std::uniform_real_distribution<double>(0.0, 1.0)(gen) < 0.04) {
        cout << "Your phone was broken" << endl; // 16к затраты
    }
    if (std::uniform_real_distribution<double>(0.0, 1.0)(gen) < 0.16) {
        cout << "You lost something expensive" << endl; // 3к затраты
    }
    if (passes!=0){
        cout << "Your need to buy some pills" << endl;
        // затраты на лекарства упрощенно посчитаю как 100*passes
    }
    if (std::uniform_real_distribution<double>(0.0, 1.0)(gen) < 0.25) {
        cout << "Your should go buy taxy" << endl; // 1к затраты
    }
    if (std::uniform_real_distribution<double>(0.0, 1.0)(gen) < 0.25) {
        cout << "Your should buy present forsomeone's birthday" << endl; // 2к затраты
    }
}


void EventManager::check_random_positive_financial_events(){
    if (std::uniform_real_distribution<double>(0.0, 1.0)(gen) < 0.33) {
        cout << "Your take royalty from your projects" << endl; // 5к поступления
    }
    if (std::uniform_real_distribution<double>(0.0, 1.0)(gen) < 0.5) {
        cout << "You have some trading profit" << endl; // 1к поступления
    }
}