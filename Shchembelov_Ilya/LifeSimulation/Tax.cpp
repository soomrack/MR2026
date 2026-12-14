#include "Tax.h"                                                  // Tax calculation and deduction functions


// Progressive NDFL scale of RF:
// 13% up to 2.4M, 15% up to 5M, 18% up to 20M, 20% up to 50M, 22% above

RUB tax_ndfl_on_annual(RUB annual_income) {
  if (annual_income <= 0) return 0;

  double tax = 0.0;
  RUB prev = 0;

  const RUB thresholds[] = {NDFL_THRESHOLD_1, NDFL_THRESHOLD_2, NDFL_THRESHOLD_3, NDFL_THRESHOLD_4};
  const double rates[] = {NDFL_RATE_1, NDFL_RATE_2, NDFL_RATE_3, NDFL_RATE_4};

  for (int i = 0; i < 4 && annual_income > prev; ++i) {
    const RUB part = money_min(annual_income, thresholds[i]) - prev;
    tax += static_cast<double>(part) * rates[i];
    prev = thresholds[i];
  }
  if (annual_income > prev) {
    tax += static_cast<double>(annual_income - prev) * NDFL_RATE_5;
  }

  return money_round(tax);
}

// Withholding scenario:
// tax is computed as difference of cumulative annual tax before and after payment
// this automatically handles crossing progressive thresholds mid-year

RUB tax_withhold_ndfl(Human& h, RUB gross_payment) {
  if (gross_payment <= 0) return 0;

  const RUB tax_before = tax_ndfl_on_annual(h.work_income_this_year);
  h.work_income_this_year += gross_payment;
  const RUB tax_after = tax_ndfl_on_annual(h.work_income_this_year);

  const RUB ndfl = tax_after - tax_before;
  h.ndfl_paid_this_year += ndfl;
  h.ndfl_paid_total += ndfl;
  return ndfl;
}


// Tax deduction scenario:
// social deduction for medical treatment: 13% of yearly medical expenses up to 19 500
// property deduction for mortgage interest: 13% of yearly interest up to 390 000 lifetime
// total refund cannot exceed NDFL actually paid during the year

RUB tax_calculate_refund(const Human& h) {
  const RUB medical_refund = money_min(
      money_round(static_cast<double>(h.medical_spent_this_year) * TAX_REFUND_RATE),
      SOCIAL_REFUND_MAX);

  RUB mortgage_refund = 0;
  const RUB mortgage_room = MORTGAGE_REFUND_MAX - h.mortgage_refund_total;
  if (mortgage_room > 0) {
    mortgage_refund = money_min(
        money_round(static_cast<double>(h.mortgage_interest_this_year) * TAX_REFUND_RATE),
        mortgage_room);
  }

  const RUB total = medical_refund + mortgage_refund;
  return money_min(total, h.ndfl_paid_this_year);
}

// April refund scenario:
// mortgage deduction carries forward to future years while social deduction expires
// so when NDFL paid is insufficient, paid refund is attributed to mortgage first

RUB tax_apply_refund(Human& h, int year, int month) {
  (void)year;
  if (!h.alive || h.bankrupt || month != TAX_REFUND_MONTH) return 0;

  const RUB refund = tax_calculate_refund(h);
  if (refund > 0) {
    const RUB mortgage_room = MORTGAGE_REFUND_MAX - h.mortgage_refund_total;
    const RUB mortgage_eligible = mortgage_room > 0
        ? money_min(money_round(static_cast<double>(h.mortgage_interest_this_year) * TAX_REFUND_RATE), mortgage_room)
        : 0;

    h.cash += refund;
    h.total_income += refund;
    h.total_tax_refund += refund;
    h.mortgage_refund_total += money_min(refund, mortgage_eligible);
  }

  h.ndfl_paid_this_year = 0;                                      // Deductible accumulators reset after April tax return
  h.medical_spent_this_year = 0;
  h.mortgage_interest_this_year = 0;

  return refund;
}
