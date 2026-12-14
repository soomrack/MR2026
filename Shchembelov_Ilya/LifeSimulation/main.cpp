#include <iostream>                                               // Library for console input and output
#include "Human.h"                                                // Struct and functions for human


int main() {
  Human alice;                                                    //Creating human object Alice
  human_init(alice, "Alice");                                     //Initialization of human with starting values

  const int SIMULATION_MONTHS = 360;                              // Duration of the simulation in months equals 30 years

  for (int month = 0; month < SIMULATION_MONTHS; month++) {
    human_live_month(alice);                                      //Simulation of one month of life
  }

  human_print(alice);                                             //Output of the simulation result

  return 0;
}
