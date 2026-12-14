#include "Human.h"                                                // Struct and functions for human
#include "Credit.h"                                               // Credit scenarios: loans, mortgage, overdue, bankruptcy
#include "Income.h"                                               // Sources of human income and work rating
#include "Tax.h"                                                  // NDFL base rate for income estimation
#include "Economy.h"                                              // RF 2026 inflation and social parameters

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

// Basic monthly needs paid from cash with individual category inflation

void pay_basic_needs(Human& h) {
  const RUB needs = h.food + h.utilities + h.rent;
  if (needs > 0) {
    h.cash -= needs;
    h.total_expense += needs;
  }

  if (h.food > 0) h.food = money_inflate(h.food, h.infl_food, 1);
  if (h.utilities > 0) h.utilities = money_inflate(h.utilities, h.infl_utilities, 1);
  if (h.rent > 0) h.rent = money_inflate(h.rent, h.infl_rent, 1);
}

} // namespace


// Initialization and account binding

void human_init(Human& h, const std::string& name, Bank& bank) {
  h = Human{};                                                    // Reset every field so re-initialization leaves no stale state
  h.name = name;
  h.bank = &bank;

  h.cash = 200000;
  h.salary = 100000;
  h.salary_indexation = DEFAULT_SALARY_INDEXATION;
  h.side_job_income = DEFAULT_SIDE_JOB_INCOME;
  h.work_rating = WORK_RATING_START;
  h.work_experience_months = 24;

  h.food = 25000;
  h.utilities = 8000;
  h.rent = 0;
  h.infl_food = INFL_FOOD_YEAR;
  h.infl_utilities = INFL_UTILITIES_YEAR;
  h.infl_rent = INFL_RENT_YEAR;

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
// deposit interest stats -> work income -> basic needs with inflation -> mortgage
// -> loan payments -> tax refund -> side job -> bankruptcy or deficit borrowing
// -> collection -> refinancing -> early repayment -> work events -> cashback -> deposit

void human_live_month(Human& h, int year, int month) {
  if (!h.alive) return;

  h.current_year = year;
  h.current_month = month;

  income_track_deposit_interest(h);
  income_apply_salary(h);
  pay_basic_needs(h);

  credit_pay_mortgage(h);
  credit_pay_loans(h);
  credit_tick_timers(h);
  income_apply_tax_refund(h, year, month);

  income_update_side_job(h);
  credit_process_bankruptcy(h, year, month);

  if (h.cash < 0 && !h.bankruptcy_in_progress) {
    credit_handle_deficit(h, year, month);
  }

  credit_process_collection(h, year, month);
  credit_try_refinance(h, year, month);
  credit_try_early_repay(h);

  income_try_promotion(h, year, month);
  income_try_bonus(h, year, month);
  income_try_dismissal(h, year, month);
  income_try_new_job(h, year, month);

  income_apply_cashback(h);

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
  if (!h.alive || h.unemployed_months > 0 || h.sick_months > 0) return 0;

  RUB gross = h.salary;                                           // Contractual salary is never cut due to depression
  if (h.has_second_job) gross += h.salary2;
  if (h.has_side_job) gross += h.side_job_income;

  const RUB ndfl = money_round(static_cast<double>(gross) * NDFL_RATE_1);
  return gross - ndfl;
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
  std::printf("Доход в месяц (на руки):%12s руб\n", money_format(human_total_income(h)).c_str());
  std::printf("Рейтинг на работе:      %12d / 100 (стаж %d мес, увольнений: %d)\n",
              h.work_rating, h.work_experience_months, h.jobs_lost);
  std::printf("Траты в месяц:          %12s руб (инфляция еда %.1f%%, ЖКХ %.1f%%, аренда %.1f%%)\n",
              money_format(human_monthly_expenses(h)).c_str(),
              h.infl_food, h.infl_utilities, h.infl_rent);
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

  std::printf("\n--- Доходы за всё время ---\n");
  std::printf("Зарплата и подработки:  %12s руб\n", money_format(h.total_salary_income).c_str());
  std::printf("Премии (после НДФЛ):    %12s руб\n", money_format(h.total_bonus_income).c_str());
  std::printf("Проценты по вкладам:    %12s руб\n", money_format(h.total_deposit_interest).c_str());
  std::printf("Налоговые вычеты:       %12s руб\n", money_format(h.total_tax_refund).c_str());
  std::printf("Пособия/кэшбэк/прочее:  %12s руб\n", money_format(h.total_other_income).c_str());
  std::printf("Уплачено НДФЛ:          %12s руб\n", money_format(h.ndfl_paid_total).c_str());
  std::printf("Счастье: %d, всего доходов: %s, всего расходов: %s\n",
              h.happiness,
              money_format(h.total_income).c_str(),
              money_format(h.total_expense).c_str());
}
