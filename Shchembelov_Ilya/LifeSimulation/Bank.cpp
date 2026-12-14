#include "Bank.h"                                                 // Structs and functions for banks and accounts

#include <cstddef>                                                // Library for size_t type
#include <cstdio>                                                 // Library for formatted console output
#include <iostream>                                               // Library for debug console output


namespace {

// Withdraw check:
// for Debit/Deposit cash balance must cover the amount
// for Loan total borrowed body must stay within the credit limit

bool can_withdraw(const Account& a, RUB amount) {
  if (amount <= 0) return false;
  if (a.kind == AccountKind::Loan) {
    return amount <= a.limit - a.principal;
  }
  return a.balance >= amount;
}

// Deposit check:
// loan overpayment above the current debt is forbidden
// Debit/Deposit accept any positive amount

bool can_deposit(const Account& a, RUB amount) {
  if (amount <= 0) return false;
  if (a.kind == AccountKind::Loan) {
    return amount <= a.balance;
  }
  return true;
}

// Applying withdrawal after can_withdraw passed:
// borrowing on a Loan increases body and debt and recalculates annuity

void apply_withdraw(Account& a, RUB amount) {
  if (a.kind == AccountKind::Loan) {
    if (a.term_months_left <= 0) {
      a.term_months_left = LOAN_TERM_MONTHS;
    }
    a.principal += amount;
    a.balance += amount;
    a.monthly_payment = money_annuity(a.balance, a.rate_year, a.term_months_left);
  } else {
    a.balance -= amount;
  }
}

// Applying deposit after can_deposit passed:
// repaying a Loan reduces current debt, own accounts increase balance

void apply_deposit(Account& a, RUB amount) {
  if (a.kind == AccountKind::Loan) {
    a.balance -= amount;
  } else {
    a.balance += amount;
  }
}

// Monthly deposit interest:
// interest is added to the savings balance and tracked in bank statistics

void accrue_deposit(Account& a, Bank& b, double r_month) {
  const RUB interest = money_accrue(a.balance, r_month);
  if (interest <= 0) return;

  a.balance += interest;
  a.accrued_this_month = interest;
  b.total_interest_paid += interest;
}

// Monthly loan interest scenario:
// interest increases current debt
// MFO debt cannot exceed principal * MFO_CAP_FACTOR by law
// expired term with significant debt left triggers restructuring

void accrue_loan(Account& a, Bank& b, double r_month) {
  RUB interest = money_accrue(a.balance, r_month);

  if (b.is_mfo && a.principal > 0) {
    const RUB cap = money_round(static_cast<double>(a.principal) * MFO_CAP_FACTOR);
    const RUB headroom = cap - a.balance;
    if (headroom <= 0) {
      interest = 0;
    } else if (interest > headroom) {
      interest = headroom;
    }
  }

  a.balance += interest;
  a.accrued_this_month = interest;
  b.total_interest_earned += interest;

  if (a.term_months_left > 0) {
    a.term_months_left--;
  }

  if (a.term_months_left <= 0 && a.balance > a.monthly_payment * 2) {
    a.term_months_left = LOAN_RESTRUCTURE_MONTHS;
    a.monthly_payment = money_annuity(a.balance, a.rate_year, a.term_months_left);
    #ifdef DEBUG
      std::cout << "Loan of " << a.owner << " restructured for " << a.term_months_left << " months" << std::endl;
    #endif
  }
}

} // namespace


// Bank initialization and account management

void bank_init(Bank& b, const std::string& name, bool is_mfo) {
  b.name = name;
  b.accounts.clear();
  b.total_interest_earned = 0;
  b.total_interest_paid = 0;
  b.is_mfo = is_mfo;
}

int bank_open_account(Bank& b, AccountKind kind,
                      const std::string& owner,
                      double rate_year_percent, RUB limit,
                      int year, int month) {
  if (rate_year_percent <= -100.0) return -1;
  if (kind == AccountKind::Loan && limit <= 0) return -1;

  Account a;
  a.kind = kind;
  a.owner = owner;
  a.limit = (kind == AccountKind::Loan) ? limit : 0;
  a.rate_year = rate_year_percent;
  a.opened_year = year;
  a.opened_month = month;

  if (kind == AccountKind::Loan) {                                // Loan starts empty, payment appears on first withdrawal
    a.term_months_left = LOAN_TERM_MONTHS;
  }

  b.accounts.push_back(a);
  const int index = static_cast<int>(b.accounts.size()) - 1;

  #ifdef DEBUG
    std::cout << "Account #" << index << " (" << account_kind_name(kind)
              << ") opened for " << owner << " in " << b.name << std::endl;
  #endif

  return index;
}

Account* bank_get(Bank& b, int acc) {
  const int total = static_cast<int>(b.accounts.size());
  if (acc < 0 || acc >= total) return nullptr;
  return &b.accounts[static_cast<size_t>(acc)];
}

const Account* bank_get(const Bank& b, int acc) {
  const int total = static_cast<int>(b.accounts.size());
  if (acc < 0 || acc >= total) return nullptr;
  return &b.accounts[static_cast<size_t>(acc)];
}


// Public account operations

bool bank_deposit(Bank& b, int acc, RUB amount) {
  Account* a = bank_get(b, acc);
  if (a == nullptr || !a->active) return false;
  if (!can_deposit(*a, amount)) return false;

  apply_deposit(*a, amount);
  return true;
}

bool bank_withdraw(Bank& b, int acc, RUB amount) {
  Account* a = bank_get(b, acc);
  if (a == nullptr || !a->active) return false;
  if (!can_withdraw(*a, amount)) return false;

  apply_withdraw(*a, amount);
  return true;
}

// Transfer scenario:
// both withdrawal and deposit checks run before any balance changes
// a failed check never leaves money half-transferred

bool bank_transfer(Bank& b, int from, int to, RUB amount) {
  if (amount <= 0 || from == to) return false;

  Account* src = bank_get(b, from);
  Account* dst = bank_get(b, to);
  if (src == nullptr || dst == nullptr || !src->active || !dst->active) return false;
  if (!can_withdraw(*src, amount)) return false;
  if (!can_deposit(*dst, amount)) return false;

  apply_withdraw(*src, amount);
  apply_deposit(*dst, amount);
  return true;
}

void bank_close_account(Bank& b, int acc) {
  Account* a = bank_get(b, acc);
  if (a == nullptr) return;

  a->balance = 0;
  a->principal = 0;
  a->limit = 0;
  a->monthly_payment = 0;
  a->term_months_left = 0;
  a->active = false;

  #ifdef DEBUG
    std::cout << "Account #" << acc << " closed in " << b.name << std::endl;
  #endif
}

// Penalty capitalization:
// missed payment fine increases loan debt
// MFO debt still cannot grow above principal * MFO_CAP_FACTOR

bool bank_add_penalty(Bank& b, int acc, RUB amount) {
  Account* a = bank_get(b, acc);
  if (a == nullptr || !a->active || a->kind != AccountKind::Loan) return false;
  if (amount <= 0) return false;

  RUB penalty = amount;
  if (b.is_mfo && a->principal > 0) {
    const RUB cap = money_round(static_cast<double>(a->principal) * MFO_CAP_FACTOR);
    const RUB headroom = cap - a->balance;
    if (headroom <= 0) return false;
    penalty = money_min(penalty, headroom);
  }

  a->balance += penalty;
  b.total_interest_earned += penalty;
  return true;
}

// Monthly accrual runs before clients make their monthly loan payments

void bank_accrue_monthly(Bank& b) {
  const int total = static_cast<int>(b.accounts.size());
  for (int i = 0; i < total; ++i) {
    Account& a = b.accounts[static_cast<size_t>(i)];
    a.accrued_this_month = 0;
    if (!a.active || a.balance == 0) continue;

    const double r_month = money_monthly_rate(a.rate_year);
    if (a.kind == AccountKind::Deposit) {
      accrue_deposit(a, b, r_month);
    } else if (a.kind == AccountKind::Loan) {
      accrue_loan(a, b, r_month);
    }
  }
}


// Queries and reports

RUB bank_balance(const Bank& b, int acc) {
  const Account* a = bank_get(b, acc);
  if (a == nullptr) return 0;
  return a->balance;
}

RUB bank_debt(const Bank& b, int acc) {
  const Account* a = bank_get(b, acc);
  if (a == nullptr || !a->active || a->kind != AccountKind::Loan) return 0;
  return a->balance;
}

RUB bank_total_by_kind(const Bank& b, AccountKind kind) {
  RUB sum = 0;
  for (const Account& a : b.accounts) {
    if (a.active && a.kind == kind) {
      sum += a.balance;
    }
  }
  return sum;
}

int bank_count_active_loans(const Bank& b, const std::string& owner) {
  int count = 0;
  for (const Account& a : b.accounts) {
    if (a.active && a.kind == AccountKind::Loan && a.balance > 0 && a.owner == owner) {
      count++;
    }
  }
  return count;
}

std::string account_kind_name(AccountKind kind) {
  switch (kind) {
    case AccountKind::Debit:   return "Дебет";
    case AccountKind::Deposit: return "Вклад";
    case AccountKind::Loan:    return "Кредит";
  }
  return "Неизвестно";
}

void bank_print_account(const Account& a, int acc) {
  const char* active_str = a.active ? "да" : "нет";
  const std::string balance_str = money_format(a.balance);

  std::printf("  #%-2d %-7s %-5s баланс=%12s  ставка=%6.2f%%  активен=%s",
              acc,
              account_kind_name(a.kind).c_str(),
              a.owner.c_str(),
              balance_str.c_str(),
              a.rate_year,
              active_str);

  if (a.kind == AccountKind::Loan) {
    const std::string principal_str = money_format(a.principal);
    const std::string limit_str = money_format(a.limit);
    const std::string payment_str = money_format(a.monthly_payment);
    std::printf(" | тело=%s лимит=%s платёж=%s срок=%d мес",
                principal_str.c_str(),
                limit_str.c_str(),
                payment_str.c_str(),
                a.term_months_left);
  }
  std::printf("\n");
}

void bank_print(const Bank& b) {
  const char* mfo_suffix = b.is_mfo ? " (МФО, потолок долга x3)" : "";

  std::printf("\n=== Банк \"%s\"%s ===\n", b.name.c_str(), mfo_suffix);
  std::printf("Всего счетов: %d\n", static_cast<int>(b.accounts.size()));

  for (int i = 0; i < static_cast<int>(b.accounts.size()); ++i) {
    bank_print_account(b.accounts[static_cast<size_t>(i)], i);
  }

  const std::string earned_str = money_format(b.total_interest_earned);
  const std::string paid_str = money_format(b.total_interest_paid);
  std::printf("Проценты по кредитам (доход банка):   %s руб\n", earned_str.c_str());
  std::printf("Проценты по вкладам (расход банка):    %s руб\n", paid_str.c_str());
}
