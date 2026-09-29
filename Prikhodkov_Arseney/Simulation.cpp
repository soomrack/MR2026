#include "Simulation.h"
#include "Person.h"
#include <iostream>
#include <random>
#include <string>
#include <vector>

std::mt19937 gen(std::random_device{}());

int passed = 0;
// std::vector<int> 

int RandomDisease()
{
    std::vector<double> weights(100);

    weights[0] = 473.89;

    for (int i = 1; i <= 20; i++)
        weights[i] = 9.397-i*0.463;

    for (int i = 21; i <= 60; i++)
        weights[i] = 2.439-(i-21)*0.061;

    for (int i = 61; i <= 80; i++)
        weights[i] = 0.0699-(i-61)*0.0021;

    for (int i = 81; i <= 90; i++)
        weights[i] = 0.0204-(i-81)*0.0016;

    for (int i = 91; i <= 99; i++)
        weights[i] = 0.0164-(i-91)*0.00013;

    std::discrete_distribution<int> dist(weights.begin(), weights.end());

    return dist(gen);
}

Simulation::Simulation(unsigned duration, Person person, int start_month, int start_year) {
    this->duration = duration;
    this->person = person;
    this->month = start_month;
    this->year = start_year;
}

void Simulation::RandomEventsChance(){
    int Disease = RandomDisease();
    if (1<=Disease & Disease<=20){
        std::cout<<"Just cold never mind"<<std::endl;
    }
    else if (21<=Disease & Disease<=61){
        std::cout<<"Well, it's unpleasent, you should take some days off and go to doctor"<<std::endl;
        passed += 21;
        std::uniform_real_distribution<double> dist(0.0, person.Jobs.size());
    }
    else if (61<=Disease & Disease<=80){
        passed += 14*7;
        std::cout<<"It's realy seriously! You should go to hospital!"<<std::endl;
    }
    else if (81<=Disease & Disease<=90){
        passed += 30*7;
        std::cout<<"F*ck! It's terrible! May be . . . May be you will die . . ."<<std::endl;
    }
    else if (91<=Disease & Disease<=99){
        passed += 90*7;
        std::cout<<"Have you already choosen your casket? Or you'll make drugs?"<<std::endl;
    }
    std::uniform_real_distribution<double> dist(0.0, 1.0);
    if (dist(gen) < Disease/100){
        std::cout<<"Game ower you die"<<std::endl;
        duration = 0;
        return;
    }
}

void Simulation::step(){
    if (month<12){month++;}
    else if (month==12){
        month = 1;
        year++;
        person.monthly_expenses *= 1.17;
    }
    Simulation::RandomEventsChance();
    Simulation::check_money();
    std::cout<<"На "<<month<<"."<<year<<" у "<<person.name<<" в наличии "<<person.money<<" RUB"<<std::endl;
    passed = 0;
}

void Simulation::DesigionMake(){
    return;
}

void Simulation::start() {
    for (unsigned i = 0; i < duration; i++) {
        step();
    }
}

unsigned long long Simulation::check_money(){
    if(person.age <= 22){ person.money += 20'000; }
    person.money -= person.monthly_expenses;
    for(auto job: person.Jobs){
        if (job.EnDcoNtRacTYEaR > year || (job.EnDcoNtRacTYEaR == year & job.EnDcoNtRacTMOnTh >= month)){
            std::cout<<"Начислена зарпалата: "<<job.get_salary(0)<<std::endl;
            person.money += job.get_salary(0);
        } else if (job.EnDcoNtRacTYEaR == year & job.EnDcoNtRacTMOnTh + 1 == month){
            person.money += job.get_hollidays_sallary();
        }
    }
    return 0;
}