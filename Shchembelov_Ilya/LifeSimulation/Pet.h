#pragma once

#include <string>                                                 // Strings
#include "Money.h"                                                // Money helpers

struct Human;                                                     // Forward declaration

constexpr int CAT_LIFESPAN_MONTHS = 180;                          // Cat lives ~15 years
constexpr int DOG_LIFESPAN_MONTHS = 144;                          // Dog lives ~12 years
constexpr RUB CAT_MONTHLY_COST = 3000;                            // Cat food and litter
constexpr RUB DOG_MONTHLY_COST = 5000;                            // Dog food and care
constexpr RUB PET_VET_YEARLY = 5000;                              // Yearly vaccination
constexpr double PET_ILLNESS_CHANCE = 0.01;                       // Monthly chance of pet illness
constexpr RUB PET_VET_MIN = 10000;                                // Min vet bill
constexpr RUB PET_VET_MAX = 40000;                                // Max vet bill
constexpr int NEW_PET_WAIT_MIN = 2;                               // Min months before new pet
constexpr int NEW_PET_WAIT_MAX = 5;                               // Max months before new pet

struct Pet {                                                      // Household pet
  bool has_pet = true;                                            // Has a pet
  bool is_dog = false;                                            // false = cat, true = dog
  int age_months = 36;                                            // Age in months
  int lifespan_months = CAT_LIFESPAN_MONTHS;                      // Expected lifespan
  RUB monthly_cost = 3000;                                        // Monthly food cost
  RUB vet_yearly_cost = 5000;                                     // Yearly vet checkup
  double infl_year = 7.5;                                         // Yearly price growth %
  int months_without_pet = 0;                                     // Months since pet died
  int months_until_new_pet = 0;                                   // Wait before adopting
  int pets_total = 1;                                             // Total pets owned
  RUB total_spent = 0;                                            // Total money spent on pets
};

void pet_init(Pet& p);                                            // Init starting pet (3-year-old cat)
std::string pet_kind_name(const Pet& p);                          // "Кот" or "Собака"
void pet_spend(Human& h, RUB amount);                             // Pay pet expense from cash
void pet_monthly(Human& h, int year, int month);                  // One month of pet care
void pet_austerity(Pet& p);                                       // Cheaper food after bankruptcy
void pet_print(const Pet& p);                                     // Print pet info
