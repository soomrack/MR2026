#include "Money.h"                                                // Money type and financial calculations

#include <cmath>                                                  // Library for power, rounding and finite checks
#include <cstddef>                                                // Library for size_t type
#include <limits>                                                 // Library for numeric limits of RUB


// Rate conversion:
// annual percent rate is compounded monthly as (1 + r)^12 = 1 + R

double money_monthly_rate(double rate_year_percent) {
  if (rate_year_percent <= -100.0) {                              // Rate of -100% and below has no meaningful monthly root
    return 0.0;
  }
  const double r = rate_year_percent / 100.0;
  return std::pow(1.0 + r, 1.0 / 12.0) - 1.0;
}

double money_yearly_rate(double rate_month) {
  if (rate_month <= -1.0) {                                       // Monthly rate of -100% and below cannot be annualized
    return -100.0;
  }
  return (std::pow(1.0 + rate_month, 12.0) - 1.0) * 100.0;
}


// Rounding and safe conversion:
// llround has undefined behaviour on overflow, so clamp to RUB limits first

RUB money_round(double value) {
  if (!std::isfinite(value)) {
    return value > 0.0 ? std::numeric_limits<RUB>::max() : std::numeric_limits<RUB>::min();
  }
  if (value >= static_cast<double>(std::numeric_limits<RUB>::max())) {
    return std::numeric_limits<RUB>::max();
  }
  if (value <= static_cast<double>(std::numeric_limits<RUB>::min())) {
    return std::numeric_limits<RUB>::min();
  }
  return static_cast<RUB>(std::llround(value));
}


// Annuity payment scenario:
// payment = body * r * (1 + r)^n / ((1 + r)^n - 1)
// without interest the body is simply divided by the number of months

RUB money_annuity(RUB body, double rate_year_percent, int months) {
  if (body <= 0 || months <= 0) {
    return 0;
  }

  const double r = money_monthly_rate(rate_year_percent);
  if (r <= 0.0) {
    const double per_month = static_cast<double>(body) / static_cast<double>(months);
    return money_round(std::ceil(per_month));
  }

  const double pow_rn = std::pow(1.0 + r, static_cast<double>(months));
  if (!std::isfinite(pow_rn) || pow_rn <= 1.0) {                  // Guard against astronomical rates overflowing pow
    return body;
  }

  const double coef = (r * pow_rn) / (pow_rn - 1.0);
  const double raw_payment = static_cast<double>(body) * coef;
  return money_round(std::ceil(raw_payment));                     // Round up so the last payment closes the remaining debt
}


// Interest for one month on the given balance

RUB money_accrue(RUB amount, double monthly_rate) {
  if (amount == 0 || monthly_rate == 0.0) {
    return 0;
  }
  return money_round(static_cast<double>(amount) * monthly_rate);
}


// Purchasing power and inflation:
// inflate tells how much money is needed later to buy the same goods
// deflate tells what a future amount is worth in today money

RUB money_inflate(RUB amount, double infl_year_percent, int months) {
  if (amount == 0 || months <= 0) {
    return amount;
  }
  const double monthly_rate = money_monthly_rate(infl_year_percent);
  const double factor = std::pow(1.0 + monthly_rate, static_cast<double>(months));
  return money_round(static_cast<double>(amount) * factor);
}

RUB money_deflate(RUB amount, double infl_year_percent, int months) {
  if (amount == 0 || months <= 0) {
    return amount;
  }
  const double monthly_rate = money_monthly_rate(infl_year_percent);
  const double factor = std::pow(1.0 + monthly_rate, static_cast<double>(months));
  if (factor <= 0.0) {
    return amount;
  }
  return money_round(static_cast<double>(amount) / factor);
}


// Basic money comparisons

RUB money_min(RUB a, RUB b) {
  return a < b ? a : b;
}

RUB money_max(RUB a, RUB b) {
  return a > b ? a : b;
}

RUB money_clamp(RUB value, RUB low, RUB high) {
  if (value < low) return low;
  if (value > high) return high;
  return value;
}

bool money_can_afford(RUB cash, RUB price) {
  return price >= 0 && cash >= price;
}


// Formatting scenario:
// 1234567 becomes "1 234 567", negative values keep the leading minus

std::string money_format(RUB amount) {
  bool negative = amount < 0;
  unsigned long long magnitude = 0;
  if (negative) {                                                 // Avoid overflow when negating the minimum RUB value
    magnitude = static_cast<unsigned long long>(-(amount + 1)) + 1ULL;
  } else {
    magnitude = static_cast<unsigned long long>(amount);
  }

  std::string digits = std::to_string(magnitude);
  std::string result;
  int count = 0;
  for (int i = static_cast<int>(digits.size()) - 1; i >= 0; --i) {
    if (count == 3) {
      result.insert(result.begin(), ' ');
      count = 0;
    }
    result.insert(result.begin(), digits[static_cast<size_t>(i)]);
    count++;
  }

  if (negative) {
    result.insert(result.begin(), '-');
  }
  return result;
}
