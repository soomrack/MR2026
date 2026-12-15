#pragma once

#include "Human.h"                                                // Human state

// Illness chances and treatment costs

constexpr double COLD_CHANCE = 0.05;                              // Cold chance
constexpr RUB COLD_COST = 2000;                                   // Cold pharmacy cost
constexpr double FLU_CHANCE = 0.02;                               // Flu chance
constexpr RUB FLU_COST = 5000;                                    // Flu cost (1 month sick leave)
constexpr double POISONING_CHANCE = 0.01;                         // Food poisoning chance
constexpr RUB POISONING_COST = 4000;                              // Poisoning cost
constexpr double INJURY_CHANCE = 0.005;                           // Injury chance
constexpr RUB INJURY_COST = 35000;                                // Injury cost (1 month sick leave)
constexpr double HOSPITAL_CHANCE = 0.001;                         // Hospitalization chance
constexpr RUB HOSPITAL_COST = 90000;                              // Hospital cost (2 months sick leave)
constexpr double CHRONIC_CHANCE = 0.003;                          // Chronic disease chance (once in a lifetime)
constexpr RUB CHRONIC_MONTHLY_COST = 3000;                        // Chronic pills per month
constexpr int HEALTH_MAX_FLOOR = 40;                              // Min health_max

// Mood and depression

constexpr int DEPRESSION_ENTER_HAPPINESS = 20;                    // Below this depression starts
constexpr int DEPRESSION_EXIT_HAPPINESS = 40;                     // Above this depression ends
constexpr RUB THERAPY_MONTHLY_COST = 12000;                       // Monthly therapy cost
constexpr int RECOVERY_STEP = 2;                                  // Passive monthly recovery

// Household and financial events

constexpr int VACATION_MONTH = 7;                                 // Vacation in July
constexpr double VACATION_CHANCE = 0.40;                          // Vacation chance
constexpr RUB VACATION_COST = 90000;                              // Vacation cost
constexpr double GIFT_CHANCE = 0.02;                              // Monthly gift chance
constexpr double INHERITANCE_CHANCE = 0.0015;                     // Monthly inheritance chance
constexpr double APPLIANCE_BREAK_CHANCE = 0.015;                  // Appliance breakdown chance
constexpr RUB APPLIANCE_MIN = 8000;                               // Min appliance cost
constexpr RUB APPLIANCE_MAX = 45000;                              // Max appliance cost

constexpr int PROPERTY_TAX_MONTH = 11;                            // Property and vehicle taxes in November
constexpr RUB APARTMENT_TAX_YEARLY = 5000;                        // Apartment tax
constexpr RUB VEHICLE_TAX_YEARLY = 7500;                          // Car tax

void human_change_health(Human& h, int delta);                    // Change health (0 = death)
void event_illness(Human& h, int year, int month);                // Roll illnesses
void event_depression(Human& h, int year, int month);             // Depression entry, therapy, exit
void event_appliance_break(Human& h, int year, int month);        // Roll appliance breakdown
void event_annual_taxes(Human& h, int year, int month);           // November property taxes
void event_vacation(Human& h, int year, int month);               // July vacation
void event_random_income(Human& h, int year, int month);          // Gifts and inheritance
void event_life_drain(Human& h, int year, int month);             // Passive happiness drift
void event_recovery(Human& h, int year, int month);               // Passive health/mood recovery
void process_all_events(Human& h, int year, int month);           // Run all events in order
