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
  RUB total_income = 0;                                           // Attribute for total net income for all the time
  RUB total_expense = 0;                                          // Attribute for total expenses for all the time

  RUB salary = 0;                                                 // Attribute for monthly main job gross salary
  RUB salary2 = 0;                                                // Attribute for monthly second job gross salary
  bool has_second_job = false;                                    // Attribute for having permanent second job
  double salary_indexation = 4.5;                                 // Attribute for annual salary indexation in percent
  int work_rating = 70;                                           // Attribute for work performance rating in range 0..100
  int work_experience_months = 24;                                // Attribute for total work experience affecting sick leave pay
  int probation_months_left = 0;                                  // Attribute for remaining probation period on current job
  int jobs_lost = 0;                                              // Attribute for total number of dismissals

  bool has_side_job = false;                                      // Attribute for active temporary side job
  int side_job_months_left = 0;                                   // Attribute for remaining months of temporary side job
  int months_in_deficit = 0;                                      // Attribute for consecutive months with negative cash
  RUB side_job_income = 30000;                                    // Attribute for monthly gross side job income
  int side_jobs_total = 0;                                        // Attribute for total number of side jobs taken

  int unemployed_months = 0;                                      // Attribute for remaining months without main job
  int unemployment_months_total = 0;                              // Attribute for duration of current unemployment period
  int sick_months = 0;                                            // Attribute for remaining months on sick leave
  bool depressed = false;                                         // Attribute for depression reducing work rating and blocking bonus

  RUB work_income_this_year = 0;                                  // Attribute for cumulative gross work income for progressive NDFL
  RUB ndfl_paid_this_year = 0;                                    // Attribute for NDFL paid since last tax return
  RUB ndfl_paid_total = 0;                                        // Attribute for total NDFL paid for all the time
  RUB medical_spent_this_year = 0;                                // Attribute for medical expenses eligible for social deduction
  RUB total_medical_spent = 0;                                    // Attribute for total medical expenses for all the time

  RUB total_salary_income = 0;                                    // Attribute for net salary income received
  RUB total_bonus_income = 0;                                     // Attribute for net bonuses received
  RUB total_deposit_interest = 0;                                 // Attribute for interest earned on savings account
  RUB total_tax_refund = 0;                                       // Attribute for total tax deductions received
  RUB total_other_income = 0;                                     // Attribute for benefits, cashback, gifts and inheritance

  RUB food = 0;                                                   // Attribute for monthly food expenses
  RUB utilities = 0;                                              // Attribute for monthly utility expenses
  RUB rent = 0;                                                   // Attribute for monthly rent expenses
  double infl_food = 7.0;                                         // Attribute for annual food inflation in percent
  double infl_utilities = 9.6;                                    // Attribute for annual utility inflation in percent
  double infl_rent = 6.0;                                         // Attribute for annual rent inflation in percent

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
RUB human_total_income(const Human& h);                           // Function returns contractual net monthly work income after NDFL
RUB human_total_loan_debt(const Human& h);                        // Function returns sum of consumer and MFO loan debts
RUB human_monthly_loan_payments(const Human& h);                  // Function returns sum of monthly consumer and MFO loan payments
RUB human_monthly_expenses(const Human& h);                       // Function returns sum of regular monthly expenses including loan payments
void human_ensure_cash(Human& h, RUB target);                     // Function withdraws from deposit until cash reaches target or deposit runs out
void human_move_to_deposit(Human& h, RUB amount);                 // Function transfers surplus cash to savings account
void human_change_happiness(Human& h, int delta);                 // Function changes happiness clamped into 0..100
void human_print(const Human& h);                                 // Function to print human financial and credit state
