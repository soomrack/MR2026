#include "Credit.h"                                               // Credit scenarios: loans, mortgage, overdue, bankruptcy

#include <cstdio>                                                 // Library for formatted console output
#include <iostream>                                               // Library for debug console output

namespace {

bool credit_verbose = false;                                      // Flag of credit event logging for single runs

// Formats timestamp prefix [YYYY-MM] Name and prints message in verbose mode

void credit_log(const Human& h, int year, int month, const std::string& msg) {
  if (!credit_verbose) return;
  std::printf("[%04d-%02d] %-5s %s\n", year, month, h.name.c_str(), msg.c_str());
}

// Finds free loan slot and recycles slots whose accounts were closed or paid off

int free_loan_slot(Human& h, bool is_mfo) {
  Bank* bank = is_mfo ? h.mfo : h.bank;
  int* accs = is_mfo ? h.mfo_accs : h.loan_accs;

  for (int i = 0; i < MAX_CREDITS; ++i) {
    if (accs[i] >= 0 && bank != nullptr) {
      const Account* a = bank_get(*bank, accs[i]);
      if (a == nullptr || !a->active || a->balance <= 0) {
        if (a != nullptr && a->active) bank_close_account(*bank, accs[i]);
        accs[i] = -1;
      }
    }
    if (accs[i] < 0) return i;
  }
  return -1;
}

// Sum of monthly payments across all active loans including loans opened this month
// Used by banks for debt-to-income (PDN) approval checks

RUB sum_active_payments(Bank* bank, const int* accs) {
  if (bank == nullptr) return 0;

  RUB sum = 0;
  for (int i = 0; i < MAX_CREDITS; ++i) {
    if (accs[i] < 0) continue;
    const Account* a = bank_get(*bank, accs[i]);
    if (a != nullptr && a->active && a->balance > 0) {
      sum += money_min(a->monthly_payment, a->balance);
    }
  }
  return sum;
}

RUB active_loan_payments(const Human& h) {
  return sum_active_payments(h.bank, h.loan_accs) + sum_active_payments(h.mfo, h.mfo_accs);
}

// Marks missed payment once per calendar month regardless of how many loans were missed

void note_overdue(Human& h) {
  if (h.last_overdue_year != h.current_year || h.last_overdue_month != h.current_month) {
    h.overdue_months++;
    h.last_overdue_year = h.current_year;
    h.last_overdue_month = h.current_month;
  }
}

// Registers missed payment:
// fine is capitalized into loan debt, unpaid installment goes to overdue_amount

void register_missed_payment(Human& h, Bank& bank, int acc, RUB missed, const char* label) {
  const RUB penalty = OVERDUE_PENALTY_FIXED + money_round(static_cast<double>(missed) * OVERDUE_PENALTY_RATE);
  bank_add_penalty(bank, acc, penalty);

  h.overdue_amount += missed + penalty;
  h.total_penalties_paid += penalty;
  h.late_payments_count++;
  note_overdue(h);
  credit_change_score(h, bank.is_mfo ? -25 : -15);

  credit_log(h, h.current_year, h.current_month,
             std::string("просрочка (") + label + "): недоплата " + money_format(missed)
             + ", штраф " + money_format(penalty));
}

// Pays scheduled installment of one loan slot:
// skips the month of opening, closes account and frees slot when debt reaches zero

void pay_loan_slot(Human& h, Bank* bank, int* accs, int slot, bool& any_missed) {
  if (bank == nullptr || accs[slot] < 0) return;

  const int acc = accs[slot];
  Account* a = bank_get(*bank, acc);
  if (a == nullptr || !a->active || a->balance <= 0) {
    if (a != nullptr && a->active) bank_close_account(*bank, acc);
    accs[slot] = -1;
    return;
  }

  if (a->opened_year == h.current_year && a->opened_month == h.current_month) return;

  const RUB due = money_min(a->monthly_payment, a->balance);
  const RUB paid = money_min(due, money_max(0, h.cash));
  const RUB interest_paid = money_min(paid, a->accrued_this_month);

  if (paid > 0 && bank_deposit(*bank, acc, paid)) {
    h.cash -= paid;
    h.total_expense += paid;
    h.total_interest_paid += interest_paid;
  }

  if (paid < due) {
    any_missed = true;
    register_missed_payment(h, *bank, acc, due - paid, bank->is_mfo ? "МФО" : "кредит");
  }

  if (bank_debt(*bank, acc) <= 0) {
    bank_close_account(*bank, acc);
    accs[slot] = -1;
    credit_change_score(h, +20);
    credit_log(h, h.current_year, h.current_month,
               std::string(bank->is_mfo ? "микрозайм" : "кредит") + " полностью погашен");
  }
}

// Pays all active loans in one slot array

void pay_loan_array(Human& h, Bank* bank, int* accs, bool& any_missed) {
  for (int i = 0; i < MAX_CREDITS; ++i) {
    pay_loan_slot(h, bank, accs, i, any_missed);
  }
}

// Finds active loan slot with the highest annual rate for priority early repayment

int find_highest_rate_slot(Human& h, Bank*& out_bank, int*& out_accs) {
  double best_rate = -1.0;
  int best_slot = -1;

  for (int pass = 0; pass < 2; ++pass) {
    Bank* bank = pass == 0 ? h.mfo : h.bank;
    int* accs = pass == 0 ? h.mfo_accs : h.loan_accs;
    if (bank == nullptr) continue;

    for (int i = 0; i < MAX_CREDITS; ++i) {
      if (accs[i] < 0) continue;
      const Account* a = bank_get(*bank, accs[i]);
      if (a != nullptr && a->active && a->balance > 0 && a->rate_year > best_rate) {
        best_rate = a->rate_year;
        best_slot = i;
        out_bank = bank;
        out_accs = accs;
      }
    }
  }
  return best_slot;
}

// Repays a single loan account from an external source and closes it when paid off

RUB repay_and_close(Bank& bank, int* accs, int slot, RUB budget) {
  if (accs[slot] < 0) return 0;
  const int acc = accs[slot];
  const RUB debt = bank_debt(bank, acc);
  if (debt <= 0) {
    accs[slot] = -1;
    return 0;
  }

  const RUB pay = money_min(budget, debt);
  if (pay <= 0 || !bank_deposit(bank, acc, pay)) return 0;

  if (bank_debt(bank, acc) <= 0) {
    bank_close_account(bank, acc);
    accs[slot] = -1;
  }
  return pay;
}

// Forced repayment of overdue amount toward the most expensive debts first

void apply_forced_repayment(Human& h, RUB amount) {
  RUB left = amount;
  while (left > 0) {
    Bank* bank = nullptr;
    int* accs = nullptr;
    const int slot = find_highest_rate_slot(h, bank, accs);
    if (slot >= 0) {
      const RUB paid = repay_and_close(*bank, accs, slot, left);
      if (paid > 0) {
        left -= paid;
        continue;
      }
    }
    if (h.has_mortgage && h.mortgage_debt > 0) {
      const RUB pay = money_min(left, h.mortgage_debt);
      h.mortgage_debt -= pay;
      left -= pay;
    }
    break;
  }
}

} // namespace


// Logging and credit score rules

void credit_set_verbose(bool verbose) {
  credit_verbose = verbose;
}

bool credit_is_verbose() {
  return credit_verbose;
}

double credit_consumer_rate(int score) {
  if (score >= 750) return 22.0;                                  // Excellent score gets the lowest rate
  if (score >= 650) return 26.0;
  if (score >= 550) return 30.0;
  return 35.0;
}

RUB credit_consumer_limit(int score) {
  if (score >= 750) return 500000;
  if (score >= 650) return 300000;
  if (score >= 550) return 200000;
  return 100000;
}

void credit_change_score(Human& h, int delta) {
  h.credit_score = static_cast<int>(money_clamp(h.credit_score + delta, CREDIT_SCORE_MIN, CREDIT_SCORE_MAX));
}

RUB credit_apartment_price(const Human& h, int year, int month) {
  (void)h;
  const int months = (year - 2026) * 12 + (month - 9);
  if (months <= 0) return 8000000;
  return money_inflate(8000000, APARTMENT_INFL_YEAR, months);
}


// Consumer loans and MFO microloans

bool credit_take_consumer_loan(Human& h, RUB amount, int year, int month) {
  if (!h.alive || h.bankrupt || h.bankruptcy_in_progress) return false;
  if (h.credit_ban_months_left > 0 || h.bank == nullptr || amount <= 0) return false;
  if (h.credit_score < 500) {
    credit_log(h, year, month, "банк отказал в кредите: низкий рейтинг");
    return false;
  }

  const int slot = free_loan_slot(h, false);
  if (slot < 0) {
    credit_log(h, year, month, "банк отказал в кредите: уже есть 3 активных кредита");
    return false;
  }

  const int score = h.credit_score;
  const double rate = credit_consumer_rate(score);
  const RUB limit = credit_consumer_limit(score);
  const RUB take = money_min(amount, limit);
  const RUB payment = money_annuity(take, rate, LOAN_TERM_MONTHS);
  const RUB income = human_total_income(h);

  // Debt-to-income check: all monthly loan payments together must stay within 50% of income
  if (income <= 0 || active_loan_payments(h) + payment > income * MAX_PAYMENT_INCOME_PERCENT / 100) {
    credit_log(h, year, month, "банк отказал в кредите: высокая долговая нагрузка (ПДН > 50%)");
    return false;
  }

  const int acc = bank_open_account(*h.bank, AccountKind::Loan, h.name, rate, limit, year, month);
  if (acc < 0 || !bank_withdraw(*h.bank, acc, take)) {
    if (acc >= 0) bank_close_account(*h.bank, acc);
    return false;
  }

  h.loan_accs[slot] = acc;
  h.cash += take;
  h.credits_taken++;
  h.total_borrowed += take;
  credit_change_score(h, -5);
  credit_log(h, year, month, "взят кредит " + money_format(take) + " под "
             + std::to_string(static_cast<int>(rate)) + "% (рейтинг " + std::to_string(score) + ")");
  return true;
}

bool credit_take_mfo_loan(Human& h, RUB amount, int year, int month) {
  if (!h.alive || h.bankrupt || h.bankruptcy_in_progress) return false;
  if (h.credit_ban_months_left > 0 || h.mfo == nullptr || amount <= 0) return false;

  const int slot = free_loan_slot(h, true);
  if (slot < 0) return false;

  const RUB take = money_min(amount, MFO_LIMIT);
  const int acc = bank_open_account(*h.mfo, AccountKind::Loan, h.name, MFO_RATE_YEAR, MFO_LIMIT, year, month);
  if (acc < 0 || !bank_withdraw(*h.mfo, acc, take)) {
    if (acc >= 0) bank_close_account(*h.mfo, acc);
    return false;
  }

  h.mfo_accs[slot] = acc;
  h.cash += take;
  h.micro_taken++;
  h.total_borrowed += take;
  credit_change_score(h, -20);
  credit_log(h, year, month, "взят микрозайм " + money_format(take) + " под 240%");
  return true;
}

void credit_pay_loans(Human& h) {
  if (!h.alive || h.bankrupt || h.bankruptcy_in_progress) return;

  bool any_missed = false;
  pay_loan_array(h, h.bank, h.loan_accs, any_missed);
  pay_loan_array(h, h.mfo, h.mfo_accs, any_missed);

  const bool mortgage_missed_this_month = h.last_overdue_year == h.current_year
                                       && h.last_overdue_month == h.current_month;
  if (!any_missed && !mortgage_missed_this_month && h.overdue_amount == 0) {
    credit_change_score(h, +1);                                   // Slow rating recovery for clean payment history
  }
}

// Deficit cascade scenario:
// deposit savings -> consumer loan -> MFO microloan -> court bankruptcy

void credit_handle_deficit(Human& h, int year, int month) {
  if (!h.alive || h.bankrupt || h.bankruptcy_in_progress || h.cash >= 0) return;

  human_ensure_cash(h, 50000);
  if (h.cash >= 0) return;

  credit_take_consumer_loan(h, -h.cash + 5000, year, month);
  if (h.cash >= 0) return;

  credit_take_mfo_loan(h, -h.cash + 5000, year, month);
  if (h.cash >= 0) return;

  credit_start_bankruptcy(h, year, month);
}

// Early repayment scenario:
// keep 3 months of expenses as safety buffer
// repay the most expensive debt first (MFO at 240%, then consumer loans, then mortgage)

void credit_try_early_repay(Human& h) {
  if (!h.alive || h.bankrupt || h.bankruptcy_in_progress) return;
  if (h.overdue_amount > 0 || h.cash <= 0) return;

  const RUB buffer = human_monthly_expenses(h) * LOAN_EARLY_REPAY_BUFFER_MONTHS;
  if (h.cash <= buffer) return;

  RUB extra = h.cash - buffer;
  while (extra > 0) {
    Bank* bank = nullptr;
    int* accs = nullptr;
    const int slot = find_highest_rate_slot(h, bank, accs);
    if (slot < 0) break;

    const RUB paid = repay_and_close(*bank, accs, slot, extra);
    if (paid <= 0) break;

    extra -= paid;
    h.cash -= paid;
    h.total_expense += paid;
    credit_log(h, h.current_year, h.current_month, "досрочное погашение долга на " + money_format(paid));
  }

  credit_try_early_mortgage(h);
}

// Refinancing scenario:
// borrower with improved score merges all loans more expensive than current offer
// into a single new consumer loan at a lower rate
// new loan is opened and funded before any old loan is closed

bool credit_try_refinance(Human& h, int year, int month) {
  if (!h.alive || h.bankrupt || h.bankruptcy_in_progress) return false;
  if (h.credit_ban_months_left > 0 || h.overdue_months > 0 || h.bank == nullptr) return false;
  if (h.credit_score < REFINANCE_MIN_SCORE) return false;

  const int score = h.credit_score;
  const double new_rate = credit_consumer_rate(score);
  const int free_before = free_loan_slot(h, false);
  RUB total_debt = 0;

  for (int pass = 0; pass < 2; ++pass) {
    Bank* bank = pass == 0 ? h.mfo : h.bank;
    int* accs = pass == 0 ? h.mfo_accs : h.loan_accs;
    if (bank == nullptr) continue;

    for (int i = 0; i < MAX_CREDITS; ++i) {
      if (accs[i] < 0) continue;
      const Account* a = bank_get(*bank, accs[i]);
      if (a != nullptr && a->active && a->balance > 0 && a->rate_year > new_rate) {
        total_debt += a->balance;
      }
    }
  }

  if (total_debt < REFINANCE_MIN_DEBT) return false;

  const RUB payment = money_annuity(total_debt, new_rate, LOAN_TERM_MONTHS);
  if (human_total_income(h) * MAX_PAYMENT_INCOME_PERCENT / 100 < payment) {
    credit_log(h, year, month, "рефинансирование отклонено: новый платёж выше 50% дохода");
    return false;
  }

  // Open and fund the new loan first so old loans stay untouched if bank declines
  const int new_acc = bank_open_account(*h.bank, AccountKind::Loan, h.name, new_rate, total_debt, year, month);
  if (new_acc < 0 || !bank_withdraw(*h.bank, new_acc, total_debt)) {
    if (new_acc >= 0) bank_close_account(*h.bank, new_acc);
    return false;
  }

  int reuse_slot = free_before;
  for (int i = 0; i < MAX_CREDITS; ++i) {
    if (h.mfo != nullptr && h.mfo_accs[i] >= 0) {
      const Account* a = bank_get(*h.mfo, h.mfo_accs[i]);
      if (a != nullptr && a->active && a->rate_year > new_rate) {
        repay_and_close(*h.mfo, h.mfo_accs, i, a->balance);
      }
    }
    if (h.loan_accs[i] >= 0 && h.loan_accs[i] != new_acc) {
      const Account* a = bank_get(*h.bank, h.loan_accs[i]);
      if (a != nullptr && a->active && a->rate_year > new_rate) {
        repay_and_close(*h.bank, h.loan_accs, i, a->balance);
        if (reuse_slot < 0) reuse_slot = i;
      }
    }
  }

  h.loan_accs[reuse_slot] = new_acc;
  h.refinancings_count++;
  credit_change_score(h, -5);
  credit_log(h, year, month, "рефинансирование: долг " + money_format(total_debt)
             + " объединён под " + std::to_string(static_cast<int>(new_rate)) + "% (рейтинг " + std::to_string(score) + ")");
  return true;
}

// Collection scenario:
// free cash first covers overdue_amount
// from 2nd overdue month collectors reduce happiness
// from 4th overdue month bank seizes savings from deposit account

void credit_process_collection(Human& h, int year, int month) {
  if (!h.alive || h.bankrupt || h.bankruptcy_in_progress) return;

  if (h.overdue_amount > 0 && h.cash > 0) {
    const RUB pay = money_min(h.cash, h.overdue_amount);
    apply_forced_repayment(h, pay);
    h.cash -= pay;
    h.overdue_amount -= pay;
  }

  if (h.overdue_amount <= 0 && h.overdue_months > 0) {
    h.overdue_amount = 0;
    h.overdue_months = 0;
    credit_change_score(h, +10);
    credit_log(h, year, month, "просроченная задолженность полностью погашена");
    return;
  }

  if (h.overdue_months >= COLLECTORS_CALL_MONTH) {
    human_change_happiness(h, COLLECTORS_HAPPINESS_HIT);
    credit_log(h, year, month, "звонки коллекторов: просрочка " + std::to_string(h.overdue_months) + " мес");
  }

  if (h.overdue_months >= COLLECTORS_SEIZE_MONTH && h.bank != nullptr && h.deposit_acc >= 0) {
    const RUB seized = money_min(h.overdue_amount, bank_balance(*h.bank, h.deposit_acc));
    if (seized > 0 && bank_withdraw(*h.bank, h.deposit_acc, seized)) {
      apply_forced_repayment(h, seized);
      h.overdue_amount -= seized;
      credit_log(h, year, month, "взыскание: со вклада списано " + money_format(seized) + " в счёт просрочки");
      if (h.overdue_amount <= 0) {
        h.overdue_amount = 0;
        h.overdue_months = 0;
        credit_change_score(h, +10);
      }
    }
  }
}


// Mortgage

RUB credit_mortgage_annuity(RUB body, double rate_year_percent, int months) {
  return money_annuity(body, rate_year_percent, months);
}

bool credit_take_mortgage(Human& h, RUB price, int year, int month) {
  if (!h.alive || h.bankrupt || h.bankruptcy_in_progress) return false;
  if (h.credit_ban_months_left > 0 || h.has_mortgage || h.has_apartment || price <= 0) return false;
  if (h.bank == nullptr) return false;
  if (h.credit_score < 600 || h.overdue_months > 0) {
    credit_log(h, year, month, "ипотека отклонена: низкий рейтинг или активная просрочка");
    return false;
  }

  const RUB down = money_round(static_cast<double>(price) * MORTGAGE_DOWN_PERCENT / 100.0);
  const RUB liquid = h.cash + (h.deposit_acc >= 0 ? bank_balance(*h.bank, h.deposit_acc) : 0);
  if (liquid < down) {
    credit_log(h, year, month, "ипотека отклонена: не хватает на первоначальный взнос");
    return false;
  }

  const RUB body = price - down;
  const RUB payment = credit_mortgage_annuity(body, MORTGAGE_RATE_YEAR, MORTGAGE_YEARS * 12);
  const RUB income = human_total_income(h);
  if (income <= 0 || active_loan_payments(h) + payment > income * MAX_PAYMENT_INCOME_PERCENT / 100) {
    credit_log(h, year, month, "ипотека отклонена: платёж превышает 50% дохода с учётом кредитов");
    return false;
  }

  human_ensure_cash(h, down);
  if (h.cash < down) return false;

  h.cash -= down;
  h.total_expense += down;
  h.mortgage_debt = body;
  h.mortgage_payment = payment;
  h.mortgage_months_left = MORTGAGE_YEARS * 12;
  h.has_mortgage = true;
  h.has_apartment = true;
  h.apartment_price = price;
  h.rent = 0;
  h.mortgage_newly_opened = true;

  human_change_happiness(h, +10);
  credit_log(h, year, month, "оформлена ипотека: квартира " + money_format(price)
             + ", взнос " + money_format(down) + ", платёж " + money_format(payment));
  return true;
}

void credit_pay_mortgage(Human& h) {
  if (!h.has_mortgage || !h.alive || h.bankrupt || h.bankruptcy_in_progress) return;
  if (h.mortgage_newly_opened) {                                  // First installment starts next month
    h.mortgage_newly_opened = false;
    return;
  }

  const double r_month = money_monthly_rate(MORTGAGE_RATE_YEAR);
  const RUB interest = money_accrue(h.mortgage_debt, r_month);
  const RUB body_part = money_clamp(h.mortgage_payment - interest, 0, h.mortgage_debt);
  const RUB due = interest + body_part;

  const RUB paid = money_min(due, money_max(0, h.cash));
  const RUB paid_interest = money_min(paid, interest);
  const RUB paid_body = money_min(paid - paid_interest, h.mortgage_debt);

  h.mortgage_debt -= paid_body;
  h.cash -= paid;
  h.total_expense += paid;
  h.total_mortgage_interest += paid_interest;
  h.mortgage_interest_this_year += paid_interest;

  if (paid < due) {
    const RUB missed = due - paid;
    const RUB penalty = OVERDUE_PENALTY_FIXED + money_round(static_cast<double>(missed) * OVERDUE_PENALTY_RATE);
    h.mortgage_debt += penalty;
    h.total_penalties_paid += penalty;
    h.overdue_amount += missed + penalty;
    h.late_payments_count++;
    note_overdue(h);
    credit_change_score(h, -25);
    credit_log(h, h.current_year, h.current_month,
               "просрочка по ипотеке: недоплата " + money_format(missed) + ", штраф " + money_format(penalty));
  }

  if (h.mortgage_debt <= 0) {
    h.has_mortgage = false;
    h.mortgage_debt = 0;
    h.mortgage_months_left = 0;
    credit_change_score(h, +30);
    human_change_happiness(h, +20);
    credit_log(h, h.current_year, h.current_month, "ИПОТЕКА ПОЛНОСТЬЮ ПОГАШЕНА");
    return;
  }

  h.mortgage_months_left--;
  if (h.mortgage_months_left <= 0) {                              // Term expired with debt left: extend by 5 years
    h.mortgage_months_left = MORTGAGE_RESTRUCTURE_MONTHS;
    h.mortgage_payment = credit_mortgage_annuity(h.mortgage_debt, MORTGAGE_RATE_YEAR, h.mortgage_months_left);
    credit_change_score(h, -50);
    credit_log(h, h.current_year, h.current_month, "реструктуризация ипотеки на 60 месяцев");
  }
}

void credit_try_early_mortgage(Human& h) {
  if (!h.has_mortgage || h.bankrupt || h.bankruptcy_in_progress || h.overdue_amount > 0) return;

  const RUB buffer = human_monthly_expenses(h) * MORTGAGE_BUFFER_MONTHS;
  if (h.cash <= buffer) return;

  const RUB extra = h.cash - buffer;
  const RUB to_repay = money_min(money_round(static_cast<double>(extra) * MORTGAGE_EARLY_REPAY_SHARE), h.mortgage_debt);
  if (to_repay <= 0) return;

  h.mortgage_debt -= to_repay;
  h.cash -= to_repay;
  h.total_expense += to_repay;
  credit_log(h, h.current_year, h.current_month, "досрочное погашение ипотеки на " + money_format(to_repay));

  if (h.mortgage_debt <= 0) {
    h.has_mortgage = false;
    h.mortgage_debt = 0;
    h.mortgage_months_left = 0;
    credit_change_score(h, +30);
    human_change_happiness(h, +20);
    credit_log(h, h.current_year, h.current_month, "ИПОТЕКА ДОСРОЧНО ПОГАШЕНА");
  }
}

void credit_sell_apartment(Human& h, int year, int month) {
  if (!h.has_apartment) return;

  const RUB market_price = credit_apartment_price(h, year, month);
  h.cash += market_price;
  credit_log(h, year, month, "продажа квартиры за " + money_format(market_price));

  if (h.has_mortgage && h.mortgage_debt > 0) {
    const RUB repay = money_min(h.cash, h.mortgage_debt);
    h.cash -= repay;
    h.mortgage_debt -= repay;
  }

  h.has_apartment = false;
  h.has_mortgage = false;
  h.mortgage_debt = 0;
  h.mortgage_payment = 0;
  h.mortgage_months_left = 0;
  if (h.rent <= 0) h.rent = RF_MIN_RENT;
}


// Court bankruptcy scenario:
// procedure lasts 6 months with monthly lawyer fee and 50% wage garnishment
// after completion debts are written off, property is lost and credit ban applies

void credit_start_bankruptcy(Human& h, int year, int month) {
  if (!h.alive || h.bankrupt || h.bankruptcy_in_progress) return;

  h.bankruptcy_in_progress = true;
  h.bankruptcy_months_left = BANKRUPTCY_MONTHS;
  h.overdue_months = 0;
  h.overdue_amount = 0;
  credit_change_score(h, -100);
  human_change_happiness(h, -20);
  credit_log(h, year, month, "начата судебная процедура банкротства (6 месяцев)");
}

void credit_process_bankruptcy(Human& h, int year, int month) {
  if (!h.bankruptcy_in_progress) return;

  h.cash -= BANKRUPTCY_LAWYER_MONTHLY;
  h.total_expense += BANKRUPTCY_LAWYER_MONTHLY;
  h.total_bankruptcy_cost += BANKRUPTCY_LAWYER_MONTHLY;
  human_change_happiness(h, -3);
  h.bankruptcy_months_left--;

  if (h.bankruptcy_months_left > 0) return;

  for (int i = 0; i < MAX_CREDITS; ++i) {
    if (h.bank != nullptr && h.loan_accs[i] >= 0) bank_close_account(*h.bank, h.loan_accs[i]);
    if (h.mfo != nullptr && h.mfo_accs[i] >= 0) bank_close_account(*h.mfo, h.mfo_accs[i]);
    h.loan_accs[i] = -1;
    h.mfo_accs[i] = -1;
  }
  if (h.bank != nullptr && h.deposit_acc >= 0) bank_close_account(*h.bank, h.deposit_acc);

  h.cash = 0;
  h.has_mortgage = false;
  h.mortgage_debt = 0;
  h.mortgage_payment = 0;
  h.mortgage_months_left = 0;
  h.has_apartment = false;

  h.bankrupt = true;
  h.bankruptcy_in_progress = false;
  h.credit_ban_months_left = BANKRUPTCY_CREDIT_BAN_MONTHS;
  h.credit_score = CREDIT_SCORE_MIN;

  h.food = money_min(h.food, RF_AUSTERITY_FOOD);                  // Austerity mode after losing property and savings
  h.utilities = money_min(h.utilities, RF_AUSTERITY_UTILITIES);
  h.rent = RF_MIN_RENT;                                           // Human moves to a modest rental after losing property

  credit_log(h, year, month, "банкротство завершено: долги списаны, мораторий на кредиты 60 месяцев");
}

void credit_tick_timers(Human& h) {
  if (h.credit_ban_months_left > 0) {
    h.credit_ban_months_left--;
  }
}
