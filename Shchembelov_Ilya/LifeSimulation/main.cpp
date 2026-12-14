#include <iostream>                                               // Library for console input and output
#include "Money.h"                                                // Money type and financial calculations
#include "Bank.h"                                                 // Structs and functions for banks and accounts
#include "Human.h"                                                // Struct and functions for human
#include "Credit.h"                                               // Credit scenarios: loans, mortgage, overdue, bankruptcy

#ifdef _WIN32
#include <windows.h>                                              // Library for UTF-8 console code page on Windows
#endif


// Scenario 1: expensive loans, missed payments, collectors, deposit seizure and refinancing

void demo_overdue_and_refinance(Bank& bank, Bank& mfo) {
  std::cout << "\n--- Сценарий 1: просрочка, взыскание и рефинансирование ---\n";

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

// Scenario 2: mortgage down payment from deposit, monthly payments, early repayment and sale

void demo_mortgage(Bank& bank, Bank& mfo) {
  std::cout << "\n--- Сценарий 2: ипотека, досрочное погашение и продажа ---\n";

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

// Scenario 3: insolvency leads to six-month court bankruptcy and five-year credit ban

void demo_bankruptcy(Bank& bank, Bank& mfo) {
  std::cout << "\n--- Сценарий 3: судебное банкротство ---\n";

  Human charlie;                                                  //Creating human object Charlie
  human_init(charlie, "Charlie", bank);                           //Initialization of human with starting values
  human_attach_accounts(charlie,
                        bank_open_account(bank, AccountKind::Debit, "Charlie", 0.0, 0, 2026, 9),
                        bank_open_account(bank, AccountKind::Deposit, "Charlie", 9.6, 0, 2026, 9));
  human_attach_mfo(charlie, mfo);

  charlie.cash = 0;
  charlie.salary = 10000;                                         //Income no longer covers basic needs
  charlie.credit_score = 450;                                     //Bank refuses credit, MFO limit is quickly exhausted

  int year = 2026;
  int month = 9;
  for (int step = 0; step < 10; ++step) {                         //Running deficit and court procedure to completion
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

  credit_set_verbose(true);                                       //Enabling credit event log for demonstration

  demo_overdue_and_refinance(alpha_bank, micro_bank);
  demo_mortgage(alpha_bank, micro_bank);
  demo_bankruptcy(alpha_bank, micro_bank);

  bank_print(alpha_bank);                                         //Final report of main bank accounts
  bank_print(micro_bank);                                         //Final report of MFO accounts
  return 0;
}
