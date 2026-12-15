#pragma once

#include <string>                                                 // Strings
#include "Bank.h"                                                 // Bank accounts
#include "Human.h"                                                // Human state

constexpr int SIMULATION_YEARS = 30;                              // Simulation length in years
constexpr int SIMULATION_MONTHS = SIMULATION_YEARS * 12;          // 360 monthly steps
constexpr int BENCHMARK_RUNS = 100;                               // Number of A/B runs
constexpr int START_YEAR = 2026;                                  // First year
constexpr int START_MONTH = 9;                                    // First month (September)
constexpr double DEPOSIT_RATE_YEAR = 9.6;                         // Savings account rate

struct Args {                                                     // Command line options
  bool verbose = false;                                           // -v: print event log after benchmark
  bool single = false;                                            // -1: single run with month-by-month trace
  unsigned base_seed = 0;                                         // -s: base random seed
};

struct World {                                                    // Shared banks and both people
  Bank alpha_bank;                                                // Main bank
  Bank micro_bank;                                                // MFO
  Human alice;                                                    // Mortgage strategy
  Human bob;                                                      // Savings strategy
};

struct RunResult {                                                // Result of one 30-year run
  RUB alice_net = 0;                                              // Alice final net worth
  RUB bob_net = 0;                                                // Bob final net worth
  RUB alice_liquid = 0;                                           // Alice final liquid capital
  RUB bob_liquid = 0;                                             // Bob final liquid capital
  int alice_home_year = 0;                                        // Year Alice got apartment (0 if never)
  int bob_home_year = 0;                                          // Year Bob got apartment (0 if never)
  bool alice_mortgage_paid = false;                               // Alice paid off mortgage by the end
};

struct Stats {                                                    // Accumulated stats over all runs
  double alice_net = 0;                                           // Sum of Alice net worth
  double bob_net = 0;                                             // Sum of Bob net worth
  double alice_liquid = 0;                                        // Sum of Alice liquid capital
  double bob_liquid = 0;                                          // Sum of Bob liquid capital
  double alice_income = 0;                                        // Sum of Alice total income
  double bob_income = 0;                                          // Sum of Bob total income
  double alice_expense = 0;                                       // Sum of Alice total expenses
  double bob_expense = 0;                                         // Sum of Bob total expenses
  double alice_mortgage_interest = 0;                             // Sum of Alice mortgage interest
  double alice_medical = 0;                                       // Sum of Alice medical + therapy
  double bob_medical = 0;                                         // Sum of Bob medical + therapy
  double alice_happiness = 0;                                     // Sum of Alice final happiness
  double bob_happiness = 0;                                       // Sum of Bob final happiness
  double alice_health = 0;                                        // Sum of Alice final health
  double bob_health = 0;                                          // Sum of Bob final health
  double alice_score = 0;                                         // Sum of Alice final credit score
  double bob_score = 0;                                           // Sum of Bob final credit score
  double alice_side_jobs = 0;                                     // Sum of Alice side jobs count
  double bob_side_jobs = 0;                                       // Sum of Bob side jobs count
  double alice_home_year = 0;                                     // Sum of Alice apartment years
  double bob_home_year = 0;                                       // Sum of Bob apartment years
  int alice_homes = 0;                                            // Runs where Alice got apartment
  int bob_homes = 0;                                              // Runs where Bob got apartment
  int alice_mortgage_paid = 0;                                    // Runs where Alice paid off mortgage
  int alice_wins = 0;                                             // Runs where Alice had higher net worth
  int bob_wins = 0;                                               // Runs where Bob had higher net worth
  int draws = 0;                                                  // Runs with equal net worth
  int alice_bankrupt = 0;                                         // Alice bankruptcies
  int bob_bankrupt = 0;                                           // Bob bankruptcies
  int alice_depressed = 0;                                        // Runs ending with Alice depressed
  int bob_depressed = 0;                                          // Runs ending with Bob depressed
  int alice_died = 0;                                             // Runs where Alice died
  int bob_died = 0;                                               // Runs where Bob died
};

Args parse_args(int argc, char** argv);                           // Parse -v, -1, -s
void world_init(World& w);                                        // Create banks, accounts and people
void world_step_month(World& w, int year, int month);             // One month for the whole world
RunResult run_one_simulation(unsigned seed, World& w, bool print_months);   // Run 360 months
void accumulate(const World& w, const RunResult& r, Stats& s);    // Add run to stats
void print_stats(const Stats& s, int runs);                       // Print final table and conclusion
int run_single(unsigned seed);                                    // Single traced run
int run_benchmark(unsigned base_seed, bool verbose);              // A/B benchmark with live progress
