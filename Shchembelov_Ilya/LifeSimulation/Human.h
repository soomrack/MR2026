#pragma once

#include <string>                                                 // Library for working with text lines
#include "Money.h"                                                // Money type and financial calculations
#include "Bank.h"                                                 // Structs and functions for banks and accounts

constexpr int MAX_CREDITS = 3;                                    // Maximum simultaneous consumer loans and MFO loans

struct Human {                                                    // Creating struct for human state
  std::string name;                                               // Human name
  Bank* bank = nullptr;                                           // Pointer to main bank of the human
  Bank* mfo = nullptr;                                            // Pointer to microfinance organization
  int debit_acc = -1;                                             // Index of debit account in main bank
  int deposit_acc = -1;                                           // Index of savings account in main bank

  RUB cash = 0;                                                   // Attribute for current amount of cash
  RUB salary = 0;                                                 // Attribute for monthly main salary
  RUB salary2 = 0;                                                // Attribute for monthly second job income
  RUB total_income = 0;                                           // Attribute for total income for all the time
  RUB total_expense = 0;                                          // Attribute for total expenses for all the time

  RUB food = 0;                                                   // Attribute for monthly food expenses
  RUB utilities = 0;                                              // Attribute for monthly utility expenses
  RUB rent = 0;                                                   // Attribute for monthly rent expenses

  int loan_accs[MAX_CREDITS] = {-1, -1, -1};                      // Indices of consumer loan accounts, -1 means free slot
  int mfo_accs[MAX_CREDITS] = {-1, -1, -1};                       // Indices of MFO loan accounts, -1 means free slot
  int credit_score = 700;                                         // Attribute for credit rating in range 300..850
  int credits_taken = 0;                                          // Attribute for total consumer loans taken
  int micro_taken = 0;                                            // Attribute for total MFO loans taken
  int refinancings_count = 0;                                     // Attribute for number of debt refinancings
  RUB total_borrowed = 0;                                         // Attribute for total borrowed principal
  RUB total_interest_paid = 0;                                    // Attribute for total interest paid on consumer and MFO loans

  int overdue_months = 0;                                         // Attribute for consecutive months with missed payments
  RUB overdue_amount = 0;                                         // Attribute for unpaid scheduled payments
  int late_payments_count = 0;                                    // Attribute for total number of missed payments
  int last_overdue_year = 0;                                      // Attribute for year of latest missed payment
  int last_overdue_month = 0;                                     // Attribute for month of latest missed payment
  RUB total_penalties_paid = 0;                                   // Attribute for total penalties capitalized into debt

  bool has_apartment = false;                                     // Attribute for apartment ownership
  RUB apartment_price = 8000000;                                  // Attribute for purchase price of the apartment
  bool has_mortgage = false;                                      // Attribute for active mortgage
  RUB mortgage_debt = 0;                                          // Attribute for remaining mortgage debt
  RUB mortgage_payment = 0;                                       // Attribute for monthly mortgage payment
  int mortgage_months_left = 0;                                   // Attribute for remaining mortgage term
  bool mortgage_newly_opened = false;                             // Flag to skip first payment in opening month
  RUB total_mortgage_interest = 0;                                // Attribute for total mortgage interest paid
  RUB mortgage_interest_this_year = 0;                            // Attribute for mortgage interest paid this year
  RUB mortgage_refund_total = 0;                                  // Attribute for lifetime mortgage tax refund

  bool alive = true;                                              // Attribute for human being alive
  int happiness = 80;                                             // Attribute for happiness in range 0..100
  bool bankrupt = false;                                          // Attribute for completed court bankruptcy
  bool bankruptcy_in_progress = false;                            // Attribute for ongoing court bankruptcy
  int bankruptcy_months_left = 0;                                 // Attribute for remaining months of court procedure
  int credit_ban_months_left = 0;                                 // Attribute for remaining months of credit moratorium
  RUB total_bankruptcy_cost = 0;                                  // Attribute for total legal fees paid

  int current_year = 2026;                                        // Attribute for current simulation year
  int current_month = 9;                                          // Attribute for current simulation month
};

void human_init(Human& h, const std::string& name, Bank& bank);   // Function to initialize human with starting values
void human_attach_accounts(Human& h, int debit, int deposit);     // Function to attach debit and deposit account indices
void human_attach_mfo(Human& h, Bank& mfo);                       // Function to attach microfinance organization
void human_live_month(Human& h, int year, int month);             // Function for simulation of one month of life
RUB human_total_income(const Human& h);                           // Function returns sum of main and second job monthly income
RUB human_total_loan_debt(const Human& h);                        // Function returns sum of consumer and MFO loan debts
RUB human_monthly_loan_payments(const Human& h);                  // Function returns sum of monthly consumer and MFO loan payments
RUB human_monthly_expenses(const Human& h);                       // Function returns sum of regular monthly expenses including loan payments
void human_ensure_cash(Human& h, RUB target);                     // Function withdraws from deposit until cash reaches target or deposit runs out
void human_move_to_deposit(Human& h, RUB amount);                 // Function transfers surplus cash to savings account
void human_change_happiness(Human& h, int delta);                 // Function changes happiness clamped into 0..100
void human_print(const Human& h);                                 // Function to print human financial and credit state
