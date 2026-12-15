#include "Simulation.h"                                           // World, monthly step and A/B benchmark
#include "Credit.h"                                               // Mortgage, loans, apartment prices
#include "Income.h"                                               // Happiness helper
#include "Events.h"                                               // Health field used in stats
#include "Random.h"                                               // Seed control

#include <chrono>                                                 // Benchmark timing
#include <cstdio>                                                 // printf
#include <cstdlib>                                                // atoi
#include <cstring>                                                // strcmp
#include <ctime>                                                  // Default seed from current time


namespace {

void sim_log(const Human& h, int year, int month, const std::string& msg) {
  if (!credit_is_verbose()) return;
  std::printf("[%04d-%02d] %-5s %s\n", year, month, h.name.c_str(), msg.c_str());
}

void advance_date(int& year, int& month) {
  month++;
  if (month == 13) {
    year++;
    month = 1;
  }
}

RUB deposit_of(const World& w, const Human& h) {
  return bank_balance(w.alpha_bank, h.deposit_acc);
}

// Compact one-line state printed every month in -1 mode

void print_month_brief(int year, int month, const World& w) {
  std::printf("  [%04d-%02d] Alice: кэш %10s, вклад %10s, ипотека %10s | Bob: кэш %10s, вклад %10s\n",
              year, month,
              money_format(w.alice.cash).c_str(),
              money_format(deposit_of(w, w.alice)).c_str(),
              money_format(w.alice.mortgage_debt).c_str(),
              money_format(w.bob.cash).c_str(),
              money_format(deposit_of(w, w.bob)).c_str());
}

// Wider summary printed every December in -1 mode

void print_year_brief(int year, const World& w) {
  std::printf("  === Конец %d года ===\n", year);
  std::printf("    Alice: здоровье %d, счастье %d, рейтинг работы %d, кредитный рейтинг %d, квартира: %s\n",
              w.alice.health, w.alice.happiness, w.alice.work_rating, w.alice.credit_score,
              w.alice.has_apartment ? "да" : "нет");
  std::printf("    Bob:   здоровье %d, счастье %d, рейтинг работы %d, кредитный рейтинг %d, квартира: %s\n",
              w.bob.health, w.bob.happiness, w.bob.work_rating, w.bob.credit_score,
              w.bob.has_apartment ? "да" : "нет");
}

} // namespace


Args parse_args(int argc, char** argv) {
  Args a;
  a.base_seed = static_cast<unsigned>(std::time(nullptr));

  for (int i = 1; i < argc; ++i) {
    if (std::strcmp(argv[i], "-v") == 0) {
      a.verbose = true;
    } else if (std::strcmp(argv[i], "-1") == 0) {
      a.single = true;
    } else if (std::strcmp(argv[i], "-s") == 0 && i + 1 < argc) {
      a.base_seed = static_cast<unsigned>(std::atoi(argv[++i]));
    } else {
      std::printf("Неизвестный аргумент: %s (доступны: -v, -1, -s <seed>)\n", argv[i]);
    }
  }
  return a;
}


// World setup: both start with the same salary, rent and accounts

void world_init(World& w) {
  bank_init(w.alpha_bank, "AlphaBank");
  bank_init(w.micro_bank, "MicroFinance", true);

  human_init(w.alice, "Alice", w.alpha_bank);
  human_init(w.bob, "Bob", w.alpha_bank);

  human_attach_accounts(w.alice,
                        bank_open_account(w.alpha_bank, AccountKind::Debit, "Alice", 0.0, 0, START_YEAR, START_MONTH),
                        bank_open_account(w.alpha_bank, AccountKind::Deposit, "Alice", DEPOSIT_RATE_YEAR, 0, START_YEAR, START_MONTH));
  human_attach_mfo(w.alice, w.micro_bank);

  human_attach_accounts(w.bob,
                        bank_open_account(w.alpha_bank, AccountKind::Debit, "Bob", 0.0, 0, START_YEAR, START_MONTH),
                        bank_open_account(w.alpha_bank, AccountKind::Deposit, "Bob", DEPOSIT_RATE_YEAR, 0, START_YEAR, START_MONTH));
  human_attach_mfo(w.bob, w.micro_bank);

  w.alice.wants_mortgage = true;                                  // Alice takes a mortgage as soon as she has 25% down payment
  w.bob.wants_mortgage = false;                                   // Bob saves on deposit and buys for cash

  w.alice.rent = 30000;
  w.bob.rent = 30000;
}


// Monthly step for the whole world:
// 1. Banks accrue interest on deposits and loans
// 2. Alice checks if she can take a mortgage (before living the month, so rent stops now)
// 3. Alice and Bob live through the month
// 4. Bob checks if his deposit covers the full apartment price

void world_step_month(World& w, int year, int month) {
  w.alice.current_year = year;
  w.alice.current_month = month;
  w.bob.current_year = year;
  w.bob.current_month = month;

  bank_accrue_monthly(w.alpha_bank);
  bank_accrue_monthly(w.micro_bank);

  // Alice: mortgage branch
  if (w.alice.alive && w.alice.wants_mortgage && !w.alice.has_apartment && !w.alice.bankrupt) {
    const RUB price = credit_apartment_price(w.alice, year, month);
    const RUB down = money_round(static_cast<double>(price) * MORTGAGE_DOWN_PERCENT / 100.0);
    const bool has_down = (w.alice.cash + deposit_of(w, w.alice)) >= down;

    if (has_down) {
      sim_log(w.alice, year, month, "набран первый взнос (" + money_format(down) + "), подаёт заявку на ипотеку");
      credit_take_mortgage(w.alice, price, year, month);          // prints approval or exact rejection reason
    }
  }

  human_live_month(w.alice, year, month);
  human_live_month(w.bob, year, month);

  // Bob: cash purchase branch after living the month
  if (w.bob.alive && !w.bob.wants_mortgage && !w.bob.has_apartment && !w.bob.bankrupt) {
    const RUB price = credit_apartment_price(w.bob, year, month);
    if (deposit_of(w, w.bob) >= price) {
      if (bank_withdraw(w.alpha_bank, w.bob.deposit_acc, price)) {
        w.bob.has_apartment = true;
        w.bob.apartment_price = price;
        w.bob.rent = 0;
        human_change_happiness(w.bob, +15);
        sim_log(w.bob, year, month, "купил квартиру за наличные: -" + money_format(price) + " руб");
      }
    }
  }
}


// One full 30-year run

RunResult run_one_simulation(unsigned seed, World& w, bool print_months) {
  random_seed(seed);
  credit_set_verbose(print_months);
  world_init(w);

  RunResult r;
  int year = START_YEAR;
  int month = START_MONTH;

  for (int step = 0; step < SIMULATION_MONTHS; ++step) {
    const bool alice_had_home = w.alice.has_apartment;
    const bool bob_had_home = w.bob.has_apartment;

    world_step_month(w, year, month);

    // Record the year each person got their apartment
    if (!alice_had_home && w.alice.has_apartment) {
      r.alice_home_year = year;
      sim_log(w.alice, year, month, "получила квартиру (год " + std::to_string(year) + ")");
    }
    if (!bob_had_home && w.bob.has_apartment) {
      r.bob_home_year = year;
      sim_log(w.bob, year, month, "получил квартиру (год " + std::to_string(year) + ")");
    }

    if (print_months) {
      print_month_brief(year, month, w);
      if (month == 12) print_year_brief(year, w);
    }
    advance_date(year, month);
  }

  w.alice.current_year = year;
  w.alice.current_month = month;
  w.bob.current_year = year;
  w.bob.current_month = month;

  r.alice_net = human_net_worth(w.alice);
  r.bob_net = human_net_worth(w.bob);
  r.alice_liquid = human_liquid_capital(w.alice);
  r.bob_liquid = human_liquid_capital(w.bob);
  r.alice_mortgage_paid = w.alice.has_apartment && !w.alice.has_mortgage && !w.alice.bankrupt;
  return r;
}


// Accumulate one run into benchmark totals

void accumulate(const World& w, const RunResult& r, Stats& s) {
  s.alice_net += static_cast<double>(r.alice_net);
  s.bob_net += static_cast<double>(r.bob_net);
  s.alice_liquid += static_cast<double>(r.alice_liquid);
  s.bob_liquid += static_cast<double>(r.bob_liquid);

  s.alice_income += static_cast<double>(w.alice.total_income);
  s.bob_income += static_cast<double>(w.bob.total_income);
  s.alice_expense += static_cast<double>(w.alice.total_expense);
  s.bob_expense += static_cast<double>(w.bob.total_expense);

  s.alice_mortgage_interest += static_cast<double>(w.alice.total_mortgage_interest);
  s.alice_medical += static_cast<double>(w.alice.total_medical_spent + w.alice.total_therapy_spent);
  s.bob_medical += static_cast<double>(w.bob.total_medical_spent + w.bob.total_therapy_spent);

  s.alice_happiness += w.alice.happiness;
  s.bob_happiness += w.bob.happiness;
  s.alice_health += w.alice.health;
  s.bob_health += w.bob.health;
  s.alice_score += w.alice.credit_score;
  s.bob_score += w.bob.credit_score;
  s.alice_side_jobs += w.alice.side_jobs_total;
  s.bob_side_jobs += w.bob.side_jobs_total;

  if (w.alice.has_apartment) {
    s.alice_homes++;
    s.alice_home_year += r.alice_home_year;
  }
  if (w.bob.has_apartment) {
    s.bob_homes++;
    s.bob_home_year += r.bob_home_year;
  }
  if (r.alice_mortgage_paid) s.alice_mortgage_paid++;

  if (r.alice_net > r.bob_net) s.alice_wins++;
  else if (r.bob_net > r.alice_net) s.bob_wins++;
  else s.draws++;

  if (w.alice.bankrupt) s.alice_bankrupt++;
  if (w.bob.bankrupt) s.bob_bankrupt++;
  if (w.alice.depressed) s.alice_depressed++;
  if (w.bob.depressed) s.bob_depressed++;
  if (!w.alice.alive) s.alice_died++;
  if (!w.bob.alive) s.bob_died++;
}


// Final comparison table and explicit conclusion

void print_stats(const Stats& s, int runs) {
  const double n = static_cast<double>(runs);

  std::printf("\n==============================================================\n");
  std::printf("  ИТОГИ A/B ТЕСТА: %d прогонов по %d лет\n", runs, SIMULATION_YEARS);
  std::printf("  Alice — ипотека | Bob — накопления на вкладе\n");
  std::printf("==============================================================\n");
  std::printf("  Показатель (среднее)          Alice           Bob\n");
  std::printf("  Чистый капитал:          %14.0f  %14.0f\n", s.alice_net / n, s.bob_net / n);
  std::printf("  Ликвидный капитал:       %14.0f  %14.0f\n", s.alice_liquid / n, s.bob_liquid / n);
  std::printf("  Недвижимость в капитале: %14.0f  %14.0f\n",
              (s.alice_net - s.alice_liquid) / n, (s.bob_net - s.bob_liquid) / n);
  std::printf("  Доходы за 30 лет:        %14.0f  %14.0f\n", s.alice_income / n, s.bob_income / n);
  std::printf("  Расходы за 30 лет:       %14.0f  %14.0f\n", s.alice_expense / n, s.bob_expense / n);
  std::printf("  Проценты по ипотеке:     %14.0f  %14.0f\n", s.alice_mortgage_interest / n, 0.0);
  std::printf("  Медицина и терапия:      %14.0f  %14.0f\n", s.alice_medical / n, s.bob_medical / n);
  std::printf("  Счастье в конце:         %14.1f  %14.1f\n", s.alice_happiness / n, s.bob_happiness / n);
  std::printf("  Здоровье в конце:        %14.1f  %14.1f\n", s.alice_health / n, s.bob_health / n);
  std::printf("  Кредитный рейтинг:       %14.1f  %14.1f\n", s.alice_score / n, s.bob_score / n);
  std::printf("  Подработок за жизнь:     %14.1f  %14.1f\n", s.alice_side_jobs / n, s.bob_side_jobs / n);
  std::printf("--------------------------------------------------------------\n");
  std::printf("  Купили квартиру:         %10d/%d     %10d/%d\n", s.alice_homes, runs, s.bob_homes, runs);
  if (s.alice_homes > 0 && s.bob_homes > 0) {
    std::printf("  Средний год покупки:     %14.1f  %14.1f\n",
                s.alice_home_year / s.alice_homes, s.bob_home_year / s.bob_homes);
  }
  std::printf("  Погасили ипотеку:        %10d/%d     %10d/%d\n", s.alice_mortgage_paid, runs, 0, runs);
  std::printf("  Побед по капиталу:       %10d        %10d (ничьих: %d)\n", s.alice_wins, s.bob_wins, s.draws);
  std::printf("  Банкротств:              %10d        %10d\n", s.alice_bankrupt, s.bob_bankrupt);
  std::printf("  Депрессий в конце:       %10d        %10d\n", s.alice_depressed, s.bob_depressed);
  std::printf("  Умерло:                  %10d        %10d\n", s.alice_died, s.bob_died);
  std::printf("==============================================================\n");

  const double diff_pct = s.bob_net > 0.0 ? (s.alice_net - s.bob_net) / s.bob_net * 100.0 : 0.0;
  std::printf("ВЫВОД 1 (что выгоднее): ");
  if (s.alice_wins > s.bob_wins && s.alice_net > s.bob_net) {
    std::printf("ипотека выгоднее накоплений: капитал Алисы в среднем на %.1f%% выше,\n", diff_pct);
    std::printf("  она выигрывает %d из %d прогонов (экономия на аренде + рост цены квартиры перекрывают переплату по процентам).\n",
                s.alice_wins, runs);
  } else if (s.bob_wins > s.alice_wins && s.bob_net > s.alice_net) {
    std::printf("накопления выгоднее ипотеки: капитал Боба в среднем на %.1f%% выше,\n", -diff_pct);
    std::printf("  он выигрывает %d из %d прогонов (проценты по вкладу и отсутствие переплаты банку перевешивают).\n",
                s.bob_wins, runs);
  } else {
    std::printf("стратегии близки по результату (победы %d:%d, ничьих %d).\n", s.alice_wins, s.bob_wins, s.draws);
  }

  auto print_quality = [](const char* who, double happy, int bankrupts, int total, bool indent) {
    std::printf("%s%s: счастье %.1f/100, банкротств %d из %d -> ",
                indent ? "  " : "", who, happy, bankrupts, total);
    if (happy >= 70.0 && bankrupts <= total / 10) {
      std::printf("хорошая и устойчивая модель жизни.\n");
    } else if (happy >= 70.0) {
      std::printf("в целом счастливая, но с заметным риском долговой ямы.\n");
    } else {
      std::printf("тяжёлая модель жизни.\n");
    }
  };

  std::printf("ВЫВОД 2 (качество жизни):\n");
  print_quality("Alice", s.alice_happiness / n, s.alice_bankrupt, runs, false);
  print_quality("Bob", s.bob_happiness / n, s.bob_bankrupt, runs, true);
  std::printf("==============================================================\n");
}


// Single run with full event log and monthly trace

int run_single(unsigned seed) {
  std::printf("Один прогон на %d месяцев, seed=%u (полный лог событий)\n", SIMULATION_MONTHS, seed);

  World w;
  RunResult r = run_one_simulation(seed, w, true);

  human_print(w.alice);
  human_print(w.bob);
  bank_print(w.alpha_bank);
  bank_print(w.micro_bank);

  std::printf("\nИТОГ ПРОГОНА: капитал Alice = %s руб, капитал Bob = %s руб -> %s\n",
              money_format(r.alice_net).c_str(),
              money_format(r.bob_net).c_str(),
              r.alice_net > r.bob_net ? "выиграла Alice (ипотека)"
              : r.bob_net > r.alice_net ? "выиграл Bob (накопления)" : "ничья");
  return 0;
}


// Benchmark with live progress every 10 runs

int run_benchmark(unsigned base_seed, bool verbose) {
  std::printf("A/B тест: %d прогонов по %d лет (seed=%u)\n", BENCHMARK_RUNS, SIMULATION_YEARS, base_seed);
  std::printf("Alice копит на первый взнос и берёт ипотеку, Bob копит на покупку за наличные.\n\n");

  credit_set_verbose(false);
  Stats stats;
  const auto t0 = std::chrono::steady_clock::now();

  for (int run = 1; run <= BENCHMARK_RUNS; ++run) {
    World w;
    RunResult r = run_one_simulation(base_seed + static_cast<unsigned>(run - 1), w, false);
    accumulate(w, r, stats);

    if (run == 1 || run % 10 == 0) {
      const double sec = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
      std::printf("  Прогон %3d/%d | ср. капитал: Alice %14s | Bob %14s | победы %d:%d | банкротств %d:%d | %.2f сек\n",
                  run, BENCHMARK_RUNS,
                  money_format(static_cast<RUB>(stats.alice_net / run)).c_str(),
                  money_format(static_cast<RUB>(stats.bob_net / run)).c_str(),
                  stats.alice_wins, stats.bob_wins,
                  stats.alice_bankrupt, stats.bob_bankrupt,
                  sec);
    }
  }

  print_stats(stats, BENCHMARK_RUNS);

  if (verbose) {
    std::printf("\n=== Подробный лог прогона seed=%u (флаг -v) ===\n", base_seed);
    World w;
    run_one_simulation(base_seed, w, true);
  }
  return 0;
}
