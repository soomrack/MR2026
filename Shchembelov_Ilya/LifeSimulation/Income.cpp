#include "Income.h"                                               // Sources of human income
#include "Tax.h"                                                  // NDFL withholding and tax deductions
#include "Credit.h"                                               // Credit verbose flag and bankruptcy garnishment constant
#include "Economy.h"                                              // RF 2026 social benefits and MROT
#include "Random.h"                                               // Random number generation functions

#include <cstdio>                                                 // Library for formatted console output


namespace {

void income_log(const Human& h, int year, int month, const std::string& msg) {
  if (!credit_is_verbose()) return;
  std::printf("[%04d-%02d] %-5s %s\n", year, month, h.name.c_str(), msg.c_str());
}

} // namespace


// Sick leave pay scenario (СФР, 2026):
// depends on total insurance experience: >=8 years -> 100%, 5..8 years -> 80%, <5 years -> 60%
// with less than 6 months of experience benefit cannot exceed MROT
// monthly benefit cannot exceed the yearly cap

double income_sick_leave_share(const Human& h) {
  if (h.work_experience_months >= SICK_FULL_EXPERIENCE_MONTHS) return 1.00;
  if (h.work_experience_months >= SICK_MIDDLE_EXPERIENCE_MONTHS) return 0.80;
  return 0.60;
}

// Unemployment benefit scenario (2026):
// months 1..3: 75% of average earnings capped at 15 886 rub
// months 4..6: 60% of average earnings capped at 6 209 rub
// never below 1 863 rub, exempt from NDFL

RUB income_unemployment_benefit(const Human& h) {
  const int elapsed = h.unemployment_months_total > h.unemployed_months
                    ? h.unemployment_months_total - h.unemployed_months : 0;
  const bool first_tier = elapsed < UNEMPLOYMENT_T1_MONTHS;

  const double share = first_tier ? UNEMPLOYMENT_SHARE_T1 : UNEMPLOYMENT_SHARE_T2;
  const RUB cap = first_tier ? UNEMPLOYMENT_BENEFIT_MAX_T1 : UNEMPLOYMENT_BENEFIT_MAX_T2;
  const RUB raw = money_round(static_cast<double>(h.salary) * share);
  return money_clamp(raw, UNEMPLOYMENT_BENEFIT_MIN, cap);
}


// Main job, second job and benefits scenario:
// contractual salary cannot be reduced arbitrarily (ст. 57, 135 ТК РФ)
// in December salaries are indexed by 4.5% for employees past probation
// unemployed receives state benefit, sick receives experience-based benefit
// half of net income is garnished during court bankruptcy

RUB income_apply_salary(Human& h) {
  if (!h.alive) return 0;

  if (h.current_month == 1) {                                     // Progressive NDFL base resets on January 1st
    h.work_income_this_year = 0;
  }

  if (h.unemployed_months > 0) {
    const RUB benefit = income_unemployment_benefit(h);
    h.unemployed_months--;
    h.cash += benefit;
    h.total_income += benefit;
    h.total_other_income += benefit;
    return benefit;
  }

  if (h.current_month == SALARY_INDEXATION_MONTH && h.probation_months_left == 0) {
    const double factor = 1.0 + h.salary_indexation / 100.0;
    h.salary = money_round(static_cast<double>(h.salary) * factor);
    if (h.has_second_job) {
      h.salary2 = money_round(static_cast<double>(h.salary2) * factor);
    }
    income_log(h, h.current_year, h.current_month,
               "индексация оклада: " + money_format(h.salary) + " руб");
  }

  const bool was_sick = h.sick_months > 0;
  RUB gross = 0;
  if (was_sick) {
    h.sick_months--;
    gross = money_min(money_round(static_cast<double>(h.salary) * income_sick_leave_share(h)),
                      SICK_LEAVE_MAX_MONTHLY);
    if (h.work_experience_months < SICK_MIN_EXPERIENCE_MONTHS) {
      gross = money_min(gross, RF_MROT);
    }
  } else {
    gross = h.salary;                                             // Full contractual salary regardless of depression
    if (h.has_second_job) {
      gross += h.salary2;
    }
    h.work_experience_months++;
    if (h.probation_months_left > 0) {
      h.probation_months_left--;
    }
    income_update_work_rating(h);
  }

  if (h.has_side_job) {
    gross += h.side_job_income;
  }

  const RUB ndfl = tax_withhold_ndfl(h, gross);
  RUB net = gross - ndfl;
  if (h.bankruptcy_in_progress) {
    net -= money_round(static_cast<double>(net) * BANKRUPTCY_WAGE_GARNISHMENT);
  }

  h.cash += net;
  h.total_income += net;
  h.total_salary_income += net;
  return net;
}

void income_set_second_job(Human& h, bool active, RUB monthly_salary) {
  h.has_second_job = active;
  h.salary2 = active ? money_max(0, monthly_salary) : 0;
}


// Side job scenario:
// two consecutive months with negative cash force human to find a 6-month side job
// side job pays starting next month and does not overwrite permanent second job

void income_update_side_job(Human& h) {
  if (!h.alive || h.bankrupt) return;

  if (h.cash < 0) {
    h.months_in_deficit++;
  } else {
    h.months_in_deficit = 0;
  }

  if (h.has_side_job) {
    h.side_job_months_left--;
    if (h.side_job_months_left <= 0) {
      h.has_side_job = false;
      h.side_job_months_left = 0;
      income_log(h, h.current_year, h.current_month, "временная подработка закончилась");
    }
  }

  if (!h.has_side_job && h.months_in_deficit >= SIDE_JOB_DEFICIT_MONTHS) {
    h.has_side_job = true;
    h.side_job_months_left = SIDE_JOB_DURATION_MONTHS;
    h.side_jobs_total++;
    human_change_happiness(h, -3);
    income_log(h, h.current_year, h.current_month,
               "начата подработка +" + money_format(h.side_job_income) + "/мес на 6 мес");
  }
}


// Work performance rating scenario:
// depression and low happiness reduce work rating over time
// salary stays untouched, but rating drives bonuses, promotions and dismissal risk

void income_update_work_rating(Human& h) {
  if (!h.alive || h.unemployed_months > 0 || h.sick_months > 0) return;

  int delta = WORK_RATING_NORMAL_RECOVERY;
  if (h.depressed) {
    delta = WORK_RATING_DEPRESSION_HIT;
  } else if (h.happiness < 30) {
    delta = WORK_RATING_LOW_MOOD_HIT;
  } else if (h.happiness > 70) {
    delta = WORK_RATING_GOOD_MOOD_BONUS;
  }

  h.work_rating = static_cast<int>(money_clamp(h.work_rating + delta, 0, WORK_RATING_MAX));
}


// Dismissal risk scenario:
// employees on sick leave cannot be dismissed (ст. 81 ТК РФ)
// probation period carries elevated risk (ст. 71 ТК РФ)
// low work rating sharply increases risk of dismissal for poor performance

double income_dismissal_chance(const Human& h) {
  if (!h.alive || h.unemployed_months > 0 || h.sick_months > 0) return 0.0;
  if (h.probation_months_left > 0) return DISMISSAL_CHANCE_PROBATION;

  if (h.work_rating >= 80) return DISMISSAL_CHANCE_TOP;
  if (h.work_rating >= 50) return DISMISSAL_CHANCE_NORMAL;
  if (h.work_rating >= 30) return DISMISSAL_CHANCE_LOW;
  return DISMISSAL_CHANCE_CRITICAL;
}

bool income_try_dismissal(Human& h, int year, int month) {
  if (!random_chance(income_dismissal_chance(h))) return false;

  h.unemployment_months_total = random_range(3, 6);
  h.unemployed_months = h.unemployment_months_total;
  h.probation_months_left = 0;
  h.has_side_job = false;
  h.jobs_lost++;
  human_change_happiness(h, -10);
  income_log(h, year, month, "УВОЛЬНЕНИЕ (рейтинг " + std::to_string(h.work_rating)
             + "): поиск работы " + std::to_string(h.unemployed_months) + " мес");
  return true;
}


// Job search scenario:
// unemployed human has 25% chance per month to find a new job
// new salary is 90% of previous but never below RF MROT
// starts with 3-month probation period and rating 60

bool income_try_new_job(Human& h, int year, int month) {
  if (!h.alive || h.unemployed_months == 0) return false;
  if (!random_chance(NEW_JOB_CHANCE)) return false;

  h.unemployed_months = 0;
  h.unemployment_months_total = 0;
  h.salary = money_max(RF_MROT, money_round(static_cast<double>(h.salary) * NEW_JOB_SALARY_FACTOR));
  h.work_rating = NEW_JOB_START_RATING;
  h.probation_months_left = PROBATION_MONTHS;
  human_change_happiness(h, +5);
  income_log(h, year, month, "новая работа: оклад " + money_format(h.salary)
             + " руб (испытательный срок 3 мес)");
  return true;
}


// Promotion scenario:
// once a year in December employee past probation with rating >= 75 has 20% chance of +10% salary

bool income_try_promotion(Human& h, int year, int month) {
  if (!h.alive || h.bankrupt || month != SALARY_INDEXATION_MONTH) return false;
  if (h.unemployed_months > 0 || h.sick_months > 0 || h.probation_months_left > 0) return false;
  if (h.work_rating < PROMOTION_MIN_RATING) return false;
  if (!random_chance(PROMOTION_CHANCE)) return false;

  h.salary = money_round(static_cast<double>(h.salary) * PROMOTION_FACTOR);
  human_change_happiness(h, +5);
  income_log(h, year, month, "повышение зарплаты: " + money_format(h.salary) + " руб");
  return true;
}


// Bonus scenario:
// depression or low happiness (<=30) rules out bonus completely
// otherwise chance and size scale with work rating (50..69 -> 4%, 70..84 -> 8%, >=85 -> 15%)
// bonus is work income and is subject to NDFL

RUB income_try_bonus(Human& h, int year, int month) {
  if (!h.alive || h.bankrupt || h.unemployed_months > 0 || h.sick_months > 0) return 0;
  if (h.probation_months_left > 0 || h.depressed || h.happiness <= 30) return 0;

  double chance = 0.0;
  if (h.work_rating >= 85) {
    chance = 0.15;
  } else if (h.work_rating >= 70) {
    chance = 0.08;
  } else if (h.work_rating >= 50) {
    chance = 0.04;
  }
  if (!random_chance(chance)) return 0;

  const RUB gross_bonus = money_round(static_cast<double>(BONUS_AMOUNT) * h.work_rating / 100.0);
  const RUB ndfl = tax_withhold_ndfl(h, gross_bonus);
  const RUB net = gross_bonus - ndfl;
  h.cash += net;
  h.total_income += net;
  h.total_bonus_income += net;
  human_change_happiness(h, +2);
  income_log(h, year, month, "премия: +" + money_format(net) + " руб (после НДФЛ)");
  return net;
}


// Deposit interest scenario:
// bank_accrue_monthly already added interest to deposit balance
// here we only record it in human income statistics once per month

RUB income_track_deposit_interest(Human& h) {
  if (h.bank == nullptr || h.deposit_acc < 0) return 0;

  const Account* a = bank_get(*h.bank, h.deposit_acc);
  if (a == nullptr || !a->active || a->accrued_this_month <= 0) return 0;

  const RUB interest = a->accrued_this_month;
  h.total_deposit_interest += interest;
  h.total_income += interest;
  return interest;
}


// Tax refund scenario:
// in April human receives social and mortgage interest deductions via Tax module

RUB income_apply_tax_refund(Human& h, int year, int month) {
  const RUB refund = tax_apply_refund(h, year, month);
  if (refund > 0) {
    income_log(h, year, month, "налоговый вычет: +" + money_format(refund) + " руб");
  }
  return refund;
}


// Cashback scenario:
// 1% of monthly food spending returns to cash at the end of the month

RUB income_apply_cashback(Human& h) {
  if (!h.alive || h.bankrupt || h.food <= 0) return 0;

  const RUB cashback = money_round(static_cast<double>(h.food) * CASHBACK_RATE);
  if (cashback <= 0) return 0;

  h.cash += cashback;
  h.total_income += cashback;
  h.total_other_income += cashback;
  return cashback;
}


// One-time random income sources

RUB income_apply_gift(Human& h, int year, int month) {
  if (!h.alive) return 0;

  const RUB amount = random_money(GIFT_MIN, GIFT_MAX);
  h.cash += amount;
  h.total_income += amount;
  h.total_other_income += amount;
  human_change_happiness(h, +5);
  income_log(h, year, month, "денежный подарок: +" + money_format(amount) + " руб");
  return amount;
}

RUB income_apply_inheritance(Human& h, int year, int month) {
  if (!h.alive) return 0;

  const RUB amount = random_money(INHERITANCE_MIN, INHERITANCE_MAX);
  h.cash += amount;
  h.total_income += amount;
  h.total_other_income += amount;
  human_change_happiness(h, -5);
  income_log(h, year, month, "наследство: +" + money_format(amount) + " руб");
  return amount;
}
