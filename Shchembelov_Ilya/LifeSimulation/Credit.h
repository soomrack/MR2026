#pragma once

#include "Human.h"                                                // Human state
#include "Economy.h"                                              // RF 2026 parameters

constexpr int CREDIT_SCORE_MIN = 300;                             // Min credit score
constexpr int CREDIT_SCORE_MAX = 850;                             // Max credit score

constexpr double MORTGAGE_DOWN_PERCENT = 25.0;                    // Down payment %
constexpr double MORTGAGE_RATE_YEAR = 11.0;                       // Mortgage annual rate %
constexpr int MORTGAGE_YEARS = 20;                                // Mortgage term in years
constexpr int MORTGAGE_RESTRUCTURE_MONTHS = 60;                   // Extension if term expired with debt
constexpr int MORTGAGE_BUFFER_MONTHS = 3;                         // Safety buffer before early repayment
constexpr int MAX_PAYMENT_INCOME_PERCENT = 50;                    // Max share of net income for loan payments
constexpr double MORTGAGE_EARLY_REPAY_SHARE = 0.30;               // Share of surplus sent to mortgage
constexpr double APARTMENT_INFL_YEAR = 6.0;                       // Real estate yearly growth %

constexpr double MFO_RATE_YEAR = 240.0;                           // MFO annual rate %
constexpr RUB MFO_LIMIT = 100000;                                 // Max MFO loan
constexpr int LOAN_EARLY_REPAY_BUFFER_MONTHS = 3;                 // Safety buffer before early loan repayment

constexpr int REFINANCE_MIN_SCORE = 680;                          // Min score for refinancing
constexpr RUB REFINANCE_MIN_DEBT = 50000;                         // Min debt to refinance

constexpr RUB OVERDUE_PENALTY_FIXED = 500;                        // Fixed fine per missed payment
constexpr double OVERDUE_PENALTY_RATE = 0.02;                     // Fine % of missed payment
constexpr int COLLECTORS_CALL_MONTH = 2;                          // Collectors call from 2nd month
constexpr int COLLECTORS_SEIZE_MONTH = 4;                         // Deposit seized from 4th month
constexpr int COLLECTORS_HAPPINESS_HIT = -4;                      // Mood hit from collectors

constexpr int BANKRUPTCY_MONTHS = 6;                              // Court procedure length
constexpr RUB BANKRUPTCY_LAWYER_MONTHLY = 10000;                  // Lawyer fee per month
constexpr int BANKRUPTCY_CREDIT_BAN_MONTHS = 60;                  // Credit ban after bankruptcy
constexpr double BANKRUPTCY_WAGE_GARNISHMENT = 0.50;              // Half of net pay goes to creditors

void credit_set_verbose(bool verbose);                            // Turn event log on/off
bool credit_is_verbose();                                         // Is event log on
double credit_consumer_rate(int score);                           // Loan rate by credit score
RUB credit_consumer_limit(int score);                             // Loan limit by credit score
void credit_change_score(Human& h, int delta);                    // Change credit score (300..850)
RUB credit_apartment_price(const Human& h, int year, int month);  // Market apartment price

bool credit_take_consumer_loan(Human& h, RUB amount, int year, int month);   // Try bank loan
bool credit_take_mfo_loan(Human& h, RUB amount, int year, int month);   // Try MFO loan
void credit_pay_loans(Human& h);                                  // Pay monthly loan installments
void credit_handle_deficit(Human& h, int year, int month);        // Cover negative cash
void credit_try_early_repay(Human& h);                            // Early repayment from surplus cash
bool credit_try_refinance(Human& h, int year, int month);         // Merge expensive loans into one
void credit_process_collection(Human& h, int year, int month);    // Overdue repayment and collectors

RUB credit_mortgage_annuity(RUB body, double rate_year_percent, int months);   // Mortgage payment
bool credit_take_mortgage(Human& h, RUB price, int year, int month);   // Try taking a mortgage
void credit_pay_mortgage(Human& h);                               // Pay monthly mortgage
void credit_try_early_mortgage(Human& h);                         // Early mortgage repayment
void credit_sell_apartment(Human& h, int year, int month);        // Sell apartment and close mortgage

void credit_start_bankruptcy(Human& h, int year, int month);      // Start court bankruptcy
void credit_process_bankruptcy(Human& h, int year, int month);    // Advance court bankruptcy
void credit_tick_timers(Human& h);                                // Tick credit ban timer
