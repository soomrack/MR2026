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
    if (!is_dead) {
    check_random_negative_financial_events(gen);
    check_random_positive_financial_events(gen);
    check_scheduled_financial_events();
    check_career_events();

    check_self_development_events(gen);
    check_household_events(gen);
    check_relationship_events(gen);
    check_relaxation_events(gen);
    check_social_events(gen);

    check_suicide(gen);

    if (!is_dead)
        check_accidents(gen);
    }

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

void EventManager::check_self_development_events(std::mt19937& gen)
{
    std::uniform_real_distribution<double> chance(0.0, 1.0);

    if (chance(gen) < 0.06) {
        results.messages.push_back(
            "[" + std::to_string(month) + "-" + std::to_string(year) + "] " +
            "You bought an online course"
        );

        financial_events.push_back({
            4500,
            TransactionType::expense,
            TransactionCategory::other
        });
    }

    if (chance(gen) < 0.10) {
        results.messages.push_back(
            "[" + std::to_string(month) + "-" + std::to_string(year) + "] " +
            "You bought several books"
        );

        financial_events.push_back({
            1800,
            TransactionType::expense,
            TransactionCategory::other
        });
    }

    if (chance(gen) < 0.07) {
        results.messages.push_back(
            "[" + std::to_string(month) + "-" + std::to_string(year) + "] " +
            "You decided to start going to the gym"
        );

        financial_events.push_back({
            3000,
            TransactionType::expense,
            TransactionCategory::sport
        });
    }

    if (chance(gen) < 0.04) {
        results.messages.push_back(
            "[" + std::to_string(month) + "-" + std::to_string(year) + "] " +
            "You bought some sports equipment"
        );

        financial_events.push_back({
            5000,
            TransactionType::expense,
            TransactionCategory::sport
        });
    }

    if (chance(gen) < 0.05) {
        results.messages.push_back(
            "[" + std::to_string(month) + "-" + std::to_string(year) + "] " +
            "You discovered a new hobby"
        );

        financial_events.push_back({
            3500,
            TransactionType::expense,
            TransactionCategory::entertainment
        });
    }

    if (chance(gen) < 0.025) {
        results.messages.push_back(
            "[" + std::to_string(month) + "-" + std::to_string(year) + "] " +
            "You visited a professional conference"
        );

        financial_events.push_back({
            6000,
            TransactionType::expense,
            TransactionCategory::other
        });
    }

    if (chance(gen) < 0.08) {
        results.messages.push_back(
            "[" + std::to_string(month) + "-" + std::to_string(year) + "] " +
            "You bought a new computer game"
        );

        financial_events.push_back({
            2500,
            TransactionType::expense,
            TransactionCategory::entertainment
        });
    }

    if (chance(gen) < 0.025) {
        results.messages.push_back(
            "[" + std::to_string(month) + "-" + std::to_string(year) + "] " +
            "You sold some old hobby equipment"
        );

        financial_events.push_back({
            4000,
            TransactionType::income,
            TransactionCategory::other
        });
    }
}

void EventManager::check_household_events(std::mt19937& gen)
{
    std::uniform_real_distribution<double> chance(0.0, 1.0);

    if (chance(gen) < 0.12) {
        results.messages.push_back(
            "[" + std::to_string(month) + "-" + std::to_string(year) + "] " +
            "You bought some new clothes"
        );

        financial_events.push_back({
            4500,
            TransactionType::expense,
            TransactionCategory::other
        });
    }

    if (chance(gen) < 0.20) {
        results.messages.push_back(
            "[" + std::to_string(month) + "-" + std::to_string(year) + "] " +
            "You ordered food delivery"
        );

        financial_events.push_back({
            1200,
            TransactionType::expense,
            TransactionCategory::food
        });
    }

    if (chance(gen) < 0.025) {
        results.messages.push_back(
            "[" + std::to_string(month) + "-" + std::to_string(year) + "] " +
            "Some household appliance broke"
        );

        financial_events.push_back({
            7000,
            TransactionType::expense,
            TransactionCategory::other
        });
    }

    if (chance(gen) < 0.08) {
        results.messages.push_back(
            "[" + std::to_string(month) + "-" + std::to_string(year) + "] " +
            "You bought something unnecessary because of a discount"
        );

        financial_events.push_back({
            2000,
            TransactionType::expense,
            TransactionCategory::other
        });
    }

    if (chance(gen) < 0.10) {
        results.messages.push_back(
            "[" + std::to_string(month) + "-" + std::to_string(year) + "] " +
            "An old subscription was renewed"
        );

        financial_events.push_back({
            499,
            TransactionType::expense,
            TransactionCategory::entertainment
        });
    }

    if (chance(gen) < 0.035) {
        results.messages.push_back(
            "[" + std::to_string(month) + "-" + std::to_string(year) + "] " +
            "You had to repair your electronic device"
        );

        financial_events.push_back({
            3500,
            TransactionType::expense,
            TransactionCategory::other
        });
    }

    if (chance(gen) < 0.15) {
        results.messages.push_back(
            "[" + std::to_string(month) + "-" + std::to_string(year) + "] " +
            "You bought some household supplies"
        );

        financial_events.push_back({
            1000,
            TransactionType::expense,
            TransactionCategory::other
        });
    }

    if (chance(gen) < 0.025) {
        results.messages.push_back(
            "[" + std::to_string(month) + "-" + std::to_string(year) + "] " +
            "You received a refund for a previous purchase"
        );

        financial_events.push_back({
            1500,
            TransactionType::income,
            TransactionCategory::other
        });
    }

    if (chance(gen) < 0.015) {
        results.messages.push_back(
            "[" + std::to_string(month) + "-" + std::to_string(year) + "] " +
            "You had to call a plumber"
        );

        financial_events.push_back({
            4000,
            TransactionType::expense,
            TransactionCategory::other
        });
    }

    if (chance(gen) < 0.04) {
        results.messages.push_back(
            "[" + std::to_string(month) + "-" + std::to_string(year) + "] " +
            "You switched to a more expensive mobile plan"
        );

        financial_events.push_back({
            700,
            TransactionType::expense,
            TransactionCategory::other
        });
    }
}

void EventManager::check_relationship_events(std::mt19937& gen)
{
    std::uniform_real_distribution<double> chance(0.0, 1.0);

    if (!is_in_relationship) {
        if (chance(gen) < person.relationship_chance) {

            results.messages.push_back(
                "[" + std::to_string(month) + "-" + std::to_string(year) + "] " +
                "You met someone interesting"
            );

            if (chance(gen) < 0.6) {
                is_in_relationship = true;

                results.messages.push_back(
                    "[" + std::to_string(month) + "-" + std::to_string(year) + "] " +
                    "You started a romantic relationship"
                );

                financial_events.push_back({
                    1500,
                    TransactionType::expense,
                    TransactionCategory::entertainment
                });
            }
            else {
                results.messages.push_back(
                    "[" + std::to_string(month) + "-" + std::to_string(year) + "] " +
                    "You went on a date, but nothing serious happened"
                );

                financial_events.push_back({
                    1200,
                    TransactionType::expense,
                    TransactionCategory::entertainment
                });
            }
        }
    }

    else {

        if (chance(gen) < 0.45) {
            results.messages.push_back(
                "[" + std::to_string(month) + "-" + std::to_string(year) + "] " +
                "You went on a romantic date"
            );

            financial_events.push_back({
                2000,
                TransactionType::expense,
                TransactionCategory::entertainment
            });
        }

        if (chance(gen) < 0.15) {
            results.messages.push_back(
                "[" + std::to_string(month) + "-" + std::to_string(year) + "] " +
                "You bought a present for your partner"
            );

            financial_events.push_back({
                3500,
                TransactionType::expense,
                TransactionCategory::gift
            });
        }

        if (chance(gen) < 0.06) {
            results.messages.push_back(
                "[" + std::to_string(month) + "-" + std::to_string(year) + "] " +
                "You went on a romantic trip together"
            );

            financial_events.push_back({
                12000,
                TransactionType::expense,
                TransactionCategory::transport
            });
        }

        if (month == 1 && chance(gen) < 0.1) {
            results.messages.push_back(
                "[" + std::to_string(month) + "-" + std::to_string(year) + "] " +
                "You celebrated your relationship anniversary"
            );

            financial_events.push_back({
                5000,
                TransactionType::expense,
                TransactionCategory::gift
            });
        }

        if (chance(gen) < 0.025) {
            results.messages.push_back(
                "[" + std::to_string(month) + "-" + std::to_string(year) + "] " +
                "Your partner gave you a financial gift"
            );

            financial_events.push_back({
                3000,
                TransactionType::income,
                TransactionCategory::gift
            });
        }

        if (chance(gen) < 0.07) {
            results.messages.push_back(
                "[" + std::to_string(month) + "-" + std::to_string(year) + "] " +
                "You had a serious argument with your partner"
            );
        }

        if (chance(gen) < 0.025) {
            is_in_relationship = false;

            results.messages.push_back(
                "[" + std::to_string(month) + "-" + std::to_string(year) + "] " +
                "You broke up with your partner"
            );

            financial_events.push_back({
                1500,
                TransactionType::expense,
                TransactionCategory::entertainment
            });
        }

        if (chance(gen) < 0.01) {
            results.messages.push_back(
                "[" + std::to_string(month) + "-" + std::to_string(year) + "] " +
                "You proposed to your partner"
            );

            financial_events.push_back({
                25000,
                TransactionType::expense,
                TransactionCategory::gift
            });
        }

        if (chance(gen) < 0.005) {
            is_in_relationship = false;

            results.messages.push_back(
                "[" + std::to_string(month) + "-" + std::to_string(year) + "] " +
                "You got married!"
            );

            financial_events.push_back({
                80000,
                TransactionType::expense,
                TransactionCategory::other
            });
        }
    }
}

void EventManager::check_accidents(std::mt19937& gen)
{
    std::uniform_real_distribution<double> chance(0.0, 1.0);

    if (chance(gen) < person.deth_chance) {

        results.messages.push_back(
            "[" + std::to_string(month) + "-" + std::to_string(year) + "] " +
            "You died in an accident"
        );

        is_dead = true;
        return;
    }

    if (chance(gen) < 0.025) {
        results.messages.push_back(
            "[" + std::to_string(month) + "-" + std::to_string(year) + "] " +
            "You fell and injured yourself"
        );

        financial_events.push_back({
            2500,
            TransactionType::expense,
            TransactionCategory::medicine
        });

        passes += 2;
    }

    if (chance(gen) < 0.008) {
        results.messages.push_back(
            "[" + std::to_string(month) + "-" + std::to_string(year) + "] " +
            "You got into a car accident"
        );

        financial_events.push_back({
            8000,
            TransactionType::expense,
            TransactionCategory::other
        });

        passes += 3;
    }

    if (chance(gen) < 0.015) {
        results.messages.push_back(
            "[" + std::to_string(month) + "-" + std::to_string(year) + "] " +
            "You accidentally damaged someone else's property"
        );

        financial_events.push_back({
            4000,
            TransactionType::expense,
            TransactionCategory::other
        });
    }

    if (chance(gen) < 0.005) {
        results.messages.push_back(
            "[" + std::to_string(month) + "-" + std::to_string(year) + "] " +
            "You lost your important documents"
        );

        financial_events.push_back({
            1500,
            TransactionType::expense,
            TransactionCategory::other
        });
    }
}

void EventManager::check_relaxation_events(std::mt19937& gen)
{
    std::uniform_real_distribution<double> chance(0.0, 1.0);

    if (chance(gen) < 0.10) {
        results.messages.push_back(
            "[" + std::to_string(month) + "-" + std::to_string(year) + "] " +
            "You went to the cinema"
        );

        financial_events.push_back({
            1200,
            TransactionType::expense,
            TransactionCategory::entertainment
        });
    }

    if (chance(gen) < 0.12) {
        results.messages.push_back(
            "[" + std::to_string(month) + "-" + std::to_string(year) + "] " +
            "You visited a nice restaurant"
        );

        financial_events.push_back({
            2500,
            TransactionType::expense,
            TransactionCategory::food
        });
    }

    if (chance(gen) < 0.035) {
        results.messages.push_back(
            "[" + std::to_string(month) + "-" + std::to_string(year) + "] " +
            "You visited a music concert"
        );

        financial_events.push_back({
            4500,
            TransactionType::expense,
            TransactionCategory::entertainment
        });
    }

    if (chance(gen) < 0.04) {
        results.messages.push_back(
            "[" + std::to_string(month) + "-" + std::to_string(year) + "] " +
            "You spent a weekend outside the city"
        );

        financial_events.push_back({
            6000,
            TransactionType::expense,
            TransactionCategory::transport
        });
    }

    if (chance(gen) < 0.025) {
        results.messages.push_back(
            "[" + std::to_string(month) + "-" + std::to_string(year) + "] " +
            "You visited a local festival"
        );

        financial_events.push_back({
            3500,
            TransactionType::expense,
            TransactionCategory::entertainment
        });
    }

    if (chance(gen) < 0.025) {
        results.messages.push_back(
            "[" + std::to_string(month) + "-" + std::to_string(year) + "] " +
            "You went on a short trip across Russia"
        );

        financial_events.push_back({
            18000,
            TransactionType::expense,
            TransactionCategory::transport
        });
    }

    if (chance(gen) < 0.015) {
        results.messages.push_back(
            "[" + std::to_string(month) + "-" + std::to_string(year) + "] " +
            "You went on vacation"
        );

        financial_events.push_back({
            45000,
            TransactionType::expense,
            TransactionCategory::transport
        });
    }

    if (chance(gen) < 0.008) {
        results.messages.push_back(
            "[" + std::to_string(month) + "-" + std::to_string(year) + "] " +
            "You travelled abroad!"
        );

        financial_events.push_back({
            95000,
            TransactionType::expense,
            TransactionCategory::transport
        });
    }

    if (chance(gen) < 0.001) {
        results.messages.push_back(
            "[" + std::to_string(month) + "-" + std::to_string(year) + "] " +
            "You finally visited Europe!"
        );

        financial_events.push_back({
            150000,
            TransactionType::expense,
            TransactionCategory::transport
        });
    }

    if (chance(gen) < 0.035) {
        results.messages.push_back(
            "[" + std::to_string(month) + "-" + std::to_string(year) + "] " +
            "You decided to relax at a spa"
        );

        financial_events.push_back({
            4000,
            TransactionType::expense,
            TransactionCategory::entertainment
        });
    }

    if (chance(gen) < 0.04) {
        results.messages.push_back(
            "[" + std::to_string(month) + "-" + std::to_string(year) + "] " +
            "You bought a new board game"
        );

        financial_events.push_back({
            2500,
            TransactionType::expense,
            TransactionCategory::entertainment
        });
    }

    if (chance(gen) < 0.025) {
        results.messages.push_back(
            "[" + std::to_string(month) + "-" + std::to_string(year) + "] " +
            "Your friends invited you on a spontaneous trip"
        );

        financial_events.push_back({
            9000,
            TransactionType::expense,
            TransactionCategory::transport
        });
    }

    if (chance(gen) < 0.07) {
        results.messages.push_back(
            "[" + std::to_string(month) + "-" + std::to_string(year) + "] " +
            "You rented a bicycle or an electric scooter"
        );

        financial_events.push_back({
            500,
            TransactionType::expense,
            TransactionCategory::transport
        });
    }

    if (month >= 5 && month <= 9 && chance(gen) < 0.02) {
        results.messages.push_back(
            "[" + std::to_string(month) + "-" + std::to_string(year) + "] " +
            "You spent a few days at the seaside"
        );

        financial_events.push_back({
            35000,
            TransactionType::expense,
            TransactionCategory::transport
        });
    }

    if (chance(gen) < 0.02) {
        results.messages.push_back(
            "[" + std::to_string(month) + "-" + std::to_string(year) + "] " +
            "You booked a weekend at a hotel"
        );

        financial_events.push_back({
            8000,
            TransactionType::expense,
            TransactionCategory::entertainment
        });
    }
}

void EventManager::check_social_events(std::mt19937& gen)
{
    if (std::uniform_real_distribution<double>(0.0, 1.0)(gen) < 0.08) {
        results.messages.push_back(
            "[" + std::to_string(month) + "-" + std::to_string(year) + "] " +
            "You met your friends in a cafe"
        );
        financial_events.push_back({1500, TransactionType::expense, TransactionCategory::food});
    }

    if (std::uniform_real_distribution<double>(0.0, 1.0)(gen) < 0.04) {
        results.messages.push_back(
            "[" + std::to_string(month) + "-" + std::to_string(year) + "] " +
            "You organized a party"
        );
        financial_events.push_back({7000, TransactionType::expense, TransactionCategory::entertainment});
    }

    if (std::uniform_real_distribution<double>(0.0, 1.0)(gen) < 0.06) {
        results.messages.push_back(
            "[" + std::to_string(month) + "-" + std::to_string(year) + "] " +
            "You went for a walk with your friends"
        );
        financial_events.push_back({500, TransactionType::expense, TransactionCategory::transport});
    }

    if (std::uniform_real_distribution<double>(0.0, 1.0)(gen) < 0.025) {
        results.messages.push_back(
            "[" + std::to_string(month) + "-" + std::to_string(year) + "] " +
            "You visited an old friend"
        );
        financial_events.push_back({3000, TransactionType::expense, TransactionCategory::transport});
    }


    if (std::uniform_real_distribution<double>(0.0, 1.0)(gen) < 0.025) {
        results.messages.push_back(
            "[" + std::to_string(month) + "-" + std::to_string(year) + "] " +
            "You visited your relatives"
        );
        financial_events.push_back({3000, TransactionType::expense, TransactionCategory::transport});
    }

    if (std::uniform_real_distribution<double>(0.0, 1.0)(gen) < 0.02) {
        results.messages.push_back(
            "[" + std::to_string(month) + "-" + std::to_string(year) + "] " +
            "You bought a present for your parents"
        );
        financial_events.push_back({3000, TransactionType::expense, TransactionCategory::gift});
    }

    if (std::uniform_real_distribution<double>(0.0, 1.0)(gen) < 0.01) {
        results.messages.push_back(
            "[" + std::to_string(month) + "-" + std::to_string(year) + "] " +
            "Your relative asked you for financial help"
        );
        financial_events.push_back({5000, TransactionType::expense, TransactionCategory::other});
    }

    if (std::uniform_real_distribution<double>(0.0, 1.0)(gen) < 0.005) {
        results.messages.push_back(
            "[" + std::to_string(month) + "-" + std::to_string(year) + "] " +
            "Your relatives gave you some money"
        );
        financial_events.push_back({5000, TransactionType::income, TransactionCategory::gift});
    }


    if (std::uniform_real_distribution<double>(0.0, 1.0)(gen) < 0.03) {
        results.messages.push_back(
            "[" + std::to_string(month) + "-" + std::to_string(year) + "] " +
            "You were invited to a birthday party"
        );
        financial_events.push_back({2500, TransactionType::expense, TransactionCategory::gift});
    }

    if (std::uniform_real_distribution<double>(0.0, 1.0)(gen) < 0.008) {
        results.messages.push_back(
            "[" + std::to_string(month) + "-" + std::to_string(year) + "] " +
            "You were invited to a wedding"
        );
        financial_events.push_back({7000, TransactionType::expense, TransactionCategory::gift});
    }

    if (month == 12 && std::uniform_real_distribution<double>(0.0, 1.0)(gen) < 0.5) {
        results.messages.push_back(
            "[" + std::to_string(month) + "-" + std::to_string(year) + "] " +
            "You celebrated New Year with your friends"
        );
        financial_events.push_back({5000, TransactionType::expense, TransactionCategory::entertainment});
    }


    if (std::uniform_real_distribution<double>(0.0, 1.0)(gen) < 0.04) {
        results.messages.push_back(
            "[" + std::to_string(month) + "-" + std::to_string(year) + "] " +
            "You met an interesting person"
        );
        financial_events.push_back({1000, TransactionType::expense, TransactionCategory::entertainment});
    }

    if (std::uniform_real_distribution<double>(0.0, 1.0)(gen) < 0.02) {
        results.messages.push_back(
            "[" + std::to_string(month) + "-" + std::to_string(year) + "] " +
            "You attended a networking event"
        );
        financial_events.push_back({1500, TransactionType::expense, TransactionCategory::other});
    }

    if (std::uniform_real_distribution<double>(0.0, 1.0)(gen) < 0.015) {
        results.messages.push_back(
            "[" + std::to_string(month) + "-" + std::to_string(year) + "] " +
            "You joined a community of people with similar interests"
        );
        financial_events.push_back({2000, TransactionType::expense, TransactionCategory::other});
    }


    // Неприятные социальные ситуации
    if (std::uniform_real_distribution<double>(0.0, 1.0)(gen) < 0.01) {
        results.messages.push_back(
            "[" + std::to_string(month) + "-" + std::to_string(year) + "] " +
            "Your friend asked you to lend some money"
        );
        financial_events.push_back({5000, TransactionType::expense, TransactionCategory::other});
    }

    if (std::uniform_real_distribution<double>(0.0, 1.0)(gen) < 0.005) {
        results.messages.push_back(
            "[" + std::to_string(month) + "-" + std::to_string(year) + "] " +
            "Your friend returned the money he borrowed"
        );
        financial_events.push_back({3000, TransactionType::income, TransactionCategory::other});
    }

    if (std::uniform_real_distribution<double>(0.0, 1.0)(gen) < 0.003) {
        results.messages.push_back(
            "[" + std::to_string(month) + "-" + std::to_string(year) + "] " +
            "You accidentally damaged someone's property"
        );
        financial_events.push_back({3000, TransactionType::expense, TransactionCategory::other});
    }
}