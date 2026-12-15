#pragma once

#include "Money.h"                                                // Money helpers

// RF economy and social payments for 2026

constexpr RUB RF_MROT = 27093;                                    // MROT from 01.01.2026
constexpr RUB RF_MIN_RENT = 20000;                                // Cheap rent after bankruptcy
constexpr RUB RF_AUSTERITY_FOOD = 15000;                          // Tight food budget
constexpr RUB RF_AUSTERITY_UTILITIES = 5000;                      // Tight utility budget

constexpr double RF_INFLATION_YEAR = 7.0;                         // Overall inflation ~7%
constexpr double INFL_FOOD_YEAR = 7.0;                            // Food
constexpr double INFL_UTILITIES_YEAR = 9.6;                       // Utilities (July indexation)
constexpr double INFL_RENT_YEAR = 6.0;                            // Rent (yearly contract revision)
constexpr double INFL_HOUSEHOLD_YEAR = 6.5;                       // Household goods and hygiene
constexpr double INFL_CLOTHING_YEAR = 6.0;                        // Clothes and shoes
constexpr double INFL_PET_YEAR = 7.5;                             // Pet food and vet
constexpr double INFL_CAR_YEAR = 8.0;                             // Fuel, parts, insurance
constexpr double INFL_MEDICAL_YEAR = 8.0;                         // Medicine and clinics

constexpr int UTILITY_INDEXATION_MONTH = 7;                       // Utilities go up in July
constexpr int RENT_REVISION_MONTH = 9;                            // Rent goes up in September

constexpr RUB UNEMPLOYMENT_BENEFIT_MIN = 1863;                    // Min unemployment benefit
constexpr RUB UNEMPLOYMENT_BENEFIT_MAX_T1 = 15886;                // Max benefit, months 1..3
constexpr RUB UNEMPLOYMENT_BENEFIT_MAX_T2 = 6209;                 // Max benefit, months 4..6
constexpr double UNEMPLOYMENT_SHARE_T1 = 0.75;                    // 75% of salary in months 1..3
constexpr double UNEMPLOYMENT_SHARE_T2 = 0.60;                    // 60% of salary in months 4..6
constexpr int UNEMPLOYMENT_T1_MONTHS = 3;                         // First tier length

constexpr int SICK_MIN_EXPERIENCE_MONTHS = 6;                     // Under 6 months of work -> capped by MROT
constexpr int SICK_FULL_EXPERIENCE_MONTHS = 96;                   // 8+ years of work -> 100%
constexpr int SICK_MIDDLE_EXPERIENCE_MONTHS = 60;                 // 5..8 years of work -> 80%
constexpr RUB SICK_LEAVE_MAX_MONTHLY = 207462;                    // Max sick pay per month (6827.40/day)
