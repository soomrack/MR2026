#include <iostream>                                               // Library for console input and output
#include "Human.h"                                                // Class for human


int main() {
  Human alice("Alice");                                           //Creating human object Alice

  const uint16_t SIMULATION_MONTHS = 120;                         // Duration of the simulation in months equals 10 years mortgage term

  for (uint16_t month = 0; month < SIMULATION_MONTHS; month++) {
    alice.live_month();                                           //Simulation of one month of life
  }

  std::cout << "Money after simulation: ";                        //Output of the simulation result
  std::cout << alice.get_money() << std::endl;

  return 0;
}
