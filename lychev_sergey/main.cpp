// ============================================================
// Точка входа в программу. Разбирает аргументы и запускает
// либо один прогон, либо серию прогонов для статистики
// ============================================================

#ifdef _WIN32
#include <windows.h>
#endif

#include "simulation.h"

int main(int argc, char** argv)
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    // Читаем флаги: -v (verbose), -1 (single), -s (seed)
    Args args = parse_args(argc, argv);

    // Если передан флаг -1 — запускаем один прогон с логом
    if (args.single) {
        return run_single(args.base_seed);
    }

    // Иначе запускаем бенчмарк на 1000 прогонов
    return run_benchmark(args.base_seed, args.verbose);
}
