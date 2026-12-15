#pragma once

#include "Money.h"                                                // Money helpers

struct Human;                                                     // Forward declaration

constexpr int CAR_MAX_AGE_MONTHS = 180;                           // 15 years: replace if broken and affordable
constexpr int CAR_TOTAL_LOSS_AGE_MONTHS = 96;                     // 8+ years: check if repair is worth it
constexpr double CAR_DEPRECIATION_YEAR = 0.10;                    // -10% of new price per year
constexpr double CAR_MIN_VALUE_SHARE = 0.20;                      // Floor price for a working car
constexpr double CAR_BROKEN_VALUE_SHARE = 0.10;                   // Scrap/parts price for a broken car
constexpr double CAR_OVERPRICED_REPAIR_SHARE = 0.70;              // Repair above 70% of value -> sell
constexpr double TRAFFIC_FINE_CHANCE = 0.03;                      // Monthly chance of traffic fine
constexpr RUB TRAFFIC_FINE_MIN = 500;                             // Min fine
constexpr RUB TRAFFIC_FINE_MAX = 3000;                            // Max typical fine
constexpr double CAR_ACCIDENT_CHANCE = 0.005;                     // Monthly chance of accident
constexpr RUB ACCIDENT_DEDUCTIBLE = 20000;                        // CASCO deductible
constexpr int CAR_INSURANCE_MONTH = 1;                            // OSAGO/CASCO paid in January

struct Car {                                                      // Personal car
  bool has_car = true;                                            // Owns a car
  int age_months = 0;                                             // Age in months
  RUB fuel_cost = 10000;                                          // Monthly fuel
  RUB taxi_cost = 15000;                                          // Monthly taxi while broken
  RUB insurance_yearly = 20000;                                   // Yearly OSAGO + CASCO
  RUB repair_min = 24000;                                         // Min repair bill
  RUB repair_max = 90000;                                         // Max repair bill
  RUB new_car_price = 1800000;                                    // Price of a new car
  RUB repair_cost = 0;                                            // Current repair bill
  bool broken = false;                                            // Car needs repair
  int repairs_total = 0;                                          // Repairs count
  RUB total_spent = 0;                                            // Total money spent on car
  double infl_year = 8.0;                                         // Yearly price growth %
  double break_chance = 0.04;                                     // Monthly breakdown chance
};

void car_init(Car& c);                                            // Init car
RUB car_market_value(const Car& c);                               // Current resale value
void car_spend(Human& h, RUB amount);                             // Pay car expense from cash
void car_monthly(Human& h, int year, int month);                  // One month of car ownership
void car_print(const Car& c);                                     // Print car info
