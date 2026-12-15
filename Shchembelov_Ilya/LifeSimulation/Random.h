#pragma once

#include "Money.h"                                                // Money helpers

void random_seed(unsigned seed);                                  // Set seed for reproducible runs
bool random_chance(double p);                                     // True with probability p (0..1)
int random_range(int lo, int hi);                                 // Random int in [lo, hi]
RUB random_money(RUB lo, RUB hi);                                 // Random amount in [lo, hi]
