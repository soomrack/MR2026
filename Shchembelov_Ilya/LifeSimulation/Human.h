#pragma once

#include <string>                                                 // Library for working with text lines
#include <iostream>                                               // Library for console input and output
#include <cstdint>                                                // Library for fixed width integer types

using RUB = std::int64_t;                                         // Type for money amounts in rubles

struct Human {                                                    // Creating struct for human state
  std::string name;                                               // Human name
  RUB cash = 0;                                                   // Attribute for current amount of cash
  RUB salary = 0;                                                 // Attribute for monthly main salary
  RUB salary2 = 0;                                                // Attribute for monthly second job income
  RUB food = 0;                                                   // Attribute for monthly food expenses
  RUB utilities = 0;                                              // Attribute for monthly utility expenses
  RUB rent = 0;                                                   // Attribute for monthly rent expenses
  RUB mortgage_payment = 0;                                       // Attribute for monthly mortgage payment
  RUB total_income = 0;                                           // Attribute for total income for all the time
  RUB total_expense = 0;                                          // Attribute for total expenses for all the time
  bool alive = true;                                              // Attribute for human being alive
  bool bankrupt = false;                                          // Attribute for human bankruptcy
};

void human_init(Human& h, const std::string& name);               // Function to initialize human with starting values
void human_live_month(Human& h);                                  // Function for simulation of one month of life
void human_print(const Human& h);                                 // Function to print human state


void human_init(Human& h, const std::string& name) {
  h.name = name;
}


void human_live_month(Human& h) {
  // Monthly life cycle of the human will be described here
}


void human_print(const Human& h) {
  std::cout << h.name << " cash: " << h.cash << std::endl;
}
