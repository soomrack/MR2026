#include "Car.h"                                                  // Car expenses and breakdowns
#include "Human.h"                                                // Human state
#include "Credit.h"                                               // Verbose flag
#include "Random.h"                                               // Random helpers

#include <cstdio>                                                 // printf


namespace {

void car_log(const Human& h, int year, int month, const std::string& msg) {
  if (!credit_is_verbose()) return;
  std::printf("[%04d-%02d] %-5s %s\n", year, month, h.name.c_str(), msg.c_str());
}

void inflate_car_prices(Car& c) {
  c.fuel_cost = money_inflate(c.fuel_cost, c.infl_year, 1);
  c.taxi_cost = money_inflate(c.taxi_cost, c.infl_year, 1);
  c.insurance_yearly = money_inflate(c.insurance_yearly, c.infl_year, 1);
  c.repair_min = money_inflate(c.repair_min, c.infl_year, 1);
  c.repair_max = money_inflate(c.repair_max, c.infl_year, 1);
  c.new_car_price = money_inflate(c.new_car_price, c.infl_year, 1);
}

// Resale value if the car were in working condition

RUB car_healthy_value(const Car& c) {
  const double age_years = static_cast<double>(c.age_months) / 12.0;
  double factor = 1.0 - age_years * CAR_DEPRECIATION_YEAR;
  if (factor < CAR_MIN_VALUE_SHARE) factor = CAR_MIN_VALUE_SHARE;
  return money_round(static_cast<double>(c.new_car_price) * factor);
}

} // namespace


void car_init(Car& c) {
  c = Car{};
  c.has_car = true;
  c.age_months = random_range(12, 60);
}

RUB car_market_value(const Car& c) {
  if (!c.has_car) return 0;
  if (c.broken) return money_round(static_cast<double>(c.new_car_price) * CAR_BROKEN_VALUE_SHARE);
  return car_healthy_value(c);
}

void car_spend(Human& h, RUB amount) {
  if (amount <= 0) return;
  h.cash -= amount;
  h.total_expense += amount;
  h.car.total_spent += amount;
}


// Broken car: pay taxi, then try to repair, replace or sell for parts.
// Working car: pay fuel, roll traffic fine, accident or breakdown.

void car_monthly(Human& h, int year, int month) {
  Car& c = h.car;
  if (!c.has_car) return;

  c.age_months++;
  inflate_car_prices(c);

  if (month == CAR_INSURANCE_MONTH) {
    car_spend(h, c.insurance_yearly);
    car_log(h, year, month, "ОСАГО/КАСКО: -" + money_format(c.insurance_yearly) + " руб");
  }

  if (c.broken) {
    car_spend(h, c.taxi_cost);
    if (h.cash < c.repair_cost) {                                 // take repair money from savings if needed
      human_ensure_cash(h, c.repair_cost);
    }

    if (h.cash >= c.repair_cost) {
      const RUB bill = c.repair_cost;
      car_spend(h, bill);
      c.broken = false;
      c.repair_cost = 0;
      c.repairs_total++;
      car_log(h, year, month, "ремонт машины: -" + money_format(bill) + " руб");
    } else if (c.age_months >= CAR_MAX_AGE_MONTHS && h.cash >= c.new_car_price) {
      const RUB price = c.new_car_price;
      car_spend(h, price);
      c.age_months = 0;
      c.broken = false;
      c.repair_cost = 0;
      car_log(h, year, month, "покупка новой машины: -" + money_format(price) + " руб");
    } else if (c.age_months >= CAR_TOTAL_LOSS_AGE_MONTHS
               && c.repair_cost > money_round(static_cast<double>(car_healthy_value(c)) * CAR_OVERPRICED_REPAIR_SHARE)) {
      const RUB salvage = car_market_value(c);
      h.cash += salvage;
      c.has_car = false;
      c.broken = false;
      c.repair_cost = 0;
      car_log(h, year, month, "ремонт нерентабелен: машина продана на запчасти за +" + money_format(salvage) + " руб");
    }
    return;
  }

  car_spend(h, c.fuel_cost);

  if (random_chance(TRAFFIC_FINE_CHANCE)) {
    const RUB fine = random_money(TRAFFIC_FINE_MIN, TRAFFIC_FINE_MAX);
    car_spend(h, fine);
    car_log(h, year, month, "штраф ГИБДД: -" + money_format(fine) + " руб");
  }

  if (random_chance(CAR_ACCIDENT_CHANCE)) {
    car_spend(h, ACCIDENT_DEDUCTIBLE);
    c.broken = true;
    c.repair_cost = random_money(c.repair_min, c.repair_max);
    car_log(h, year, month, "ДТП: франшиза -" + money_format(ACCIDENT_DEDUCTIBLE)
            + ", счёт за ремонт " + money_format(c.repair_cost));
  } else if (random_chance(c.break_chance)) {
    c.broken = true;
    c.repair_cost = random_money(c.repair_min, c.repair_max);
    car_log(h, year, month, "поломка машины: предстоит ремонт за " + money_format(c.repair_cost));
  }
}

void car_print(const Car& c) {
  if (!c.has_car) {
    std::printf("Машина:                 нет\n");
    return;
  }
  std::printf("Машина:                 %s, возраст %d мес, стоимость %s руб (потрачено всего %s)\n",
              c.broken ? "сломана" : "рабочая",
              c.age_months,
              money_format(car_market_value(c)).c_str(),
              money_format(c.total_spent).c_str());
}
