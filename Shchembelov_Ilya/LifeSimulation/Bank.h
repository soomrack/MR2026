#pragma once

#include <string>                                                 // Strings
#include <vector>                                                 // Dynamic arrays
#include "Money.h"                                                // Money helpers

constexpr int LOAN_TERM_MONTHS = 36;                              // Default consumer loan term
constexpr int LOAN_RESTRUCTURE_MONTHS = 60;                       // Extra term if loan expired with debt left
constexpr double MFO_CAP_FACTOR = 3.0;                            // MFO debt cannot exceed 3x borrowed body

enum class AccountKind {                                          // Account types
  Debit,                                                          // Everyday spending, no interest
  Deposit,                                                        // Savings with monthly interest
  Loan                                                            // Credit line, balance is current debt
};

struct Account {                                                  // Bank account
  AccountKind kind = AccountKind::Debit;                          // Account type
  std::string owner;                                              // Owner name
  RUB balance = 0;                                                // Own money or current loan debt
  RUB principal = 0;                                              // Total borrowed body on Loan
  RUB limit = 0;                                                  // Max allowed loan body
  RUB monthly_payment = 0;                                        // Annuity payment on Loan
  int term_months_left = 0;                                       // Months left on Loan
  double rate_year = 0.0;                                         // Annual rate in percent
  RUB accrued_this_month = 0;                                     // Interest added this month
  bool active = true;                                             // Account is open
  int opened_year = 0;                                            // Opening year
  int opened_month = 0;                                           // Opening month
};

struct Bank {                                                     // Bank or MFO
  std::string name;                                               // Bank name
  std::vector<Account> accounts;                                  // All accounts ever opened
  RUB total_interest_earned = 0;                                  // Interest earned on loans
  RUB total_interest_paid = 0;                                    // Interest paid on deposits
  bool is_mfo = false;                                            // MFO flag (3x debt cap)
};

void bank_init(Bank& b, const std::string& name, bool is_mfo = false);   // Init bank
int bank_open_account(Bank& b, AccountKind kind,
                      const std::string& owner,
                      double rate_year_percent, RUB limit,
                      int year, int month);                       // Open account, returns index or -1
Account* bank_get(Bank& b, int acc);                              // Find account, nullptr if out of range
const Account* bank_get(const Bank& b, int acc);                  // Read-only find account
bool bank_deposit(Bank& b, int acc, RUB amount);                  // Put money in or repay loan
bool bank_withdraw(Bank& b, int acc, RUB amount);                 // Take money out or borrow on Loan
bool bank_transfer(Bank& b, int from, int to, RUB amount);        // Move money between accounts
void bank_close_account(Bank& b, int acc);                        // Close and zero account
bool bank_add_penalty(Bank& b, int acc, RUB amount);              // Add fine to loan debt
void bank_accrue_monthly(Bank& b);                                // Monthly interest on deposits and loans
RUB bank_balance(const Bank& b, int acc);                         // Account balance or 0
RUB bank_debt(const Bank& b, int acc);                            // Loan debt or 0
RUB bank_total_by_kind(const Bank& b, AccountKind kind);          // Sum of active accounts of one kind
int bank_count_active_loans(const Bank& b, const std::string& owner);   // Unpaid loans of owner
std::string account_kind_name(AccountKind kind);                  // Account type name for print
void bank_print_account(const Account& a, int acc);               // Print one account
void bank_print(const Bank& b);                                   // Print bank report
