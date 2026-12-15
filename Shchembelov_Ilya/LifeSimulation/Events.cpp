#include "Events.h"                                               // Random and passive life events
#include "Income.h"                                               // Happiness, gifts, inheritance
#include "Credit.h"                                               // Verbose flag
#include "Random.h"                                               // Random helpers

#include <cstdio>                                                 // printf


namespace {

void event_log(const Human& h, int year, int month, const std::string& msg) {
  if (!credit_is_verbose()) return;
  std::printf("[%04d-%02d] %-5s %s\n", year, month, h.name.c_str(), msg.c_str());
}

int clamp_int(int v, int lo, int hi) {
  if (v < lo) return lo;
  if (v > hi) return hi;
  return v;
}

// Paid treatment halves health loss; unpaid bill goes to cash minus and is covered by loans later

void treat(Human& h, int year, int month,
           const std::string& name, RUB cost,
           int health_loss, int sick_months) {
  const bool can_pay = h.cash >= cost;
  const int loss = can_pay ? health_loss / 2 : health_loss;

  h.cash -= cost;
  h.total_expense += cost;
  h.total_medical_spent += cost;
  h.medical_spent_this_year += cost;
  human_change_health(h, -loss);
  human_change_happiness(h, -3);

  if (sick_months > 0) {
    h.sick_months = sick_months;
  }

  event_log(h, year, month, name + (can_pay ? " (лечение): -" : " (БЕЗ лечения): -") + money_format(cost) + " руб");
}

} // namespace


void human_change_health(Human& h, int delta) {
  if (!h.alive) return;

  h.health = clamp_int(h.health + delta, 0, h.health_max);
  if (h.health <= 0) {
    h.health = 0;
    h.alive = false;
  }
}


// Each illness rolls independently; skipped while already on sick leave

void event_illness(Human& h, int year, int month) {
  if (!h.alive || h.sick_months > 0) return;

  if (random_chance(COLD_CHANCE)) {
    treat(h, year, month, "простуда", COLD_COST, 2, 0);
    h.cold_count++;
  }
  if (random_chance(FLU_CHANCE)) {
    treat(h, year, month, "грипп", FLU_COST, 4, 1);
    h.flu_count++;
  }
  if (random_chance(POISONING_CHANCE)) {
    treat(h, year, month, "пищевое отравление", POISONING_COST, 3, 0);
  }
  if (random_chance(INJURY_CHANCE)) {
    treat(h, year, month, "травма", INJURY_COST, 10, 1);
    h.injury_count++;
  }
  if (!h.has_chronic_disease && random_chance(CHRONIC_CHANCE)) {
    h.has_chronic_disease = true;
    h.chronic_monthly_cost = CHRONIC_MONTHLY_COST;
    h.health_max = clamp_int(h.health_max - 5, HEALTH_MAX_FLOOR, 100);
    if (h.health > h.health_max) h.health = h.health_max;
    human_change_happiness(h, -5);
    event_log(h, year, month, "хроническое заболевание (3000/мес на лекарства)");
  }
  if (random_chance(HOSPITAL_CHANCE)) {
    treat(h, year, month, "госпитализация", HOSPITAL_COST, 20, 2);
    h.hospital_count++;
    h.health_max = clamp_int(h.health_max - 10, HEALTH_MAX_FLOOR, 100);
    if (h.health > h.health_max) h.health = h.health_max;
  }
}


// Enters below 20 happiness, exits above 40; paid therapy gives +5, unpaid gives -5

void event_depression(Human& h, int year, int month) {
  if (!h.alive) return;

  if (!h.depressed && h.happiness < DEPRESSION_ENTER_HAPPINESS) {
    h.depressed = true;
    h.depressed_months = 0;
    event_log(h, year, month, "ДЕПРЕССИЯ началась");
  }
  if (!h.depressed) return;

  h.depressed_months++;
  h.cash -= THERAPY_MONTHLY_COST;
  h.total_expense += THERAPY_MONTHLY_COST;
  h.total_therapy_spent += THERAPY_MONTHLY_COST;

  if (h.cash >= 0) {
    human_change_happiness(h, +5);
  } else {
    human_change_happiness(h, -5);
  }

  if (h.happiness > DEPRESSION_EXIT_HAPPINESS) {
    h.depressed = false;
    event_log(h, year, month, "вышел из депрессии после терапии");
  }
}

void event_appliance_break(Human& h, int year, int month) {
  if (!h.alive || !random_chance(APPLIANCE_BREAK_CHANCE)) return;

  const RUB cost = random_money(APPLIANCE_MIN, APPLIANCE_MAX);
  h.cash -= cost;
  h.total_expense += cost;
  human_change_happiness(h, -3);
  event_log(h, year, month, "поломка бытовой техники: -" + money_format(cost) + " руб");
}

// Property and vehicle taxes in November

void event_annual_taxes(Human& h, int year, int month) {
  if (!h.alive || h.bankrupt || month != PROPERTY_TAX_MONTH) return;

  RUB total = 0;
  if (h.has_apartment) total += APARTMENT_TAX_YEARLY;
  if (h.car.has_car) total += VEHICLE_TAX_YEARLY;
  if (total <= 0) return;

  h.cash -= total;
  h.total_expense += total;
  event_log(h, year, month, "налог на имущество и транспорт: -" + money_format(total) + " руб");
}

// July vacation from cash or deposit; skipped if unaffordable

void event_vacation(Human& h, int year, int month) {
  if (!h.alive || h.bankrupt || month != VACATION_MONTH) return;
  if (!random_chance(VACATION_CHANCE)) return;

  if (h.cash < VACATION_COST) {
    human_ensure_cash(h, VACATION_COST);
  }
  if (h.cash < VACATION_COST) return;

  h.cash -= VACATION_COST;
  h.total_expense += VACATION_COST;
  human_change_happiness(h, +10);
  event_log(h, year, month, "отпуск: -" + money_format(VACATION_COST) + " руб (+10 счастья)");
}

void event_random_income(Human& h, int year, int month) {
  if (!h.alive) return;

  if (random_chance(GIFT_CHANCE)) {
    income_apply_gift(h, year, month);
  }
  if (random_chance(INHERITANCE_CHANCE)) {
    income_apply_inheritance(h, year, month);
  }
}

// Work -1, own apartment +3 / rent -1, bank loan -2, MFO -3

void event_life_drain(Human& h, int year, int month) {
  (void)year;
  (void)month;
  if (!h.alive || h.bankrupt) return;

  if (h.unemployed_months == 0) human_change_happiness(h, -1);
  human_change_happiness(h, h.has_apartment ? +3 : -1);

  if (h.bank != nullptr) {
    for (int i = 0; i < MAX_CREDITS; ++i) {
      if (h.loan_accs[i] >= 0 && bank_debt(*h.bank, h.loan_accs[i]) > 0) {
        human_change_happiness(h, -2);
        break;
      }
    }
  }
  if (h.mfo != nullptr) {
    for (int i = 0; i < MAX_CREDITS; ++i) {
      if (h.mfo_accs[i] >= 0 && bank_debt(*h.mfo, h.mfo_accs[i]) > 0) {
        human_change_happiness(h, -3);
        break;
      }
    }
  }
}

void event_recovery(Human& h, int year, int month) {
  (void)year;
  (void)month;
  if (!h.alive) return;

  if (h.health < h.health_max) human_change_health(h, +RECOVERY_STEP);
  if (h.happiness < 100) human_change_happiness(h, +RECOVERY_STEP);
}


void process_all_events(Human& h, int year, int month) {
  event_illness(h, year, month);
  event_depression(h, year, month);
  event_appliance_break(h, year, month);
  event_annual_taxes(h, year, month);
  event_vacation(h, year, month);
  event_random_income(h, year, month);
  event_life_drain(h, year, month);
  event_recovery(h, year, month);
}
