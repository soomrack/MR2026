#pragma once

#include "Human.h"                                                // Struct and functions for human

constexpr RUB NDFL_THRESHOLD_1 = 2400000;                         // Annual income threshold for 13% NDFL rate
constexpr RUB NDFL_THRESHOLD_2 = 5000000;                         // Annual income threshold for 15% NDFL rate
constexpr RUB NDFL_THRESHOLD_3 = 20000000;                        // Annual income threshold for 18% NDFL rate
constexpr RUB NDFL_THRESHOLD_4 = 50000000;                        // Annual income threshold for 20% NDFL rate
constexpr double NDFL_RATE_1 = 0.13;                              // Base NDFL rate up to 2.4 million rubles per year
constexpr double NDFL_RATE_2 = 0.15;                              // NDFL rate on income from 2.4 to 5 million rubles
constexpr double NDFL_RATE_3 = 0.18;                              // NDFL rate on income from 5 to 20 million rubles
constexpr double NDFL_RATE_4 = 0.20;                              // NDFL rate on income from 20 to 50 million rubles
constexpr double NDFL_RATE_5 = 0.22;                              // NDFL rate on income above 50 million rubles

constexpr double TAX_REFUND_RATE = 0.13;                          // Property and social deductions return 13% of eligible expenses
constexpr RUB SOCIAL_REFUND_MAX = 19500;                          // Yearly cap of medical deduction: 150 000 * 13%
constexpr RUB MORTGAGE_REFUND_MAX = 390000;                       // Lifetime cap of mortgage interest deduction: 3 000 000 * 13%
constexpr int TAX_REFUND_MONTH = 4;                               // Month when annual tax return is paid

RUB tax_ndfl_on_annual(RUB annual_income);                        // Function calculates progressive NDFL on cumulative annual income
RUB tax_withhold_ndfl(Human& h, RUB gross_payment);               // Function withholds NDFL on work payment and updates yearly tax counters
RUB tax_calculate_refund(const Human& h);                         // Function returns eligible tax refund capped by NDFL paid this year
RUB tax_apply_refund(Human& h, int year, int month);              // Function pays tax refund in April and resets yearly tax counters
