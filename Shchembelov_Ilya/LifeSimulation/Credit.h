#pragma once

#include "Human.h"                                                // Struct and functions for human
#include "Economy.h"                                              // RF 2026 social and austerity parameters

constexpr int CREDIT_SCORE_MIN = 300;                             // Lower bound of credit score
constexpr int CREDIT_SCORE_MAX = 850;                             // Upper bound of credit score

constexpr double MORTGAGE_DOWN_PERCENT = 25.0;                    // Down payment share of apartment price
constexpr double MORTGAGE_RATE_YEAR = 11.0;                       // Annual mortgage interest rate
constexpr int MORTGAGE_YEARS = 20;                                // Default mortgage term in years
constexpr int MORTGAGE_RESTRUCTURE_MONTHS = 60;                   // Term extension when mortgage expires with debt left
constexpr int MORTGAGE_BUFFER_MONTHS = 3;                         // Months of expenses kept before early mortgage repayment
constexpr int MAX_PAYMENT_INCOME_PERCENT = 50;                    // Max share of income allowed for all loan payments
constexpr double MORTGAGE_EARLY_REPAY_SHARE = 0.30;               // Share of free cash sent to early mortgage repayment
constexpr double APARTMENT_INFL_YEAR = 6.0;                       // Annual real estate price growth in percent

constexpr double MFO_RATE_YEAR = 240.0;                           // Annual MFO interest rate
constexpr RUB MFO_LIMIT = 100000;                                 // Maximum MFO loan principal
constexpr int LOAN_EARLY_REPAY_BUFFER_MONTHS = 3;                 // Months of expenses kept before early loan repayment

constexpr int REFINANCE_MIN_SCORE = 680;                          // Minimum credit score to qualify for refinancing
constexpr RUB REFINANCE_MIN_DEBT = 50000;                         // Minimum expensive debt to consider refinancing

constexpr RUB OVERDUE_PENALTY_FIXED = 500;                        // Fixed fine for each missed payment
constexpr double OVERDUE_PENALTY_RATE = 0.02;                     // Penalty share of missed payment
constexpr int COLLECTORS_CALL_MONTH = 2;                          // Overdue age in months when collectors start calling
constexpr int COLLECTORS_SEIZE_MONTH = 4;                         // Overdue age in months when bank seizes deposit savings
constexpr int COLLECTORS_HAPPINESS_HIT = -4;                      // Happiness penalty from collector calls

constexpr int BANKRUPTCY_MONTHS = 6;                              // Duration of court bankruptcy procedure in months
constexpr RUB BANKRUPTCY_LAWYER_MONTHLY = 10000;                  // Monthly legal fee during bankruptcy
constexpr int BANKRUPTCY_CREDIT_BAN_MONTHS = 60;                  // Months of credit moratorium after bankruptcy
constexpr double BANKRUPTCY_WAGE_GARNISHMENT = 0.50;              // Share of income withheld during bankruptcy

void credit_set_verbose(bool verbose);                            // Function enables or disables credit event logging
bool credit_is_verbose();                                         // Function returns whether event logging is enabled
double credit_consumer_rate(int score);                           // Function returns annual consumer loan rate by credit score
RUB credit_consumer_limit(int score);                             // Function returns maximum consumer loan limit by credit score
void credit_change_score(Human& h, int delta);                    // Function changes credit score clamped into 300..850
RUB credit_apartment_price(const Human& h, int year, int month);  // Function returns market price of apartment in given month

bool credit_take_consumer_loan(Human& h, RUB amount, int year, int month);   // Function tries to take consumer loan in main bank
bool credit_take_mfo_loan(Human& h, RUB amount, int year, int month);   // Function tries to take microloan in MFO
void credit_pay_loans(Human& h);                                  // Function pays monthly scheduled payments on consumer and MFO loans
void credit_handle_deficit(Human& h, int year, int month);        // Function covers negative cash from deposit, loans or bankruptcy
void credit_try_early_repay(Human& h);                            // Function repays expensive loans first and mortgage last from surplus cash
bool credit_try_refinance(Human& h, int year, int month);         // Function consolidates expensive loans into one cheaper loan
void credit_process_collection(Human& h, int year, int month);    // Function applies overdue repayment, collector stress and deposit seizure

RUB credit_mortgage_annuity(RUB body, double rate_year_percent, int months);   // Function calculates mortgage annuity payment
bool credit_take_mortgage(Human& h, RUB price, int year, int month);   // Function takes mortgage if down payment and income checks pass
void credit_pay_mortgage(Human& h);                               // Function pays monthly mortgage installment or processes overdue
void credit_try_early_mortgage(Human& h);                         // Function sends share of surplus cash to early mortgage repayment
void credit_sell_apartment(Human& h, int year, int month);        // Function sells apartment at market price and repays mortgage debt

void credit_start_bankruptcy(Human& h, int year, int month);      // Function starts court bankruptcy procedure
void credit_process_bankruptcy(Human& h, int year, int month);    // Function advances court bankruptcy procedure by one month
void credit_tick_timers(Human& h);                                // Function decrements monthly credit moratorium timer
