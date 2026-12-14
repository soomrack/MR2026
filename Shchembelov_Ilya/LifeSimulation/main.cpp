#include <iostream>                                               // Library for console input and output
#include "Money.h"                                                // Money type and financial calculations
#include "Bank.h"                                                 // Structs and functions for banks and accounts


// Temporary check of the financial module before connecting Human and Simulation

int main() {
  Bank alpha_bank;                                                //Creating main bank object
  Bank micro_bank;                                                //Creating MFO object
  bank_init(alpha_bank, "AlphaBank");                             //Initialization of main bank
  bank_init(micro_bank, "MicroFinance", true);                    //Initialization of MFO with debt cap

  int alice_debit = bank_open_account(alpha_bank, AccountKind::Debit, "Alice", 0.0, 0, 2026, 9);   //Opening debit account for salary
  int alice_deposit = bank_open_account(alpha_bank, AccountKind::Deposit, "Alice", 9.6, 0, 2026, 9);   //Opening savings account
  int alice_loan = bank_open_account(alpha_bank, AccountKind::Loan, "Alice", 26.0, 300000, 2026, 9);   //Opening consumer loan account

  bank_deposit(alpha_bank, alice_debit, 100000);                  //Receiving monthly salary
  bank_transfer(alpha_bank, alice_debit, alice_deposit, 60000);   //Moving savings to deposit
  bank_withdraw(alpha_bank, alice_loan, 50000);                   //Taking consumer loan within limit

  for (int month = 0; month < 3; month++) {
    bank_accrue_monthly(alpha_bank);                              //Accrual of deposit and loan interest
    const Account* loan = bank_get(alpha_bank, alice_loan);
    if (loan != nullptr) {
      RUB payment = money_min(loan->monthly_payment, loan->balance);
      bank_transfer(alpha_bank, alice_debit, alice_loan, payment);   //Monthly annuity loan payment
    }
  }

  bank_print(alpha_bank);                                         //Output of bank accounts and interest report

  RUB real_value = money_deflate(1000000, 6.0, 120);              //Purchasing power of million rubles in 10 years
  std::cout << "Покупательная способность 1 000 000 руб через 10 лет при инфляции 6%: "
            << money_format(real_value) << " руб" << std::endl;

  return 0;
}
