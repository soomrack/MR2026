#pragma once

#include "Human.h"                                                // Human state

// Progressive NDFL brackets (yearly income)

constexpr RUB NDFL_THRESHOLD_1 = 2400000;                         // Up to 2.4M -> 13%
constexpr RUB NDFL_THRESHOLD_2 = 5000000;                         // Up to 5M -> 15%
constexpr RUB NDFL_THRESHOLD_3 = 20000000;                        // Up to 20M -> 18%
constexpr RUB NDFL_THRESHOLD_4 = 50000000;                        // Up to 50M -> 20%
constexpr double NDFL_RATE_1 = 0.13;                              // 13%
constexpr double NDFL_RATE_2 = 0.15;                              // 15%
constexpr double NDFL_RATE_3 = 0.18;                              // 18%
constexpr double NDFL_RATE_4 = 0.20;                              // 20%
constexpr double NDFL_RATE_5 = 0.22;                              // Above 50M -> 22%

constexpr double TAX_REFUND_RATE = 0.13;                          // Deduction rate
constexpr RUB SOCIAL_REFUND_MAX = 19500;                          // Max medical refund per year
constexpr RUB MORTGAGE_REFUND_MAX = 390000;                       // Max mortgage interest refund in lifetime
constexpr int TAX_REFUND_MONTH = 4;                               // Refund paid in April

RUB tax_ndfl_on_annual(RUB annual_income);                        // Tax on cumulative yearly income
RUB tax_withhold_ndfl(Human& h, RUB gross_payment);               // Withhold NDFL on a payment
RUB tax_calculate_refund(const Human& h);                         // Eligible refund capped by paid NDFL
RUB tax_apply_refund(Human& h, int year, int month);              // Pay April refund and reset counters
