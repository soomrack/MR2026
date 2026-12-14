#pragma once

#include "Money.h"                                                // Money type and financial calculations

// Macroeconomic and social parameters of Russian Federation for 2026

constexpr RUB RF_MROT = 27093;                                    // Minimum monthly wage from 01.01.2026
constexpr RUB RF_MIN_RENT = 20000;                                // Typical minimum rent for a modest room in regions
constexpr RUB RF_AUSTERITY_FOOD = 15000;                          // Minimal monthly food budget per person
constexpr RUB RF_AUSTERITY_UTILITIES = 5000;                      // Minimal monthly utility budget

constexpr double RF_INFLATION_YEAR = 7.0;                         // Actual inflation in RF in 2026 (CBR estimate ~7%)
constexpr double INFL_FOOD_YEAR = 7.0;                            // Annual food price growth
constexpr double INFL_UTILITIES_YEAR = 9.6;                       // Annual utility tariff indexation in 2026
constexpr double INFL_RENT_YEAR = 6.0;                            // Annual rental housing price growth
constexpr double INFL_PET_YEAR = 7.5;                             // Annual pet food and vet service growth
constexpr double INFL_CAR_YEAR = 8.0;                             // Annual fuel, parts and insurance growth
constexpr double INFL_MEDICAL_YEAR = 8.0;                         // Annual medicine and clinic price growth

constexpr RUB UNEMPLOYMENT_BENEFIT_MIN = 1863;                    // Minimum unemployment benefit from 01.02.2026
constexpr RUB UNEMPLOYMENT_BENEFIT_MAX_T1 = 15886;                // Maximum benefit in first 3 months of unemployment
constexpr RUB UNEMPLOYMENT_BENEFIT_MAX_T2 = 6209;                 // Maximum benefit in months 4..6 of unemployment
constexpr double UNEMPLOYMENT_SHARE_T1 = 0.75;                    // 75% of average earnings in first 3 months
constexpr double UNEMPLOYMENT_SHARE_T2 = 0.60;                    // 60% of average earnings in months 4..6
constexpr int UNEMPLOYMENT_T1_MONTHS = 3;                         // Duration of the first benefit tier in months

constexpr int SICK_MIN_EXPERIENCE_MONTHS = 6;                     // Below 6 months of experience benefit is capped by MROT
constexpr int SICK_FULL_EXPERIENCE_MONTHS = 96;                   // 8 years of experience gives 100% of earnings
constexpr int SICK_MIDDLE_EXPERIENCE_MONTHS = 60;                 // 5..8 years of experience gives 80% of earnings
constexpr RUB SICK_LEAVE_MAX_MONTHLY = 207462;                    // Max sick leave in 2026: 6 827.40 rub/day * 30.4 days
