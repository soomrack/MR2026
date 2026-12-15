#include "Simulation.h"                                           // World setup, single run and A/B benchmark

#ifdef _WIN32
#include <windows.h>                                              // UTF-8 console on Windows
#endif


int main(int argc, char** argv) {
#ifdef _WIN32
  SetConsoleOutputCP(CP_UTF8);                                    // Russian text in Windows console
#endif

  Args args = parse_args(argc, argv);

  if (args.single) {
    return run_single(args.base_seed);
  }
  return run_benchmark(args.base_seed, args.verbose);
}
