#include "Random.h"                                               // Random number generation functions

#include <random>                                                 // Library for Mersenne Twister engine and distributions


namespace {

std::mt19937 rng(std::random_device{}());                         // Global generator seeded from hardware entropy by default

} // namespace


void random_seed(unsigned seed) {
  rng.seed(seed);
}

bool random_chance(double p) {
  if (p <= 0.0) return false;
  if (p >= 1.0) return true;

  std::bernoulli_distribution dist(p);
  return dist(rng);
}

int random_range(int lo, int hi) {
  if (lo >= hi) return lo;

  std::uniform_int_distribution<int> dist(lo, hi);
  return dist(rng);
}

RUB random_money(RUB lo, RUB hi) {
  if (lo >= hi) return lo;

  std::uniform_int_distribution<RUB> dist(lo, hi);
  return dist(rng);
}
