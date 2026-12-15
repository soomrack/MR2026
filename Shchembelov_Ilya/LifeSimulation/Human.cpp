#include "Human.h"                                                // Human state and monthly life cycle
#include "Credit.h"                                               // Loans, mortgage, bankruptcy
#include "Income.h"                                               // Salary, benefits, work rating
#include "Events.h"                                               // Illnesses, mood, household events
#include "Tax.h"                                                  // NDFL base rate
#include "Economy.h"                                              // RF 2026 parameters

#include <cstdio>                                                 // printf


namespace {

constexpr RUB CASH_KEEP = 50000;                                  // Cash kept on hand, surplus goes to deposit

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

// Food, household and clothes inflate monthly;
// utilities go up in July, rent in September

void pay_basic_needs(Human& h) {
  const RUB needs = h.food + h.utilities + h.rent + h.household + h.clothing;
  if (needs > 0) {
    h.cash -= needs;
    h.total_expense += needs;
  }

  if (h.food > 0) h.food = money_inflate(h.food, h.infl_food, 1);
  if (h.household > 0) h.household = money_inflate(h.household, h.infl_household, 1);
  if (h.clothing > 0) h.clothing = money_inflate(h.clothing, h.infl_clothing, 1);
  if (h.current_month == UTILITY_INDEXATION_MONTH && h.utilities > 0) {
    h.utilities = money_inflate(h.utilities, h.infl_utilities, 12);
  }
  if (h.current_month == RENT_REVISION_MONTH && h.rent > 0) {
    h.rent = money_inflate(h.rent, h.infl_rent, 12);
  }
}

} // namespace


void human_init(Human& h, const std::string& name, Bank& bank) {
  h = Human{};
  h.name = name;
  h.bank = &bank;

  h.cash = 200000;
  h.salary = 120000;
  h.salary_indexation = DEFAULT_SALARY_INDEXATION;
  h.side_job_income = DEFAULT_SIDE_JOB_INCOME;
  h.work_rating = WORK_RATING_START;
  h.work_experience_months = 24;

  h.food = 25000;
  h.utilities = 8000;
  h.rent = 0;
  h.household = 3000;
  h.clothing = 4000;
  h.infl_food = INFL_FOOD_YEAR;
  h.infl_utilities = INFL_UTILITIES_YEAR;
  h.infl_rent = INFL_RENT_YEAR;
  h.infl_household = INFL_HOUSEHOLD_YEAR;
  h.infl_clothing = INFL_CLOTHING_YEAR;

  car_init(h.car);
  pet_init(h.pet);

  h.health = 90;
  h.health_max = 100;
  h.chronic_monthly_cost = CHRONIC_MONTHLY_COST;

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


// Order of a month:
// salary -> basic needs -> car -> pet -> chronic pills -> mortgage -> loans
// -> tax refund -> random events -> side job -> deficit/bankruptcy
// -> collection -> refinancing -> early repayment -> work events -> cashback -> deposit

void human_live_month(Human& h, int year, int month) {
  if (!h.alive) return;

  h.current_year = year;
  h.current_month = month;

  income_track_deposit_interest(h);
  income_apply_salary(h);
  pay_basic_needs(h);

  car_monthly(h, year, month);
  pet_monthly(h, year, month);
  if (h.has_chronic_disease && !h.bankruptcy_in_progress) {
    h.cash -= h.chronic_monthly_cost;
    h.total_expense += h.chronic_monthly_cost;
    h.total_medical_spent += h.chronic_monthly_cost;
    h.medical_spent_this_year += h.chronic_monthly_cost;
  }

  credit_pay_mortgage(h);
  credit_pay_loans(h);
  credit_tick_timers(h);
  income_apply_tax_refund(h, year, month);

  process_all_events(h, year, month);

  income_update_side_job(h);
  credit_process_bankruptcy(h, year, month);

  if (h.cash < 0 && !h.bankruptcy_in_progress && h.alive) {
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


RUB human_total_income(const Human& h) {
  if (!h.alive || h.unemployed_months > 0 || h.sick_months > 0) return 0;

  RUB gross = h.salary;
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
  RUB total = h.food + h.utilities + h.rent + h.household + h.clothing + human_monthly_loan_payments(h);
  if (h.car.has_car) total += h.car.broken ? h.car.taxi_cost : h.car.fuel_cost;
  if (h.pet.has_pet) total += h.pet.monthly_cost;
  if (h.has_chronic_disease) total += h.chronic_monthly_cost;
  if (h.has_mortgage) total += h.mortgage_payment;
  return total;
}

RUB human_liquid_capital(const Human& h) {
  RUB net = h.cash;
  if (h.bank != nullptr && h.deposit_acc >= 0) net += bank_balance(*h.bank, h.deposit_acc);
  if (h.bank != nullptr && h.debit_acc >= 0) net += bank_balance(*h.bank, h.debit_acc);
  net += car_market_value(h.car);
  net -= human_total_loan_debt(h);
  net -= h.mortgage_debt;
  return net;
}

RUB human_net_worth(const Human& h) {
  RUB net = human_liquid_capital(h);
  if (h.has_apartment) {
    net += credit_apartment_price(h, h.current_year, h.current_month);
  }
  return net;
}


void human_print(const Human& h) {
  const RUB deposit = (h.bank != nullptr && h.deposit_acc >= 0)
                    ? bank_balance(*h.bank, h.deposit_acc) : 0;
  const int bank_loans = h.bank != nullptr ? bank_count_active_loans(*h.bank, h.name) : 0;
  const int mfo_loans = h.mfo != nullptr ? bank_count_active_loans(*h.mfo, h.name) : 0;

  std::printf("\n=== %s (%s) ===\n", h.name.c_str(), h.alive ? "жив" : "УМЕР");
  std::printf("Наличные:               %12s руб\n", money_format(h.cash).c_str());
  std::printf("Вклад:                  %12s руб\n", money_format(deposit).c_str());
  std::printf("Доход в месяц (на руки):%12s руб\n", money_format(human_total_income(h)).c_str());
  std::printf("Рейтинг на работе:      %12d / 100 (стаж %d мес, увольнений: %d)\n",
              h.work_rating, h.work_experience_months, h.jobs_lost);
  std::printf("Траты в месяц:          %12s руб\n", money_format(human_monthly_expenses(h)).c_str());
  std::printf("  еда %s, ЖКХ %s, аренда %s, быт/одежда %s\n",
              money_format(h.food).c_str(), money_format(h.utilities).c_str(),
              money_format(h.rent).c_str(), money_format(h.household + h.clothing).c_str());
  car_print(h.car);
  pet_print(h.pet);
  std::printf("Здоровье: %d / %d, счастье: %d%s\n",
              h.health, h.health_max, h.happiness, h.depressed ? " (депрессия)" : "");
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

  std::printf("\n--- Итоги за всё время ---\n");
  std::printf("Зарплата и подработки:  %12s руб\n", money_format(h.total_salary_income).c_str());
  std::printf("Премии (после НДФЛ):    %12s руб\n", money_format(h.total_bonus_income).c_str());
  std::printf("Проценты по вкладам:    %12s руб\n", money_format(h.total_deposit_interest).c_str());
  std::printf("Налоговые вычеты:       %12s руб\n", money_format(h.total_tax_refund).c_str());
  std::printf("Пособия/кэшбэк/прочее:  %12s руб\n", money_format(h.total_other_income).c_str());
  std::printf("Уплачено НДФЛ:          %12s руб\n", money_format(h.ndfl_paid_total).c_str());
  std::printf("Медицина/терапия:       %12s руб\n", money_format(h.total_medical_spent + h.total_therapy_spent).c_str());
  std::printf("Всего доходов:          %12s руб\n", money_format(h.total_income).c_str());
  std::printf("Всего расходов:         %12s руб\n", money_format(h.total_expense).c_str());
  std::printf("Чистый капитал:         %12s руб (ликвидный %s)\n",
              money_format(human_net_worth(h)).c_str(),
              money_format(human_liquid_capital(h)).c_str());
}
