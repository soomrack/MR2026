#include <iostream>                                               // Library for console input and output
#include "Money.h"                                                // Money type and financial calculations
#include "Bank.h"                                                 // Structs and functions for banks and accounts
#include "Human.h"                                                // Struct and functions for human
#include "Credit.h"                                               // Credit scenarios: loans, mortgage, overdue, bankruptcy
#include "Income.h"                                               // Sources of human income and work rating
#include "Economy.h"                                              // RF 2026 social and inflation parameters
#include "Random.h"                                               // Random number generation functions

#ifdef _WIN32
#include <windows.h>                                              // Library for UTF-8 console code page on Windows
#endif


// Scenario 1: all income sources over 8 months, contractual salary kept during depression

void demo_income(Bank& bank, Bank& mfo) {
  std::cout << "\n--- Сценарий 1: источники дохода и рейтинг на работе ---\n";

  Human diana;                                                    //Creating human object Diana
  human_init(diana, "Diana", bank);                               //Initialization of human with starting values
  human_attach_accounts(diana,
                        bank_open_account(bank, AccountKind::Debit, "Diana", 0.0, 0, 2026, 9),
                        bank_open_account(bank, AccountKind::Deposit, "Diana", 9.6, 0, 2026, 9));
  human_attach_mfo(diana, mfo);

  diana.salary = 150000;                                          //Main job gross salary
  diana.rent = 35000;                                             //Monthly rent expenses
  income_set_second_job(diana, true, 40000);                      //Permanent second job 40 000 per month
  bank_deposit(bank, diana.deposit_acc, 500000);                  //Savings generating deposit interest

  int year = 2026;
  int month = 9;
  for (int step = 0; step < 8; ++step) {                          //Living from September 2026 to April 2027
    diana.depressed = (year == 2027 && month <= 3);               //Hard winter period: salary stays intact, work rating drops

    bank_accrue_monthly(bank);
    bank_accrue_monthly(mfo);
    human_live_month(diana, year, month);

    if (year == 2027 && month == 2) {                             //Medical expenses in February for social tax deduction
      diana.cash -= 40000;
      diana.total_expense += 40000;
      diana.total_medical_spent += 40000;
      diana.medical_spent_this_year += 40000;
      income_apply_gift(diana, year, month);                      //Cash gift from relatives

      std::printf("  [проверка] Депрессия: оклад по договору неизменен (%s руб), рейтинг на работе упал до %d\n",
                  money_format(diana.salary).c_str(), diana.work_rating);
    }
    if (++month == 13) { year++; month = 1; }
  }
  human_print(diana);
}

// Scenario 2: expensive loans, missed payments, collectors, deposit seizure and refinancing

void demo_overdue_and_refinance(Bank& bank, Bank& mfo) {
  std::cout << "\n--- Сценарий 2: просрочка, взыскание и рефинансирование ---\n";

  Human alice;                                                    //Creating human object Alice
  human_init(alice, "Alice", bank);                               //Initialization of human with starting values
  human_attach_accounts(alice,
                        bank_open_account(bank, AccountKind::Debit, "Alice", 0.0, 0, 2026, 9),
                        bank_open_account(bank, AccountKind::Deposit, "Alice", 9.6, 0, 2026, 9));
  human_attach_mfo(alice, mfo);

  bank_deposit(bank, alice.deposit_acc, 80000);                   //Savings kept on deposit for rainy day
  alice.credit_score = 540;                                       //Average score gives expensive 35% consumer loan
  credit_take_consumer_loan(alice, 100000, 2026, 9);              //Taking consumer loan at 35%
  credit_take_mfo_loan(alice, 20000, 2026, 9);                    //Taking MFO microloan at 240%

  int year = 2026;
  int month = 9;
  for (int step = 0; step < 5; ++step) {                          //Five months of hardship trigger collectors and deposit seizure
    bank_accrue_monthly(bank);
    bank_accrue_monthly(mfo);
    alice.current_year = year;
    alice.current_month = month;
    alice.cash = 2000;
    credit_pay_loans(alice);
    credit_process_collection(alice, year, month);
    if (++month == 13) { year++; month = 1; }
  }

  alice.cash = 150000;                                            //Financial situation improves
  alice.credit_score = 720;                                       //Credit score recovers enough for refinancing
  credit_process_collection(alice, year, month);
  credit_try_refinance(alice, year, month);                       //Merging expensive loans into single 26% loan
  human_print(alice);
}

// Scenario 3: mortgage down payment from deposit, monthly payments, early repayment and sale

void demo_mortgage(Bank& bank, Bank& mfo) {
  std::cout << "\n--- Сценарий 3: ипотека, досрочное погашение и продажа ---\n";

  Human bob;                                                      //Creating human object Bob
  human_init(bob, "Bob", bank);                                   //Initialization of human with starting values
  human_attach_accounts(bob,
                        bank_open_account(bank, AccountKind::Debit, "Bob", 0.0, 0, 2026, 9),
                        bank_open_account(bank, AccountKind::Deposit, "Bob", 9.6, 0, 2026, 9));
  human_attach_mfo(bob, mfo);

  bob.salary = 200000;                                            //Higher salary allows 20-year mortgage
  bob.cash = 500000;
  bank_deposit(bank, bob.deposit_acc, 2000000);                   //Savings for down payment

  int year = 2026;
  int month = 9;
  if (credit_take_mortgage(bob, 8000000, year, month)) {          //Taking mortgage for 8 million apartment
    for (int step = 0; step < 6; ++step) {                        //Living six months and paying mortgage
      bank_accrue_monthly(bank);
      bank_accrue_monthly(mfo);
      human_live_month(bob, year, month);
      if (++month == 13) { year++; month = 1; }
    }
    bob.cash += 800000;                                           //Annual bonus received
    credit_try_early_mortgage(bob);                               //Part of bonus goes to early mortgage repayment
  }
  human_print(bob);

  credit_sell_apartment(bob, year, month);                        //Selling apartment at market price and closing mortgage
  human_print(bob);
}

// Scenario 4: family rent exceeds minimum wage and leads to court bankruptcy

void demo_bankruptcy(Bank& bank, Bank& mfo) {
  std::cout << "\n--- Сценарий 4: судебное банкротство ---\n";

  Human charlie;                                                  //Creating human object Charlie
  human_init(charlie, "Charlie", bank);                           //Initialization of human with starting values
  human_attach_accounts(charlie,
                        bank_open_account(bank, AccountKind::Debit, "Charlie", 0.0, 0, 2026, 9),
                        bank_open_account(bank, AccountKind::Deposit, "Charlie", 9.6, 0, 2026, 9));
  human_attach_mfo(charlie, mfo);

  charlie.cash = 0;
  charlie.salary = RF_MROT;                                       //Full-time salary cannot be below RF MROT (27 093 in 2026)
  charlie.rent = 40000;                                           //Family apartment rent exceeds net minimum wage
  charlie.credit_score = 450;                                     //Bank refuses credit, MFO limit is quickly exhausted

  int year = 2026;
  int month = 9;
  for (int step = 0; step < 16; ++step) {                         //Running deficit and court procedure to completion
    bank_accrue_monthly(bank);
    bank_accrue_monthly(mfo);
    human_live_month(charlie, year, month);
    if (++month == 13) { year++; month = 1; }
  }
  human_print(charlie);
}


int main() {
#ifdef _WIN32
  SetConsoleOutputCP(CP_UTF8);                                    //Enabling UTF-8 for Russian console output
#endif

  Bank alpha_bank;                                                //Creating main bank object
  Bank micro_bank;                                                //Creating MFO object
  bank_init(alpha_bank, "AlphaBank");                             //Initialization of main bank
  bank_init(micro_bank, "MicroFinance", true);                    //Initialization of MFO with debt cap

  random_seed(42);                                                //Fixed seed for reproducible demonstration
  credit_set_verbose(true);                                       //Enabling event log for demonstration

  demo_income(alpha_bank, micro_bank);
  demo_overdue_and_refinance(alpha_bank, micro_bank);
  demo_mortgage(alpha_bank, micro_bank);
  demo_bankruptcy(alpha_bank, micro_bank);

  bank_print(alpha_bank);                                         //Final report of main bank accounts
  bank_print(micro_bank);                                         //Final report of MFO accounts
  return 0;
}
