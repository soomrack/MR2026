#pragma once

#include <string>                                                 // Library for working with text lines
#include <vector>                                                 // Library for dynamic arrays
#include "Money.h"                                                // Money type and financial calculations

constexpr int LOAN_TERM_MONTHS = 36;                              // Default consumer loan term in months
constexpr int LOAN_RESTRUCTURE_MONTHS = 60;                       // Term extension when loan expires with debt left
constexpr double MFO_CAP_FACTOR = 3.0;                            // Legal cap of MFO debt relative to borrowed principal

enum class AccountKind {                                          // Creating enumeration for bank account types
  Debit,                                                          // Account for salary and everyday payments without interest
  Deposit,                                                        // Savings account with monthly interest accrual
  Loan                                                            // Credit account where balance means current debt
};

struct Account {                                                  // Creating struct for bank account
  AccountKind kind = AccountKind::Debit;                          // Attribute for account type
  std::string owner;                                              // Attribute for name of the account owner
  RUB balance = 0;                                                // Attribute for own money on Debit/Deposit or current debt on Loan
  RUB principal = 0;                                              // Attribute for total borrowed body on Loan
  RUB limit = 0;                                                  // Attribute for maximum allowed principal on Loan
  RUB monthly_payment = 0;                                        // Attribute for fixed annuity payment on Loan
  int term_months_left = 0;                                       // Attribute for remaining loan term in months
  double rate_year = 0.0;                                         // Attribute for annual interest rate in percent
  RUB accrued_this_month = 0;                                     // Attribute for loan interest accrued in current month
  bool active = true;                                             // Attribute for account being open
  int opened_year = 0;                                            // Attribute for year of account opening
  int opened_month = 0;                                           // Attribute for month of account opening
};

struct Bank {                                                     // Creating struct for bank or microfinance organization
  std::string name;                                               // Attribute for bank name
  std::vector<Account> accounts;                                  // Attribute for all accounts ever opened in the bank
  RUB total_interest_earned = 0;                                  // Attribute for total interest accrued on loans
  RUB total_interest_paid = 0;                                    // Attribute for total interest accrued on deposits
  bool is_mfo = false;                                            // Attribute for microfinance organization flag with debt cap
};

void bank_init(Bank& b, const std::string& name, bool is_mfo = false);   // Function to initialize bank with starting values
int bank_open_account(Bank& b, AccountKind kind,
                      const std::string& owner,
                      double rate_year_percent, RUB limit,
                      int year, int month);                       // Function to open account and return its index
Account* bank_get(Bank& b, int acc);                              // Function returns mutable pointer to account or nullptr
const Account* bank_get(const Bank& b, int acc);                  // Function returns read-only pointer to account or nullptr
bool bank_deposit(Bank& b, int acc, RUB amount);                  // Function to put money on account or repay part of loan
bool bank_withdraw(Bank& b, int acc, RUB amount);                 // Function to take money from account or borrow within credit limit
bool bank_transfer(Bank& b, int from, int to, RUB amount);        // Function to transfer money between two accounts
void bank_close_account(Bank& b, int acc);                        // Function to close account and zero all its fields
bool bank_add_penalty(Bank& b, int acc, RUB amount);              // Function to capitalize penalty into loan debt within MFO cap
void bank_accrue_monthly(Bank& b);                                // Function to accrue monthly interest on all active deposits and loans
RUB bank_balance(const Bank& b, int acc);                         // Function returns account balance or zero for invalid index
RUB bank_debt(const Bank& b, int acc);                            // Function returns current loan debt or zero for other accounts
RUB bank_total_by_kind(const Bank& b, AccountKind kind);          // Function returns sum of balances of active accounts of one kind
int bank_count_active_loans(const Bank& b, const std::string& owner);   // Function returns number of unpaid active loans of owner
std::string account_kind_name(AccountKind kind);                  // Function returns human readable name of account kind
void bank_print_account(const Account& a, int acc);               // Function to print single account state
void bank_print(const Bank& b);                                   // Function to print bank summary and all accounts
