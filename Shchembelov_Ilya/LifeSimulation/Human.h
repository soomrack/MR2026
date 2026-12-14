#pragma once

#include <string>                                                 // Library for working with text lines
#include <iostream>                                               // Library for console input and output
#include <cstdint>                                                // Library for fixed width integer types

class Human {                                                     // Creating class for human
private:
  std::string _name;                                              // Attribute for human name
  float _money = 0.0;                                             // Attribute for current amount of money
  float _salary = 0.0;                                            // Attribute for monthly salary
  float _food_expenses = 0.0;                                     // Attribute for monthly food expenses
  float _utility_expenses = 0.0;                                  // Attribute for monthly utility expenses
  float _rent_expenses = 0.0;                                     // Attribute for monthly rent expenses
  float _mortgage_expenses = 0.0;                                 // Attribute for monthly mortgage payment
public:
  Human(std::string name);                                        // Creates object and configures human name
  void live_month();                                              // Method for simulation of one month of life
  void set_money(float value);                                    // Method to set up current amount of money
  void set_salary(float value);                                   // Method to set up monthly salary
  void set_food_expenses(float value);                            // Method to set up monthly food expenses
  void set_utility_expenses(float value);                         // Method to set up monthly utility expenses
  void set_rent_expenses(float value);                            // Method to set up monthly rent expenses
  void set_mortgage_expenses(float value);                        // Method to set up monthly mortgage payment
  std::string get_name();                                         // Method returns human name
  float get_money();                                              // Method returns current amount of money
  float get_salary();                                             // Method returns monthly salary
  float get_food_expenses();                                      // Method returns monthly food expenses
  float get_utility_expenses();                                   // Method returns monthly utility expenses
  float get_rent_expenses();                                      // Method returns monthly rent expenses
  float get_mortgage_expenses();                                  // Method returns monthly mortgage payment
};


Human::Human(std::string name) {
  _name = name;
}


void Human::live_month() {
  // Monthly life cycle of the human will be described here
}


void Human::set_money(float value) {
  _money = value;
  #ifdef DEBUG
    std::cout << "New amount of money is set to " << _money << std::endl;
  #endif
}

void Human::set_salary(float value) {
  _salary = value;
  #ifdef DEBUG
    std::cout << "New monthly salary is set to " << _salary << std::endl;
  #endif
}

void Human::set_food_expenses(float value) {
  _food_expenses = value;
  #ifdef DEBUG
    std::cout << "New monthly food expenses are set to " << _food_expenses << std::endl;
  #endif
}

void Human::set_utility_expenses(float value) {
  _utility_expenses = value;
  #ifdef DEBUG
    std::cout << "New monthly utility expenses are set to " << _utility_expenses << std::endl;
  #endif
}

void Human::set_rent_expenses(float value) {
  _rent_expenses = value;
  #ifdef DEBUG
    std::cout << "New monthly rent expenses are set to " << _rent_expenses << std::endl;
  #endif
}

void Human::set_mortgage_expenses(float value) {
  _mortgage_expenses = value;
  #ifdef DEBUG
    std::cout << "New monthly mortgage payment is set to " << _mortgage_expenses << std::endl;
  #endif
}


std::string Human::get_name() {
  return _name;
}

float Human::get_money() {
  return _money;
}

float Human::get_salary() {
  return _salary;
}

float Human::get_food_expenses() {
  return _food_expenses;
}

float Human::get_utility_expenses() {
  return _utility_expenses;
}

float Human::get_rent_expenses() {
  return _rent_expenses;
}

float Human::get_mortgage_expenses() {
  return _mortgage_expenses;
}
