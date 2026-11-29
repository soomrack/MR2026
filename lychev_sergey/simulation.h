// ============================================================
// Управление симуляцией: структуры данных для мира, результатов
// и статистики, а также функции запуска
// ============================================================

#ifndef SIMULATION_H
#define SIMULATION_H

#include "bank.h"
#include "person.h"

// Аргументы командной строки для отладки
struct Args {
    bool     verbose   = false; // -v: печатать лог событий
    bool     single    = false; // -1: один прогон вместо 1000
    unsigned base_seed = 0;     // -s: начальное зерно для случайностей
};

// Разбирает аргументы командной строки.
Args parse_args(int argc, char** argv);

// Глобальный мир: банки и люди
struct World {
    Bank   alpha_bank; // Основной банк
    Bank   micro_bank; // Микрофинансовая организация (МФО)
    Person alice;      // Стратегия 1: ипотека
    Person bob;        // Стратегия 2: накопления
};

// Инициализирует мир: создаёт банки, открывает счета, задаёт начальные условия
void world_init(World& w);

// Результаты одного прогона (для сбора статистики)
struct RunResult {
    RUB a_net = 0;
    RUB b_net = 0;
    RUB a_liq = 0;
    RUB b_liq = 0;
    int a_side_jobs = 0;
    int b_side_jobs = 0;
};

// Проживание одного месяца для одного человека
// Вызывается внутри world_step_month
void person_live_month(Person& p, int year, int month);

// Шаг симуляции на один месяц для всего мира
void world_step_month(World& w, int year, int month);

// Запускает полную симуляцию с заданным зерном и возвращает результаты
RunResult run_one_simulation(unsigned seed, World& w);

// ============================================================
// Статистика по всем прогонам.
// ============================================================
struct Stats {
    //Финансовое состояние 
    double alice_net = 0;        // Чистый капитал: ликвидные деньги + недвижимость - долги
    double bob_net = 0;          
    
    double alice_liquid = 0;     // Ликвидный капитал: наличка + вклады - долги (без учета квартиры)
    double bob_liquid = 0;

    //Доходы и расходы
    double alice_income = 0;     // Суммарный доход за всю жизнь (зарплата, премии, налоговые вычеты)
    double bob_income = 0;
    
    double alice_expense = 0;    // Суммарные расходы за всю жизнь (еда, ЖКХ, кредиты, лечение)
    double bob_expense = 0;
    
    double alice_interest = 0;   // Суммарно выплачено процентов по ипотеке
    double bob_interest = 0;
    
    double alice_medical = 0;    // Суммарно потрачено на медицину
    double bob_medical = 0;

    // Личные показатели
    double alice_happiness = 0;  // Уровень счастья в конце  (вычисление среднего)
    double bob_happiness = 0;
    
    double alice_health = 0;     // Уровень здоровья в конце
    double bob_health = 0;
    
    double alice_score = 0;      // Кредитный рейтинг в конце 
    double bob_score = 0;
    
    double alice_side_jobs = 0;  // Сколько раз Алиса начинали подработку 
    double bob_side_jobs = 0;

    // Итоги сравнения
    int    alice_wins = 0;       // Количество побед Алисы (её капитал > капитала Боба)
    int    bob_wins = 0;         // Количество побед Боба
    int    draws = 0;            // Количество ничьих (капиталы равны)
    
    int    alice_bankrupt = 0;   // В скольких прогонах объявлено банкротство
    int    bob_bankrupt = 0;
    
    int    alice_depressed = 0;  // В скольких прогонах закончена жизнь в депрессии
    int    bob_depressed = 0;
    
    int    alice_apartment = 0;  // В скольких прогонах в итоге получена квартира
    int    bob_apartment = 0;
};
// Накапливает результаты одного прогона в общую статистику
void accumulate (const World& w, const RunResult& r, Stats& s);

// Печатает итоговую таблицу
void print_stats(const Stats& s, int runs);

// Запускает один прогон с выводом лога событий
int run_single   (unsigned seed);

// Запускает серию из 1000 прогонов для сравнения стратегий
int run_benchmark(unsigned base_seed, bool verbose);

#endif
