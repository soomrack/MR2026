#pragma once

#include <string>                                                 // Strings
#include <cstdint>                                                // Fixed-width integers

using RUB = std::int64_t;                                         // Money in whole rubles

double money_monthly_rate(double rate_year_percent);              // Annual percent to monthly rate
double money_yearly_rate(double rate_month);                      // Monthly rate to annual percent
RUB money_round(double value);                                    // Round to rubles, clip to int64 limits
RUB money_annuity(RUB body, double rate_year_percent, int months);   // Monthly loan payment
RUB money_accrue(RUB amount, double monthly_rate);                // Interest for one month
RUB money_inflate(RUB amount, double infl_year_percent, int months);   // Same basket after N months
RUB money_deflate(RUB amount, double infl_year_percent, int months);   // Future money in today's prices
RUB money_min(RUB a, RUB b);                                      // Smaller amount
RUB money_max(RUB a, RUB b);                                      // Larger amount
RUB money_clamp(RUB value, RUB low, RUB high);                    // Clip value to [low, high]
bool money_can_afford(RUB cash, RUB price);                       // Enough cash for a non-negative price
std::string money_format(RUB amount);                             // 1234567 -> "1 234 567"
