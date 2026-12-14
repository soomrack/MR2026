#pragma once

#include "Money.h"                                                // Money type and financial calculations

void random_seed(unsigned seed);                                  // Function seeds random number generator for reproducible runs
bool random_chance(double p);                                     // Function returns true with probability p in range 0..1
int random_range(int lo, int hi);                                 // Function returns random integer in inclusive range lo..hi
RUB random_money(RUB lo, RUB hi);                                 // Function returns random money amount in inclusive range lo..hi
