#pragma once

#include <string>                                                 // Strings
#include "Money.h"                                                // Money helpers
#include "Bank.h"                                                 // Bank accounts
#include "Car.h"                                                  // Personal car
#include "Pet.h"                                                  // Household pet

constexpr int MAX_CREDITS = 3;                                    // Max active loans of each kind

struct Human {                                                    // Human state
  std::string name;                                               // Name
  Bank* bank = nullptr;                                           // Main bank
  Bank* mfo = nullptr;                                            // MFO
  int debit_acc = -1;                                             // Debit account index
  int deposit_acc = -1;                                           // Deposit account index

  RUB cash = 0;                                                   // Cash on hand
  RUB total_income = 0;                                           // Total net income
  RUB total_expense = 0;                                          // Total expenses

  RUB salary = 0;                                                 // Main job gross salary
  RUB salary2 = 0;                                                // Second job gross salary
  bool has_second_job = false;                                    // Has a second job
  double salary_indexation = 4.5;                                 // Yearly salary indexation %
  int work_rating = 70;                                           // Work performance (0..100)
  int work_experience_months = 24;                                // Total work experience
  int probation_months_left = 0;                                  // Probation months left
  int jobs_lost = 0;                                              // Times dismissed
  bool wants_mortgage = false;                                    // Housing strategy: true = mortgage, false = save cash

  bool has_side_job = false;                                      // Temporary side job active
  int side_job_months_left = 0;                                   // Months left on side job
  int months_in_deficit = 0;                                      // Months in a row with cash < 0
  RUB side_job_income = 30000;                                    // Side job gross pay
  int side_jobs_total = 0;                                        // Total side jobs taken

  int unemployed_months = 0;                                      // Months left without main job
  int unemployment_months_total = 0;                              // Length of current unemployment
  int sick_months = 0;                                            // Months left on sick leave
  bool depressed = false;                                         // Depression flag
  int depressed_months = 0;                                       // Months in current depression
  RUB total_therapy_spent = 0;                                    // Money spent on therapy

  RUB work_income_this_year = 0;                                  // Gross work income since January (for NDFL)
  RUB ndfl_paid_this_year = 0;                                    // NDFL paid since last tax return
  RUB ndfl_paid_total = 0;                                        // Total NDFL paid
  RUB medical_spent_this_year = 0;                                // Medical spending for tax deduction
  RUB total_medical_spent = 0;                                    // Total medical spending

  RUB total_salary_income = 0;                                    // Net salary received
  RUB total_bonus_income = 0;                                     // Net bonuses received
  RUB total_deposit_interest = 0;                                 // Deposit interest earned
  RUB total_tax_refund = 0;                                       // Tax refunds received
  RUB total_other_income = 0;                                     // Benefits, cashback, gifts, inheritance

  RUB food = 0;                                                   // Monthly food
  RUB utilities = 0;                                              // Monthly utilities
  RUB rent = 0;                                                   // Monthly rent
  RUB household = 0;                                              // Monthly household goods and hygiene
  RUB clothing = 0;                                               // Monthly clothes and shoes
  double infl_food = 7.0;                                         // Food inflation %
  double infl_utilities = 9.6;                                    // Utilities inflation %
  double infl_rent = 6.0;                                         // Rent inflation %
  double infl_household = 6.5;                                    // Household inflation %
  double infl_clothing = 6.0;                                     // Clothing inflation %

  Car car;                                                        // Car state
  Pet pet;                                                        // Pet state

  int health = 90;                                                // Health points
  int health_max = 100;                                           // Max health points
  bool has_chronic_disease = false;                               // Chronic illness flag
  RUB chronic_monthly_cost = 3000;                                // Monthly pills for chronic illness
  int cold_count = 0;                                             // Colds count
  int flu_count = 0;                                              // Flu count
  int injury_count = 0;                                           // Injuries count
  int hospital_count = 0;                                         // Hospitalizations count

  int loan_accs[MAX_CREDITS] = {-1, -1, -1};                      // Consumer loan indices (-1 = free)
  int mfo_accs[MAX_CREDITS] = {-1, -1, -1};                       // MFO loan indices (-1 = free)
  int credit_score = 700;                                         // Credit score (300..850)
  int credits_taken = 0;                                          // Consumer loans taken
  int micro_taken = 0;                                            // MFO loans taken
  int refinancings_count = 0;                                     // Refinancings count
  RUB total_borrowed = 0;                                         // Total borrowed body
  RUB total_interest_paid = 0;                                    // Interest paid on consumer/MFO loans

  int overdue_months = 0;                                         // Months in a row with missed payments
  RUB overdue_amount = 0;                                         // Unpaid scheduled payments
  int late_payments_count = 0;                                    // Missed payments count
  int last_overdue_year = 0;                                      // Year of last missed payment
  int last_overdue_month = 0;                                     // Month of last missed payment
  RUB total_penalties_paid = 0;                                   // Fines added to debt

  bool has_apartment = false;                                     // Owns an apartment
  RUB apartment_price = 8000000;                                  // Purchase price
  bool has_mortgage = false;                                      // Active mortgage
  RUB mortgage_debt = 0;                                          // Remaining mortgage debt
  RUB mortgage_payment = 0;                                       // Monthly mortgage payment
  int mortgage_months_left = 0;                                   // Months left on mortgage
  bool mortgage_newly_opened = false;                             // Skip first payment this month
  RUB total_mortgage_interest = 0;                                // Total mortgage interest paid
  RUB mortgage_interest_this_year = 0;                            // Mortgage interest for tax deduction
  RUB mortgage_refund_total = 0;                                  // Mortgage tax refund received so far

  bool alive = true;                                              // Alive flag
  int happiness = 80;                                             // Happiness (0..100)
  bool bankrupt = false;                                          // Bankruptcy completed
  bool bankruptcy_in_progress = false;                            // Court bankruptcy in progress
  int bankruptcy_months_left = 0;                                 // Months left in court procedure
  int credit_ban_months_left = 0;                                 // Months left of credit ban
  RUB total_bankruptcy_cost = 0;                                  // Legal fees paid

  int current_year = 2026;                                        // Current year
  int current_month = 9;                                          // Current month
};

void human_init(Human& h, const std::string& name, Bank& bank);   // Init human with defaults
void human_attach_accounts(Human& h, int debit, int deposit);     // Bind debit and deposit accounts
void human_attach_mfo(Human& h, Bank& mfo);                       // Bind MFO
void human_live_month(Human& h, int year, int month);             // Live one month
RUB human_total_income(const Human& h);                           // Net monthly work income (for bank checks)
RUB human_total_loan_debt(const Human& h);                        // Sum of consumer and MFO debts
RUB human_monthly_loan_payments(const Human& h);                  // Sum of monthly loan payments
RUB human_monthly_expenses(const Human& h);                       // Regular monthly expenses
RUB human_liquid_capital(const Human& h);                         // Cash + deposits + car - debts
RUB human_net_worth(const Human& h);                              // Liquid capital + apartment value
void human_ensure_cash(Human& h, RUB target);                     // Pull missing cash from deposit
void human_move_to_deposit(Human& h, RUB amount);                 // Move surplus cash to deposit
void human_change_happiness(Human& h, int delta);                 // Change happiness (0..100)
void human_print(const Human& h);                                 // Print full report
