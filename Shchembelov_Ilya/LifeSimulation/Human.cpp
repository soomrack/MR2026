#include "Human.h"                                                // Struct and functions for human
#include "Credit.h"                                               // Credit scenarios: loans, mortgage, overdue, bankruptcy

#include <cstdio>                                                 // Library for formatted console output


namespace {

constexpr RUB CASH_KEEP = 50000;                                  // Cash buffer kept at hand before moving surplus to deposit

// Sum of monthly payments for one slot array of loans

RUB sum_slot_payments(const Human& h, Bank* bank, const int* accs) {
  if (bank == nullptr) return 0;

  RUB sum = 0;
  for (int i = 0; i < MAX_CREDITS; ++i) {
    if (accs[i] < 0) continue;
    const Account* a = bank_get(*bank, accs[i]);
    if (a == nullptr || !a->active || a->balance <= 0) continue;
    if (a->opened_year == h.current_year && a->opened_month == h.current_month) continue;
    sum += money_min(a->monthly_payment, a->balance);
  }
  return sum;
}

// Basic monthly needs paid from cash

void pay_basic_needs(Human& h) {
  const RUB needs = h.food + h.utilities + h.rent;
  if (needs <= 0) return;

  h.cash -= needs;
  h.total_expense += needs;
}

} // namespace


// Initialization and account binding

void human_init(Human& h, const std::string& name, Bank& bank) {
  h = Human{};                                                    // Reset every field so re-initialization leaves no stale state
  h.name = name;
  h.bank = &bank;

  h.cash = 200000;
  h.salary = 100000;
  h.salary2 = 0;

  h.food = 25000;
  h.utilities = 8000;
  h.rent = 0;

  h.credit_score = 700;
  h.happiness = 80;
  h.apartment_price = 8000000;
}

void human_attach_accounts(Human& h, int debit, int deposit) {
  h.debit_acc = debit;
  h.deposit_acc = deposit;
}

void human_attach_mfo(Human& h, Bank& mfo) {
  h.mfo = &mfo;
}


// Monthly life cycle scenario:
// salary -> basic needs -> mortgage -> consumer/MFO payments
// -> court bankruptcy or deficit borrowing -> collection
// -> refinancing -> early repayment -> moving surplus to deposit

void human_live_month(Human& h, int year, int month) {
  if (!h.alive) return;

  h.current_year = year;
  h.current_month = month;

  RUB income = human_total_income(h);
  if (h.bankruptcy_in_progress) {                                 // Court seizes half of income during bankruptcy procedure
    income = money_round(static_cast<double>(income) * (1.0 - BANKRUPTCY_WAGE_GARNISHMENT));
  }
  h.cash += income;
  h.total_income += income;

  pay_basic_needs(h);

  credit_pay_mortgage(h);
  credit_pay_loans(h);
  credit_tick_timers(h);
  credit_process_bankruptcy(h, year, month);

  if (h.cash < 0 && !h.bankruptcy_in_progress) {
    credit_handle_deficit(h, year, month);
  }

  credit_process_collection(h, year, month);
  credit_try_refinance(h, year, month);
  credit_try_early_repay(h);

  if (h.cash > CASH_KEEP && h.overdue_months == 0 && !h.bankruptcy_in_progress) {
    human_move_to_deposit(h, h.cash - CASH_KEEP);
  }
}


// Cash and deposit operations

void human_ensure_cash(Human& h, RUB target) {
  if (h.cash >= target || h.bank == nullptr || h.deposit_acc < 0) return;

  const RUB need = target - h.cash;
  const RUB have = bank_balance(*h.bank, h.deposit_acc);
  const RUB take = money_min(need, have);
  if (take <= 0) return;

  if (bank_withdraw(*h.bank, h.deposit_acc, take)) {
    h.cash += take;
  }
}

void human_move_to_deposit(Human& h, RUB amount) {
  if (h.bank == nullptr || h.deposit_acc < 0 || amount <= 0) return;

  const RUB move = money_min(amount, h.cash);
  if (move <= 0) return;

  if (bank_deposit(*h.bank, h.deposit_acc, move)) {
    h.cash -= move;
  }
}

void human_change_happiness(Human& h, int delta) {
  h.happiness = static_cast<int>(money_clamp(h.happiness + delta, 0, 100));
}


// Financial queries

RUB human_total_income(const Human& h) {
  return h.salary + h.salary2;
}

RUB human_total_loan_debt(const Human& h) {
  RUB debt = 0;
  if (h.bank != nullptr) {
    for (int i = 0; i < MAX_CREDITS; ++i) {
      if (h.loan_accs[i] >= 0) debt += bank_debt(*h.bank, h.loan_accs[i]);
    }
  }
  if (h.mfo != nullptr) {
    for (int i = 0; i < MAX_CREDITS; ++i) {
      if (h.mfo_accs[i] >= 0) debt += bank_debt(*h.mfo, h.mfo_accs[i]);
    }
  }
  return debt;
}

RUB human_monthly_loan_payments(const Human& h) {
  return sum_slot_payments(h, h.bank, h.loan_accs)
       + sum_slot_payments(h, h.mfo, h.mfo_accs);
}

RUB human_monthly_expenses(const Human& h) {
  RUB total = h.food + h.utilities + h.rent + human_monthly_loan_payments(h);
  if (h.has_mortgage) {
    total += h.mortgage_payment;
  }
  return total;
}


// Printing human financial state

void human_print(const Human& h) {
  const RUB deposit = (h.bank != nullptr && h.deposit_acc >= 0)
                    ? bank_balance(*h.bank, h.deposit_acc) : 0;
  const int bank_loans = h.bank != nullptr ? bank_count_active_loans(*h.bank, h.name) : 0;
  const int mfo_loans = h.mfo != nullptr ? bank_count_active_loans(*h.mfo, h.name) : 0;

  std::printf("\n=== %s ===\n", h.name.c_str());
  std::printf("Наличные:               %12s руб\n", money_format(h.cash).c_str());
  std::printf("Вклад:                  %12s руб\n", money_format(deposit).c_str());
  std::printf("Зарплата (осн + доп):   %12s руб\n", money_format(human_total_income(h)).c_str());
  std::printf("Обычные траты в месяц:  %12s руб\n", money_format(human_monthly_expenses(h)).c_str());
  std::printf("Кредитный рейтинг:      %12d\n", h.credit_score);
  std::printf("Долг по кредитам/МФО:   %12s руб (кредитов: %d, микрозаймов: %d)\n",
              money_format(human_total_loan_debt(h)).c_str(),
              bank_loans, mfo_loans);

  if (h.has_mortgage) {
    std::printf("Ипотека:                %12s руб (платёж %s, осталось %d мес)\n",
                money_format(h.mortgage_debt).c_str(),
                money_format(h.mortgage_payment).c_str(),
                h.mortgage_months_left);
  }
  std::printf("Квартира:               %s\n", h.has_apartment ? "да" : "нет");
  std::printf("Просрочка:              %d мес на сумму %s руб (пропусков: %d)\n",
              h.overdue_months, money_format(h.overdue_amount).c_str(), h.late_payments_count);
  std::printf("Рефинансирований:       %d\n", h.refinancings_count);
  std::printf("Банкрот: %s", h.bankrupt ? "да" : "нет");
  if (h.bankruptcy_in_progress) {
    std::printf(" (идёт процедура, осталось %d мес)", h.bankruptcy_months_left);
  } else if (h.credit_ban_months_left > 0) {
    std::printf(" (мораторий на кредиты: %d мес)", h.credit_ban_months_left);
  }
  std::printf("\nСчастье: %d, всего доходов: %s, всего расходов: %s\n",
              h.happiness,
              money_format(h.total_income).c_str(),
              money_format(h.total_expense).c_str());
}
