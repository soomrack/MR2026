#pragma once

#include <string>                                                 // Library for working with text lines
#include <cstdint>                                                // Library for fixed width integer types

using RUB = std::int64_t;                                         // Type for money amounts in whole rubles

double money_monthly_rate(double rate_year_percent);              // Function converts annual percent rate to effective monthly rate
double money_yearly_rate(double rate_month);                      // Function converts effective monthly rate to annual percent rate
RUB money_round(double value);                                    // Function rounds double to RUB with saturation at type limits
RUB money_annuity(RUB body, double rate_year_percent, int months);   // Function calculates monthly annuity payment
RUB money_accrue(RUB amount, double monthly_rate);                // Function calculates interest for one month on the amount
RUB money_inflate(RUB amount, double infl_year_percent, int months);   // Function recalculates amount with inflation for future months
RUB money_deflate(RUB amount, double infl_year_percent, int months);   // Function recalculates future amount into today purchasing power
RUB money_min(RUB a, RUB b);                                      // Function returns smaller of two money amounts
RUB money_max(RUB a, RUB b);                                      // Function returns larger of two money amounts
RUB money_clamp(RUB value, RUB low, RUB high);                    // Function clamps money amount into inclusive range
bool money_can_afford(RUB cash, RUB price);                       // Function checks if cash covers non-negative price
std::string money_format(RUB amount);                             // Function formats money amount with thousands separators
