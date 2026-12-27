#include <iostream>
#include <stdio.h>
#include <random>
#include <string>
#include <unordered_map>
#include <ranges>
#include <cmath>
#include <vector>
#include <algorithm>

int n = 2; // Кол-во людей

using RUB = unsigned long int;
using HEALTH = unsigned int;
using HAPPY = unsigned int;

namespace Config {
    // Дата
    constexpr int END_MONTH = 12;
    constexpr int END_YEAR = 2050;
    // Человек (Здоровье)
    constexpr int CHANCE_DISEASE = 10; // %
    constexpr HEALTH MAX_HEALTH = 100;
    constexpr HAPPY MAX_HAPPY = 100;
    constexpr HEALTH HEALTHCARE_SEEKING_THRESHOLD = 10;
    // Работа
    constexpr int WORK_EXP_1 = 0;
    constexpr int WORK_EXP_2 = 12 * 2;
    constexpr int WORK_EXP_3 = 12 * 3;
    constexpr int WORK_EXP_4 = 12 * 5;
    constexpr int WORK_EXP_5 = 12 * 8;
    constexpr int WORK_EXP_6 = 12 * 10;
    constexpr int WORK_EXP_1_CH = 100;
    constexpr int WORK_EXP_2_CH = 90;
    constexpr int WORK_EXP_3_CH = 80;
    constexpr int WORK_EXP_4_CH = 60;
    constexpr int WORK_EXP_5_CH = 40;
    constexpr int WORK_EXP_6_CH = 20;
    // Лечение (тарифы)
    constexpr float MILD_SEVERITY = 1.10; // Легкая тяжесть
    constexpr float MODERATE_SEVERITY = 1.22; // Средняя тяжесть
    constexpr float SEVERE_SEVERITY = 1.50;  // Высокая тяжесть
    constexpr HEALTH MILD_SEVERITY_THRESHOLD = 75;
    constexpr HEALTH MODERATE_SEVERITY_THRESHOLD = 45;
    constexpr HEALTH SEVERE_SEVERITY_THRESHOLD = 10;
    // Банк
    constexpr float BASE_BANK_PERCENT = 0.10;
    constexpr float SPEND_BONUS_PERCENT = 0.07;
    constexpr RUB   SPEND_BONUS_THRESHOLD = 5'000;
    // Интерес (границы)
    constexpr float INTEREST_HIGH = 0.10;
    constexpr float INTEREST_MEDIUM = 0.30;
    constexpr float INTEREST_LOW = 0.50;
    // Интерес (шансы)
    constexpr int CHANCE_MEDIUM = 50; // %
    constexpr int CHANCE_LOW = 10; // %
    // Животное
    constexpr float CHANCE_NEW_OWNER = 50;          // %
    constexpr RUB ANIMAL_TOY_COST = 3'000;          // Стоимость игрушек за раз
    constexpr int ANIMAL_TOY_CHANCE = 30;           // Шанс покупки игрушек, % в месяц
    constexpr int ANIMAL_SICK_CHANCE = 15;          // Шанс заболеть, % в месяц
    constexpr RUB ANIMAL_TREATMENT_COST = 30'000;   // Стоимость лечения
    constexpr int ANIMAL_MAX_SICK_MONTHS = 2;       // Сколько месяцев болезнь терпима
    // Мир
    constexpr float FOOD_INFLATION_COEF = 0.08 / 12;
    constexpr float MEDICINES_INFLATION_COEF = 0.10 / 12;
    constexpr float RENT_INFLATION_COEF = 0.10 / 12;
    // Налоги
    constexpr RUB MEDICAL_DEDUCTION_LIMIT = 150'000;            // Лечение, возвращаем ежегодно
    constexpr RUB HOME_DEDUCTION_LIMIT = 2'000'000;             // Покупка жилья, один раз в жизни
    constexpr RUB PERCENT_HOME_DEDUCTION_LIMIT = 3'000'000;     // Проценты по ипотеке, один раз в жизни
    // Ипотека
    constexpr float MORTGAGE_INITIAL_PERCENT = 0.20;           // Первоначальный взнос, % от стоимости
    constexpr float MORTGAGE_RATE = 0.12f;                      // Годовая ставка
    constexpr int   MORTGAGE_YEARS = 20;                        // Срок в годах
    // Аренда и комуналка
    constexpr float RENT_RATE = 0.06;          
    constexpr float RENT_TO_UTILITIES = 0.0f; 
    constexpr RUB UTILITIES_BASE_MONTHLY = 8'000;
    constexpr float UTILITIES_INFLATION_COEF = 0.07f / 12;
    // Машина
    constexpr RUB CAR_PRICE = 2'000'000;                // Цена покупки
    constexpr RUB CAR_MAINTENANCE_MONTHLY = 12'000;     // Обслуживание в месяц
    constexpr RUB CAR_TAX_YEARLY = 25'000;              // Транспортный налог в год
    constexpr int CAR_BREAKDOWN_CHANCE = 3;             // Шанс поломки, % в месяц
    constexpr RUB CAR_REPAIR_COST = 100'000;            // Стоимость ремонта
    constexpr int CAR_MAX_BROKEN_MONTHS = 3;            // Сколько месяцев можно не чинить
    constexpr int CAR_LIFETIME_YEARS = 15;              // Срок службы (для амортизации)
    // Счастье
    constexpr HAPPY HAPPY_INITIAL = 60;
    constexpr HAPPY HAPPY_BASELINE_MIN = 10;
    constexpr HAPPY HAPPY_BASELINE_MAX = 90;
    constexpr int   HAPPY_DECAY_PER_MONTH = 2;          // К baseline сверху
    constexpr int   HAPPY_GROWTH_PER_MONTH = 1;         // К baseline снизу
    constexpr HAPPY HAPPY_SALARY_THRESHOLD = 70;
    constexpr float HAPPY_SALARY_BONUS = 0.10;
    constexpr HAPPY HAPPY_HEALTH_REGEN_THRESHOLD = 60;
    constexpr int   HAPPY_HEALTH_REGEN = 1;
    constexpr HAPPY HAPPY_DISEASE_RESIST_THRESHOLD = 80;
    constexpr int   HAPPY_DISEASE_RESIST = 3;
    constexpr int   HAPPY_STREAK_LENGTH = 12;
    constexpr float HAPPY_STREAK_BONUS = 0.05;
    constexpr HAPPY HAPPY_DEPRESSION_THRESHOLD = 20;
    constexpr int   HAPPY_DEPRESSION_DAMAGE = 2;
    constexpr RUB   HOBBY_COST = 5'000;
    constexpr int   HOBBY_HAPPY_BUFF = 3;
    constexpr RUB   VACATION_COST = 80'000;
    constexpr int   VACATION_HAPPY_BUFF = 20;
    constexpr RUB   VACATION_SAFETY_PILLOW = 200'000;
    constexpr RUB   LOW_MONEY_THRESHOLD = 30'000;

    std::unordered_map<int, float> ndfl_level = {       // НДФЛ п оступеням (процент, макс сумма обложения)
    {1, 0.13},
    {2, 0.15},
    {3, 0.18},
    {4, 0.20},
    {5, 0.22}
    };

    std::unordered_map<float, RUB> ndfl_max = {       // НДФЛ п оступеням (процент, макс сумма обложения)
    { 0.13, 2'400'000 },
    { 0.15, 5'000'000 },                
    { 0.18, 20'000'000 },                 
    { 0.20, 50'000'000 },                 
    { 0.22, 1'000'000'000 }
    };

    std::unordered_map<int, RUB> works1 = {                // Список квалификаций первой работы
    { 0, 0 },
    { 1, 85'000 },                  // 
    { 2, 110'000 },                 //  
    { 3, 140'000 },                 // 
    { 4, 180'000 },                 // 
    { 5, 220'000 },                 // 
    { 6, 300'000 },                 // 
    };
    int count_works1 = 6;

    std::unordered_map<int, RUB> works2 = {                // Список доп заработка
    { 0, 0 },
    { 1, 10'000 },                 // 
    { 2, 20'000 },                 //  
    { 3, 30'000 },                 // 
    { 4, 40'000 },                 // 
    { 5, 50'000 },                 // 
    { 6, 60'000 },                 // 
    };
    int count_works2 = 7;

    std::unordered_map<std::string, HEALTH> sickness = {                // Список болезней
    { "Common cold", 10 },              // Простуда
    { "Сoronavirus", 30 },              // Тяжелая болезнь
    { "Influenza", 20 },                // Грипп
    { "Injuries", 70 },                 // Травма
    { "Viral conjunctivitis", 40 },     // Коньюктивит
    { "Mild allergic reactions", 35 },  // Алергическая реакция
    };
    std::vector<std::string> sickness_name;

    std::unordered_map<int, std::string> food_name = {              // Список наборов питания
        { 1, "Terrible nutrition" },
        { 2, "Bad nutrition" },
        { 3, "Normal nutrition" },
        { 4, "Good nutrition" },
        { 5, "Excellent nutrition" }
    };

    std::unordered_map<std::string, RUB> food_cost = {              // Стоимость наборов питания   
        { "Terrible nutrition", 12'000 },
        { "Bad nutrition", 18'000 },
        { "Normal nutrition", 22'000 },
        { "Good nutrition", 28'000 },
        { "Excellent nutrition", 35'000 }
    };

    void array_h() {                                                // Служебная функция создания вектора по ключам списка
        sickness_name.clear();
        for (const auto& key : sickness | std::views::keys) {
            sickness_name.push_back(key);
        }
    }

    RUB value_square_meter[5] = {                                   // Варианты стоимости квадратного метра квартиры
        120'000,
        204'000,
        247'000,
        282'000,
        314'000
    };
    int value_square_meter_var = 5;

    int square_meter[5] = {                                         // Варианты квадратных метров квартиры
        24,
        32,
        40,
        52,
        80
    };
    int square_meter_var = 5;

    constexpr int PROPERTY_FREE_AREA = 20;                          // Свободные от налога квадратные метры
    constexpr float PROPERTY_TAX = 0.01*0.1;                        // Процент налога на недвижимость

    // Проработанная система питания
    struct FoodProduct {
        float protein;   // г / 100 г
        float fat;       // г / 100 г
        float carbs;     // г / 100 г
        RUB   price;     // ₽ за кг
    };

    std::unordered_map<std::string, FoodProduct> products = {       // Реальные продукты с БЖУ (на 100 г) и ценами (₽/кг) (Попросил создать ИИ)
        { "Хлеб",       { 8.0f,   3.0f,  50.0f,  100 } },
        { "Картофель",  { 2.0f,   0.4f,  17.0f,   60 } },
        { "Макароны",   { 11.0f,   1.5f,  70.0f,  110 } },
        { "Крупа",      { 10.0f,   2.0f,  68.0f,  120 } },
        { "Молоко",     { 3.2f,   3.2f,   4.7f,  100 } },
        { "Яйца",       { 13.0f,  11.0f,   1.0f,  250 } },
        { "Курица",     { 27.0f,  14.0f,   0.0f,  300 } },
        { "Говядина",   { 26.0f,  16.0f,   0.0f,  600 } },
        { "Рыба",       { 20.0f,   6.0f,   0.0f,  450 } },
        { "Лосось",     { 22.0f,   6.0f,   0.0f, 1300 } },
        { "Овощи",      { 2.0f,   0.2f,   5.0f,  150 } },
        { "Фрукты",     { 1.0f,   0.3f,  12.0f,  250 } },
        { "Сыр",        { 25.0f,  25.0f,   2.0f,  800 } },
        { "Орехи",      { 20.0f,  50.0f,  10.0f, 1000 } },
        { "Масло раст.",{ 0.0f, 100.0f,   0.0f,  150 } },
        { "Сахар",      { 0.0f,   0.0f, 100.0f,  100 } },
    };

    struct BJU {
        float protein = 0;  
        float fat = 0;
        float carbs = 0;

        void add(float p, float f, float c) {
            protein += p; 
            fat += f; 
            carbs += c;
        }

        float calories() const {
            return protein * 4000 + fat * 9000 + carbs * 4000;  // Перевод в калории
        }
    };

    struct RationPortion {
        std::string product;
        float kg_per_month;
    };

    struct Ration {
        std::string name;
        std::vector<RationPortion> portions;
    };

    // Нормы БЖУ на месяц для взрослого (≈ 90 г белка, 70 г жиров, 350 г углеводов в день)
    constexpr float NORM_PROTEIN = 2.7f;   
    constexpr float NORM_FAT = 2.1f;   
    constexpr float NORM_CARBS = 10.5f;  

    std::vector<Ration> rations = {         // Еда / кг
        // Уровень 1
        { "Terrible nutrition",{
            { "Хлеб",        12.0f },
            { "Картофель",   30.0f },
            { "Макароны",    10.0f },
            { "Масло раст.",  0.5f },
            { "Сахар",        6.0f },
        } },
        // Уровень 2
        { "Bad nutrition",{
            { "Хлеб",         8.0f },
            { "Картофель",   18.0f },
            { "Макароны",     6.0f },
            { "Крупа",        3.0f },
            { "Молоко",       5.0f },
            { "Яйца",         1.0f },
            { "Масло раст.",  1.0f },
            { "Сахар",        2.0f },
        } },
        // Уровень 3
        { "Normal nutrition",{
            { "Хлеб",         8.0f },
            { "Картофель",   12.0f },
            { "Макароны",     4.0f },
            { "Крупа",        5.0f },
            { "Молоко",       5.0f },
            { "Яйца",         1.0f },
            { "Овощи",        5.0f },
            { "Масло раст.",  0.8f },
        } },
        // Уровень 4
        { "Good nutrition",{
            { "Хлеб",         8.0f },
            { "Картофель",    8.0f },
            { "Крупа",        5.0f },
            { "Молоко",       8.0f },
            { "Яйца",         1.5f },
            { "Курица",       3.0f },
            { "Овощи",        8.0f },
            { "Масло раст.",  1.0f },
        } },
        // Уровень 5
        { "Excellent nutrition",{
            { "Хлеб",         6.0f },
            { "Картофель",    6.0f },
            { "Крупа",        5.0f },
            { "Молоко",       8.0f },
            { "Яйца",         1.5f },
            { "Курица",       1.5f },
            { "Рыба",         1.5f },
            { "Лосось",       0.5f },
            { "Овощи",       10.0f },
            { "Фрукты",       8.0f },
            { "Сыр",          0.5f },
            { "Орехи",        0.5f },
            { "Масло раст.",  0.8f },
        } },
    };

    BJU compute_ration_bju(const Ration& ration) {                      // Расчёт БЖУ из корзины //
        BJU total;

        for (const auto& portion : ration.portions) {
            const auto& product = products.at(portion.product);
            total.add(
                portion.kg_per_month * product.protein / 100.0f,
                portion.kg_per_month * product.fat / 100.0f,
                portion.kg_per_month * product.carbs / 100.0f
            );
        }
        return total;
    }

    RUB compute_ration_cost(const Ration& ration) {                     // Стоимость корзины //
        RUB total = 0;

        for (const auto& portion : ration.portions) {
            total += static_cast<RUB>(
                portion.kg_per_month * products.at(portion.product).price
                );
        }
        return total;
    }

    int classify_nutrition(const BJU& bju, int variety_count) {         // Классификация БЖУ по 5 категориям
        const float rp = bju.protein / NORM_PROTEIN;
        const float rf = bju.fat / NORM_FAT;
        const float rc = bju.carbs / NORM_CARBS;

        auto is_good = [](float r) {                    // Лямбда-функции
            return (r >= 0.85f and r <= 1.15f); 
            };

        auto is_acceptable = [](float r) { 
            return r >= 0.70f && r <= 1.30f; 
            };

        int good_count = 0;
        if (is_good(rp)) {
            ++good_count;
        }
        if (is_good(rf)) {
            ++good_count;
        }
        if (is_good(rc)) {
            ++good_count;
        }

        int acceptable_count = 0;
        if (is_acceptable(rp)) {
            ++acceptable_count;
        }
        if (is_acceptable(rf)) {
            ++acceptable_count;
        }
        if (is_acceptable(rc)) {
            ++acceptable_count;
        }

        const int bad_count = 3 - acceptable_count;

        if (bad_count >= 2) {
            return 1;                   // Два макронутриента вне допустимого
        }
        if (bad_count == 1) {
            return 2;                   // Один вне допустимого
        }

        if (good_count == 3) {              // Все три в достатке
            if (variety_count >= 10) {
                return 5;
            }
            if (variety_count >= 7) {
                return 4;
            }
            return 3;
        }
        return 3;                           // Все в достатке, но не все «хорошие»
    }
}

class World;
class Person;
class Animal;
class Car;
class Hospital;
class Bank;
class Tax;
class Work;

class Random {
    std::mt19937 gen_;
public:

    Random() : gen_(std::random_device{}()) {}                              // Случайное число

    RUB integerRUB(RUB low, RUB upp) {
        return std::uniform_int_distribution<RUB>(low, upp)(gen_);                                      // Случайное число в пределах
    }

    float percent(int low, int upp) {
        return static_cast<float>(std::uniform_int_distribution<int>(low, upp)(gen_)) / 100.0f;         // Случайный процент
    }

    bool chance(int percent) {
        return std::uniform_int_distribution<int>(1, 100)(gen_) <= percent;                             // Cлучайное число в процентах шанса
    }

    int random_index(const int size) {                                                                  // Случайный индекс массива
        return std::uniform_int_distribution<int>(0, size-1)(gen_);
    }
};

class World {                                                                       /* Окружающий мир */
    Random random;
public:

    RUB cadastral_value_target = 0;             // Кадастровая стоимость
    RUB market_value_target = 0;                // РЫночная цена
    int square_meter_target = 0;
    int square_meter_target_var = 0;
    RUB value_square_meter_target = 0;
    int value_square_meter_target_var = 0;

    void set_target_apartment(bool silent) {                                            // Инициализирующая функция для создание целевой квартиры //
        square_meter_target_var = random.random_index(Config::square_meter_var);
        value_square_meter_target_var = random.random_index(Config::value_square_meter_var);

        square_meter_target = Config::square_meter[square_meter_target_var];
        value_square_meter_target = Config::value_square_meter[value_square_meter_target_var];

        market_value_target = square_meter_target * value_square_meter_target;
        cadastral_value_target = random.percent(70, 130) * market_value_target;

        if (!silent) {
            printf("A designated target apartment with the following characteristics:\n");
            printf("Cadastral value : %lu\n", cadastral_value_target);
            printf("Market value    : %lu\n", market_value_target);
            printf("sq.m            : %d\n", square_meter_target);
            printf("Value sq.m      : %lu\n", value_square_meter_target);
        }
    }

    float inflation_percent = 1.0;                  // Процент инфляции в данном году относительно стартового положения

    float inflation_food_percent = 1.0f;            // Проценты по сферам 
    float inflation_medicines_percent = 1.0f;
    float inflation_rent_percent = 1.0f;
    float inflation_utilities_percent = 1.0f;

    void set_inflation() {                              // Функция, инициализирующая инфляцию в начале года //
        inflation_percent += random.percent(-2, 2);
        inf_food();
        inf_medicines();
        inf_rent();
        inf_utilities();
    }

    void random_event_for(Person& person);       // Вызов случайных событий

    void event_lottery(Person& person);          // Выигрыш в лотерею
    void event_robbery(Person& person);          // Ограбление
    void event_government_aid(Person& person);   // Гос. помощь
    void event_medical_campaign(Person& person); // Бесплатная диспансеризация
    void event_salary_bonus(Person& person);     // Премия на работе

private:

    void inf_food() {                                                                   // Реультат инфляции - еда //
        inflation_food_percent = inflation_food_percent + inflation_percent * Config::FOOD_INFLATION_COEF;
    }

    void inf_medicines() {                                                              // Реультат инфляции - лекартства //
        inflation_medicines_percent = inflation_medicines_percent + inflation_percent * Config::MEDICINES_INFLATION_COEF;
    }

    void inf_rent() {                                                                   // Реультат инфляции - аденда //
        inflation_rent_percent = inflation_rent_percent + inflation_percent * Config::RENT_INFLATION_COEF;
    }

    void inf_utilities() {                                                              // Реультат инфляции - комуналка //
        inflation_utilities_percent = inflation_utilities_percent + inflation_percent * Config::UTILITIES_INFLATION_COEF;
    }

    void event_food_sale();                      // Распродажа продуктов
    void event_rent_discount();                  // Скидка на аренду
    void event_price_shock();                    // Резкий скачок цен

};

class Person {
    Random random;
public:

    // Имя
    std::string name;

    // Вариант развития
    bool var;
    
    // Переменные квартиры
    RUB cadastral_value = 0;
    RUB market_value = 0;
    int square_meter = 0;
    int square_meter_var = 0;
    RUB value_square_meter = 0;
    int value_square_meter_var = 0;

    // Ипотека
    bool  is_mortgage = false;
    RUB   mortgage_debt = 0;
    RUB   mortgage_initial = 0;
    RUB   mortgage_monthly_payment = 0;
    RUB   mortgage_interest_paid = 0;      // Уплачено процентов — для вычета
    float mortgage_rate = 0;
    int   mortgage_months_total = 0;
    int   mortgage_months_left = 0;
    
    // Комуналка
    RUB   spents_utilities = 0;

    // Покупка квартиры
    bool has_home = false;               // Квартира в собственности
    bool has_renting = false;            // Арендует жильё
    bool home_deduction_used = false;    // Имущественный вычет уже использован
    RUB  pending_home_deduction = 0;     // Вычет, ожидающий возврата (вернём в конце года)
    RUB  percent_deduction_base = 0;     // Накопленная база для вычета по процентам (≤ PERCENT_HOME_DEDUCTION_LIMIT)

    // Состояние 
    bool   alive = true;
    HEALTH health = Config::MAX_HEALTH;
    HAPPY  happy = 100;
    HAPPY  happy_baseline = Config::HAPPY_INITIAL;
    int    happy_streak = 0;                    // Месяцев подряд happy >= 70
    int    months_since_vacation = 12;          // Чтобы можно было сразу поехать

    // Деньги
    RUB money;
    RUB safety_pillow;
    RUB bank_money  = 0;
    RUB bank_debt = 0;
    RUB month_spent = 0;

    // Налоги
    RUB pending_property_tax = 0;   // Налог на имущество за прошлый год, ждёт уплаты (до 1 декабря)

    // Доходы
    // Первая работа
    int kind_work1   = 0;
    int work1_experience     = 0;
    RUB year_salary_work1 = 0;
    RUB year_tax_work1 = 0;
    int NDFL_level_work1 = 1;
    // Вторая работа
    int kind_work2 = 0;
    RUB year_salary_work2 = 0;
    RUB year_tax_work2 = 0;
    int NDFL_level_work2 = 1;

    // Обязательные траты
    RUB spents_food         = 0;
    int  current_nutrition_tier = 0;  
    Config::BJU  monthly_bju;
    RUB spents_medicines    = 0;

    // Животное
    RUB animal_cost = 10'000;
    bool is_animal  = false;

    //----------------------------------------Инициализирующая функция----------------------------------------------
    Person(std::string name_, bool var_, RUB money_, RUB safety_pillow_)
        :name(name_), var(var_), money(money_), safety_pillow(safety_pillow_) {}
    //--------------------------------------------------------------------------------------------------------------

    void earn(const RUB amount)                             // Заработок //
    {
        if (!alive) {
            return;
        }

        money += amount;
        changing_happiness(2);

    }                                                       

    void spend(const RUB amount)                            // Трата //
    {
        if (!alive) {
            return;
        }

        if (can_buy(amount)) {
            if (amount <= money) {
                money -= amount;
                month_spent += amount;
            }
            else {
                remittance(amount);
                money -= amount;
                month_spent += amount;
            }
        }
        else {
            alive = false;
        }
    }

    bool can_buy(const RUB cost)                            // Проверка на хватку денег //
    {
        return (cost <= money + bank_money);
    }

    void nutritional_composition(World& world);                 // Стоимость покупки еды в зависимости от ее качества
    void apply_nutrition_effects();                             // Эффекты от правильного питания

    void do_shopping_food(World& world);                        // Покупка еды
    void do_shoppind_medecine(World& world);                    // Покупка лекарчств

    void do_shopping_animal(Animal& animal);                              // Покупка животного 
    void do_shopping_animal_food(Animal& animal, World& world);           // Покупка еды для животного

    void disease(Hospital& hospital);                                     // Заболевание
    void treatment(Hospital& hospital);                                   // Лечение

    void print_report() const {                                         // Сводка результатов 
        if (!alive) {
            printf("-----"); std::cout << name; printf("-----\n");
            printf("You are bankrupt :(\n");
            printf("Total            : %lu\n", money + bank_money);
            printf("Health           : %u\n", health);
            printf("Happy            : %u (baseline: %u, streak: %d)\n",happy, happy_baseline, happy_streak);
            return;
        }

        printf("-----"); std::cout << name; printf("-----\n");
        printf("My money         : %lu\n", money);
        printf("My money in bank : %lu\n", bank_money);
        printf("Total            : %lu\n", money + bank_money);
        printf("Health           : %u\n", health);
        printf("Happy            : %u (baseline: %u, streak: %d)\n",happy, happy_baseline, happy_streak);
        if (has_home)      printf("You own an apartment\n");
        else if (has_renting) printf("You are renting an apartment\n");
        else              printf("No housing\n");


        if (is_animal) {
            printf("You have an animal\n");
        }
        printf("\n");

        if (current_nutrition_tier > 0) {
            const auto& ration = Config::rations[current_nutrition_tier - 1];
            const int quality = Config::classify_nutrition(
                monthly_bju, static_cast<int>(ration.portions.size())
            );
            printf("Nutrition tier : %d (%s)\n",
                current_nutrition_tier, ration.name.c_str());
            printf("  BJU: P=%.2f F=%.2f C=%.2f kg/month (classified: %d)\n",
                monthly_bju.protein, monthly_bju.fat, monthly_bju.carbs, quality);
        }
    }

    bool interested_in(const RUB cost) {                                     // Интерес в покупке //

        if (bank_money+money == 0) {
            return false;
        }

        float interest = static_cast<float>(cost) / static_cast<float>(bank_money+money);

        if (interest <= Config::INTEREST_HIGH) {
            return true;
        }
        else if (interest <= Config::INTEREST_MEDIUM) {
            if (random.chance(Config::CHANCE_MEDIUM)) {
                return true;
            }
            else {
                return false;
            }
        }
        else if (interest <= Config::INTEREST_LOW) {
            if (random.chance(Config::CHANCE_LOW)) {
                return true;
            }
            else {
                return false;
            }
        }
        else {
            return false;
        }
    }

    void remittance(const RUB cost) {                                                     // Денежный перевод //
        const RUB transfer = cost - money;
        money += transfer;
        bank_money -= transfer;
    }

    void changing_happiness(const int buff) {                           // Изменение счастья //
        if (!alive) {
            return;
        }

        const int new_value = static_cast<int>(happy) + buff;
        if (new_value < 0) {
            happy = 0;
        }
        else if (new_value <= static_cast<int>(Config::MAX_HAPPY)) {
            happy = static_cast<HAPPY>(new_value);
        }
        else {
            happy = Config::MAX_HAPPY;
        }
    }

    void changing_health(const int buff) {                          // Изменение здоровья //
        if (!alive) {
            return;
        }

        const int new_value = static_cast<int>(health) + buff;
        if (new_value < 0) {
            health = 0;
        }
        else if (new_value <= static_cast<int>(Config::MAX_HEALTH)) {
            health = static_cast<HEALTH>(new_value);
        }
        else {
            health = Config::MAX_HEALTH;
        }
    }

    HAPPY compute_happy_baseline() const {                          // Изменение стремления счастья //
        int base = 40;

        // Изменение базового уровня
        if (has_home) {
            base += 25;
        }
        else if (has_renting) {
            base += 10;
        }
        else {
            base -= 15;
        }

        // Качество питания
        if (spents_food >= Config::food_cost["Excellent nutrition"]) {
            base += 15;
        }
        else if (spents_food >= Config::food_cost["Good nutrition"]) {
            base += 10;
        }
        else if (spents_food >= Config::food_cost["Normal nutrition"]) {
            base += 5;
        }
        else if (spents_food >= Config::food_cost["Bad nutrition"]) {
            base -= 5;
        }
        else if (spents_food > 0) {
            base -= 15;
        }

        // Здоровье
        base += static_cast<int>(health / 10);

        // Питомец
        if (is_animal) base += 5;

        // Финансовая подушка
        const RUB total = money + bank_money;
        if (total > 500'000) {
            base += 5;
        }
        else if (total > 200'000) {
            base += 2;
        }
        else if (total < Config::LOW_MONEY_THRESHOLD) {
            base -= 10;
        }

        return static_cast<HAPPY>(std::clamp(base, (int)Config::HAPPY_BASELINE_MIN, (int)Config::HAPPY_BASELINE_MAX));
    }

    void update_happiness() {                           // Изменение счастья активное//
        if (!alive) {
            return;
        }

        happy_baseline = compute_happy_baseline();

        if (happy > happy_baseline) {
            happy = std::max(happy_baseline, happy - Config::HAPPY_DECAY_PER_MONTH);
        }
        else if (happy < happy_baseline) {
            happy = std::min(happy_baseline, happy + Config::HAPPY_GROWTH_PER_MONTH);
        }

        if (happy >= Config::HAPPY_SALARY_THRESHOLD) {
            happy_streak++;
        }
        else {
            happy_streak = 0;
        }

        // Регенерация от счастья
        if (happy >= Config::HAPPY_HEALTH_REGEN_THRESHOLD and health < Config::MAX_HEALTH) {
            changing_health(+Config::HAPPY_HEALTH_REGEN);
        }

        // Депрессия
        if (happy < Config::HAPPY_DEPRESSION_THRESHOLD) {
            changing_health(-Config::HAPPY_DEPRESSION_DAMAGE);
        }

        ++months_since_vacation;
    }

    void do_hobby(World& world);                           // Занятие хобби в случае грусти 
    void do_vacation(World& world);                        // Отпуск

    void pay_utilities(World& world) {
        if (!has_home and !has_renting) {
            return;
        }

        float scale = std::max(0.7f, square_meter / 40.0f);
        RUB cost = static_cast<RUB>(Config::UTILITIES_BASE_MONTHLY * scale
            * world.inflation_utilities_percent);

        spend(cost);
        spents_utilities = cost;
    }

};

void World::event_lottery(Person& person) {         // Выигрыш в лотерею //
    if (!person.alive) {
        return;
    }

    const RUB win = random.integerRUB(20'000, 300'000);

    person.earn(win);
    person.changing_happiness(12);
}
void World::event_robbery(Person& person) {             // Ограбление //
    if (!person.alive) {
        return;
    }

    const RUB total = person.money + person.bank_money;
    if (total == 0) {
        return;
    }

    const RUB loss = std::min<RUB>(random.integerRUB(5'000, 80'000), total);
    if (person.money >= loss) {
        person.money -= loss;
    }
    else {
        const RUB rem = loss - person.money;
        person.money = 0;
        person.bank_money -= rem;
    }
    person.changing_happiness(-18);
}
void World::event_government_aid(Person& person) {          // Гос. помощь //
    if (!person.alive) {
        return;
    }

    const RUB goss_aid = random.integerRUB(15'000, 60'000);

    person.earn(goss_aid);
    person.changing_happiness(5);
}
void World::event_medical_campaign(Person& person) {                // Бесплатная диспансеризация //
    if (!person.alive) {
        return;
    }
    if (person.health >= Config::MAX_HEALTH) {
        return;
    }

    const int boost = random.random_index(16) + 5;   // +5..+20

    person.changing_health(boost);
    person.changing_happiness(4);
}
void World::event_salary_bonus(Person& person) {            // Премия на работе //
    if (!person.alive) {
        return;
    }
    if (person.kind_work1 < 1) {
        return;
    }

    const RUB bonus = Config::works1[person.kind_work1] / 4;   // Четверть оклада

    person.earn(bonus);
    person.changing_happiness(7);
}
void World::event_food_sale() {                                 // Распродажа продуктов //
    inflation_food_percent *= 0.85f;        // -15% на еду
}
void World::event_rent_discount() {                     // Скидка на аренду //
    inflation_rent_percent *= 0.88f;        // -12% на аренду
}
void World::event_price_shock() {                   // Резкий скачок цен //
    inflation_food_percent *= 1.10f;
    inflation_medicines_percent *= 1.10f;
    inflation_rent_percent *= 1.08f;
    inflation_utilities_percent *= 1.08f;
}
void World::random_event_for(Person& person) {   // Вызов случайных событий //

    if (random.chance(20)) {                    // Личное событие (20%)
        const int idx = random.random_index(5);
        switch (idx) {
        case 0: event_lottery(person);          break;
        case 1: event_robbery(person);          break;
        case 2: event_government_aid(person);   break;
        case 3: event_medical_campaign(person); break;
        case 4: event_salary_bonus(person);     break;
        }
    }
    if (random.chance(10)) {                    // Мировое событие (10%)
        const int idx = random.random_index(3);
        switch (idx) {
        case 0: event_food_sale();              break;
        case 1: event_rent_discount();          break;
        case 2: event_price_shock();            break;
        }
    }
}

class Animal {
    Random random;
public:

    // Жизнь
    bool alive = true;
    unsigned int hunger = 0;
    bool sick = false;
    int  sick_months = 0;

    // Траты на животное
    RUB spents_food = 10'000;
    RUB spents_toys = Config::ANIMAL_TOY_COST;

    void me_alife(Person& person) {                 // Проверка на жизнь животного //
        if (hunger >= 3) {
            alive = false;
            hunger = 0;
            sick = false;
            sick_months = 0;
            person.is_animal = false;
            person.changing_happiness(-15);
        }
    }

    bool find_new_owner() {                         // Поиск нового хозяина //
        if (random.chance(Config::CHANCE_NEW_OWNER)) {
            alive = false;
            hunger = 0;
            sick = false;
            sick_months = 0;
            return true;
        }
        else {
            return false;
        }
    }

    void do_shopping_toys(Person& person, World& world);           // Покупка игрушек //
    void check_sickness(Person& person);                           // Шанс заболеть //
    void treatment(Person& person, World& world);                  // Лечение //
};

void Animal::do_shopping_toys(Person& person, World& world) {           // Покупка игрушек //
    if (!alive) {
        return;
    }
    if (!person.is_animal) {
        return;
    }
    if (!person.alive) {
        return;
    }
    if (!random.chance(Config::ANIMAL_TOY_CHANCE)) {
        return;
    }

    const RUB cost = static_cast<RUB>(spents_toys * world.inflation_food_percent);

    if (person.interested_in(cost) and person.can_buy(cost)) {
        person.spend(cost);
        person.changing_happiness(3);
    }
}
void Animal::check_sickness(Person& person) {                           // Шанс заболеть //
    if (!alive) {
        return;
    }
    if (sick) {
        return;
    }
    if (!person.is_animal) {
        return;
    }
    if (!person.alive) {
        return;
    }
    if (random.chance(Config::ANIMAL_SICK_CHANCE)) {
        sick = true;
        sick_months = 0;
        person.changing_happiness(-5);
    }
}
void Animal::treatment(Person& person, World& world) {                      // Лечение //
    if (!alive || !sick) {
        return;
    }

    const RUB cost = static_cast<RUB>(Config::ANIMAL_TREATMENT_COST * world.inflation_medicines_percent);

    if (person.interested_in(cost) and person.can_buy(cost)) {
        person.spend(cost);
        sick = false;
        sick_months = 0;
        person.changing_happiness(2);
    }
    else {
        ++sick_months;
        if (sick_months >= Config::ANIMAL_MAX_SICK_MONTHS) {
            alive = false;
            sick = false;
            sick_months = 0;
            person.is_animal = false;
            person.changing_happiness(-15);
        }
    }
}

class Car {
    Random random;
public:
    // Состояние
    bool has_car = false;
    bool broken = false;
    int  broken_months = 0;
    int  months_owned = 0;
    int  months_owned_this_year = 0;

    // Экономика
    RUB purchase_price = Config::CAR_PRICE;
    RUB maintenance = Config::CAR_MAINTENANCE_MONTHLY;
    RUB yearly_tax = Config::CAR_TAX_YEARLY;
    RUB repair_cost = Config::CAR_REPAIR_COST;

    RUB current_value() const {                                 // Остаточная стоимость (для сравнения благосостояния) //
        if (!has_car) {
            return 0;
        }

        const float dep = static_cast<float>(months_owned) / (Config::CAR_LIFETIME_YEARS * 12);
        const float residual = std::max(0.05f, 1.0f - dep);

        return static_cast<RUB>(purchase_price * residual);
    }

    void try_buy(Person& person) {                              // Покупка машины //
        if (has_car) {
            return;
        }
        if (!person.can_buy(purchase_price + person.safety_pillow)) {
            return;
        }
        if (!person.interested_in(purchase_price)) {
            return;
        }

        person.spend(purchase_price);
        person.changing_happiness(10);                      

        has_car = true;
        broken = false;
        broken_months = 0;
        months_owned = 0;
        months_owned_this_year = 0;
    }

    void check_breakdown(Person& person) {                          // Случайная поломка //
        if (!has_car or broken) {
            return;
        }
        if (random.chance(Config::CAR_BREAKDOWN_CHANCE)) {
            broken = true;
            broken_months = 0;
            person.changing_happiness(-5);
        }
    }

    void try_repair(Person& person) {                               // Попытка ремонта (если сломана) //
        if (!has_car or !broken) {
            return;
        }

        if (person.can_buy(repair_cost)) {
            person.spend(repair_cost);
            broken = false;
            broken_months = 0;
            person.changing_happiness(3);
        }
        else {                                                      // Не починили — машина развалилась //
            ++broken_months;
            if (broken_months >= Config::CAR_MAX_BROKEN_MONTHS) {
                
                has_car = false;
                broken = false;
                broken_months = 0;
                months_owned = 0;
                person.changing_happiness(-20);
            }
        }
    }

    void pay_maintenance(Person& person) {                          // Ежемесячное обслуживание (только если машина на ходу) //
        if (!has_car || broken) {
            return;
        }
        if (person.can_buy(maintenance)) {
            person.spend(maintenance);
        }
        else {
            broken = true;
            broken_months = 0;
        }
    }

    void pay_yearly_tax(Person& person) {                          // Годовой транспортный налог пропорционально месяцам владения //
        if (!has_car) {
            return;
        }

        const RUB tax = static_cast<RUB>(yearly_tax * months_owned_this_year / 12.0f);

        months_owned_this_year = 0;

        if (tax == 0) {
            return;
        }
        if (person.can_buy(tax)) {
            person.spend(tax);
        }
        else {
            person.alive = false;
        }
    }

    void monthly_update(Person& person) {                           // Полный месячный цикл //
        if (!has_car) {
            return;
        }

        ++months_owned;
        ++months_owned_this_year;

        check_breakdown(person);
        if (broken) {
            try_repair(person);
        }
        pay_maintenance(person);
    }
};

void Person::nutritional_composition(World& world) {
    for (int i = 5; i > 0; i--) {
        if (interested_in(Config::food_cost[Config::food_name[i]]) * world.inflation_food_percent) {
            spents_food = Config::food_cost[Config::food_name[i]];
            current_nutrition_tier = i;

            // Пересчитываем БЖУ для выбранного уровня
            const auto& ration = Config::rations[i - 1];
            monthly_bju = Config::compute_ration_bju(ration);

            if (i == 5) {
                changing_happiness(+15);
            }
            else if (i == 4) {
                changing_happiness(+5);
            }
            else if (i == 3) {
                changing_happiness(0);
            }
            else if (i == 2) {
                changing_happiness(-5);
            }
            else if (i == 1) {
                changing_happiness(-15);
            }
            break;
        }

        if (i == 1) {
            spents_food = Config::food_cost[Config::food_name[1]];
            current_nutrition_tier = 1;
            monthly_bju = Config::compute_ration_bju(Config::rations[0]);
            changing_happiness(-15);
        }
    }
}
void Person::apply_nutrition_effects() {
    if (!alive) {
        return;
    }
    if (current_nutrition_tier == 0) {
        return;
    }

    const auto& ration = Config::rations[current_nutrition_tier - 1];
    const int   quality = Config::classify_nutrition(
        monthly_bju, static_cast<int>(ration.portions.size())
    );

    const int effect = quality - 3;
    if (effect != 0) {
        changing_health(effect);
    }

    // Дополнительные точечные эффекты по БЖУ отдельно
    const float rp = monthly_bju.protein / Config::NORM_PROTEIN;
    const float rf = monthly_bju.fat / Config::NORM_FAT;
    const float rc = monthly_bju.carbs / Config::NORM_CARBS;

    if (rp < 0.60f) {
        changing_health(-1);   // Выраженный дефицит белка
    }
    if (rf < 0.50f) {
        changing_health(-1);   // Выраженный дефицит жиров
    }
    if (rc > 1.70f) {
        changing_health(-1);   // Выраженный избыток углеводов
    }
}

void Person::do_shopping_food(World& world) {                               // Покупка еды //
    if (spents_food) {
        spend(spents_food * world.inflation_food_percent);
    }
}
void Person::do_shoppind_medecine(World& world) {                           // Покупка лекарств //

    if (spents_medicines and can_buy(spents_medicines * world.inflation_medicines_percent)) {
        spend(spents_medicines * world.inflation_medicines_percent);
        changing_happiness(-10);
        if (alive) {
            health = Config::MAX_HEALTH;
        }
        spents_medicines = 0;
    }
    else if (spents_medicines) {
        changing_health(-5);
        changing_happiness(-10);
    }
}

void Person::do_shopping_animal(Animal& animal) {                       // Покупка животного //
    if (!is_animal and interested_in(animal_cost)) {
        if (can_buy(animal_cost)) {
            spend(animal_cost);
            is_animal = true;
            animal.alive = true;
            animal.hunger = 0;
            animal.sick = false;
            animal.sick_months = 0;
        }
    }
}
void Person::do_shopping_animal_food(Animal& animal, World& world) {                // Покупка еды для животного //

    if (!is_animal) {
        return;
    }

    if (interested_in(animal.spents_food * world.inflation_food_percent)) {
        if (can_buy(animal.spents_food * world.inflation_food_percent)) {
            spend(animal.spents_food * world.inflation_food_percent);
            if (animal.hunger) {
                animal.hunger--;
            }
        }
        else {
            animal.hunger++;
        }
    }
    else {
        if (animal.find_new_owner()) {
            is_animal = false;
            earn(animal_cost);
            return;
        }
        else {
            animal.hunger++;
        }
    }

    animal.me_alife(*this);
}

class Hospital {
public:

    void medical_examination(Person& person) {                                  // Мед. осмотр //
        HEALTH severity = 0;
        if (Config::MAX_HEALTH >= person.health) {
            severity = Config::MAX_HEALTH - person.health;
        }

        if (person.health > Config::MILD_SEVERITY_THRESHOLD) {
            person.spents_medicines = static_cast<RUB>(std::pow(severity*100, Config::MILD_SEVERITY));
        }
        else if (person.health > Config::MODERATE_SEVERITY_THRESHOLD) {
            person.spents_medicines = static_cast<RUB>(std::pow(severity * 100, Config::MODERATE_SEVERITY));
        }
        else if (person.health > Config::SEVERE_SEVERITY_THRESHOLD) {
            person.spents_medicines = static_cast<RUB>(std::pow(severity * 100, Config::SEVERE_SEVERITY));
        }
        else {
            person.alive = false;
        }
    }
};

void Person::disease(Hospital& hospital) {                                          // Заболевание (шанс) //
    int chance = Config::CHANCE_DISEASE;
    if (happy >= Config::HAPPY_DISEASE_RESIST_THRESHOLD)
        chance -= Config::HAPPY_DISEASE_RESIST;
    
    if (random.chance(chance)) {
        int i = random.random_index(Config::sickness_name.size());

        std::string  debuff_name = Config::sickness_name[i];
        int       debuff      = Config::sickness[debuff_name];

        if (debuff <= health) {
            changing_health(-debuff);
        }
        else {
            health = 0;
        }
    }
}
void Person::treatment(Hospital& hospital)  {                                         // Лечение //
    if (Config::MAX_HEALTH - health >= Config::HEALTHCARE_SEEKING_THRESHOLD) {
        hospital.medical_examination(*this);
    }
}

class Bank {
public:
        
    void save_to_bank(Person& person) {                                               // Накопление в банк //
        if (person.money > person.safety_pillow) {
            RUB transfer = person.money - person.safety_pillow;
            person.money -= transfer;
            person.bank_money += transfer;
        }
    }

    void bank_percents(Person& person) {                                            // Начисление процентов за месяц //
        float percent = Config::BASE_BANK_PERCENT;
        if (person.month_spent >= Config::SPEND_BONUS_THRESHOLD) {
            percent += Config::SPEND_BONUS_PERCENT;
        }
        person.bank_money += static_cast<RUB>(person.bank_money * percent / 12);
    }

    void take_mortgage(Person& person, World& world) {                              // Взять ипотеку на целевую квартиру //
        if (person.var != 0) {
            return;
        }
        if (person.is_mortgage) {                                                   // Ипотека уже взята
            return;
        }
        if (person.cadastral_value != 0) {                                          // Уже есть квартира
            return;
        }
        if (world.market_value_target == 0) {                                       // Целевая квартира не задана
            return;
        }                                                                           

        RUB initial = static_cast<RUB>(world.market_value_target * Config::MORTGAGE_INITIAL_PERCENT);

        if (!person.can_buy(initial + person.safety_pillow)) {                      // Не хватает на первоначальный взнос
            return;
        }                                                                           

        person.spend(initial);                                                      // Cписываем взнос

        // Присваиваем целевую квартиру
        person.cadastral_value = world.cadastral_value_target;
        person.market_value = world.market_value_target;
        person.square_meter = world.square_meter_target;
        person.value_square_meter = world.value_square_meter_target;

        // Оформляем ипотеку
        person.mortgage_initial = initial;
        person.mortgage_debt = world.market_value_target - initial;
        person.mortgage_rate = Config::MORTGAGE_RATE;
        person.mortgage_months_total = Config::MORTGAGE_YEARS * 12;
        person.mortgage_months_left = person.mortgage_months_total;
        person.is_mortgage = true;
        person.has_home = true;

        // Аннуитетный платёж
        float monthly_rate = person.mortgage_rate / 12.0f;
        float coeff = std::pow(1.0f + monthly_rate, person.mortgage_months_total);
        person.mortgage_monthly_payment = static_cast<RUB>(
            person.mortgage_debt * monthly_rate * coeff / (coeff - 1.0f)
            );

        if (!person.home_deduction_used) {
            const RUB base = std::min(world.market_value_target, Config::HOME_DEDUCTION_LIMIT);
            person.pending_home_deduction += static_cast<RUB>(base * 0.13f);
            person.home_deduction_used = true;
        }
    }

    void pay_mortgage(Person& person) {                                             // Ежемесячный платёж по ипотеке //
        if (!person.is_mortgage) {
            return;
        }
        if (person.mortgage_months_left <= 0) {
            return;
        }

        RUB payment = person.mortgage_monthly_payment;

        if (!person.can_buy(payment + person.safety_pillow)) {                       // Не может заплатить — пропуск
            return;
        }                                       

        person.spend(payment);

        // Раскладываем платёж на проценты и основной долг
        float monthly_rate = person.mortgage_rate / 12.0f;
        RUB interest = static_cast<RUB>(person.mortgage_debt * monthly_rate);
        RUB principal = payment - interest;

        if (principal > person.mortgage_debt) {
            principal = person.mortgage_debt;
        }

        person.mortgage_debt -= principal;
        person.mortgage_interest_paid += interest;
        person.mortgage_months_left--;

        // Вычет по процентам: 13% с уплаченных процентов, но не более лимита базы
        const RUB remaining = (Config::PERCENT_HOME_DEDUCTION_LIMIT > person.percent_deduction_base);
        if (Config::PERCENT_HOME_DEDUCTION_LIMIT - person.percent_deduction_base) {
            const RUB remaining = 0;
        }

        if (remaining > 0) {
            const RUB base = std::min(interest, remaining);
            person.percent_deduction_base += base;
            person.pending_home_deduction += static_cast<RUB>(base * 0.13f);
        }

        if (person.mortgage_debt == 0 || person.mortgage_months_left <= 0) {
            person.is_mortgage = false;                                             // Ипотека погашена 
        }
    }

    void buy_apartment(Person& person, World& world) {                          // Покупка квартиры //
        if (person.var != 1) {
            return;
        }
        if (person.has_home) {
            return;   
        }
        if (world.market_value_target == 0) {
            return;
        }

        const RUB price = world.market_value_target;

        if (!person.can_buy(price + person.safety_pillow)) {
            return;
        }

        person.spend(price);

        person.cadastral_value = world.cadastral_value_target;
        person.market_value = price;
        person.square_meter = world.square_meter_target;
        person.value_square_meter = world.value_square_meter_target;
        person.has_home = true;
        person.has_renting = false;

        // Имущественный вычет: 13% от суммы до HOME_DEDUCTION_LIMIT, один раз в жизни
        if (!person.home_deduction_used) {
            const RUB base = std::min(price, Config::HOME_DEDUCTION_LIMIT);
            person.pending_home_deduction += static_cast<RUB>(base * 0.13f);
            person.home_deduction_used = true;
        }
    }

    void rent_apartment(Person& person, World& world) {                         // Аренда жилья //
        if (person.var != 1) {
            return;
        }
        if (person.has_home) { 
            person.has_renting = false; 
            return; 
        }
        if (world.market_value_target == 0) {
            return;
        }

        person.has_renting = true;

        const RUB monthly_rent = static_cast<RUB>(
            world.market_value_target * Config::RENT_RATE / 12.0f
            * world.inflation_rent_percent);

        if (!person.can_buy(monthly_rent)) {
            person.alive = false;   
            return;
        }
        person.spend(monthly_rent);
    }

    void housing_monthly(Person& person, World& world) {                            // ПОкупка квартиры или оплата аренды//
        if (person.var != 1) return;

        // Сначала пытаемся купить. Если купили — аренду не платим.
        if (!person.has_home) {
            buy_apartment(person, world);
        }
        // Если всё ещё без квартиры — платим аренду
        if (!person.has_home) {
            rent_apartment(person, world);
        }
    }

private:

};

class Tax {
public:

    RUB ndfl_debt(Person& person) {                                                     // Выявления долгапо НДФЛ в случае нескольких работ //
        RUB tax_be = person.year_tax_work1 + person.year_tax_work2;
        RUB tax_need = 0;

        RUB salary_all = person.year_salary_work1 + person.year_salary_work2;
        RUB salary_be = salary_all;
        RUB salary_was = 0;

        for (int i = 1; i <= 5; i++) {
            if (salary_be >= Config::ndfl_max[Config::ndfl_level[i]]- salary_was) {
                tax_need += (Config::ndfl_max[Config::ndfl_level[i]] - salary_was) * Config::ndfl_level[i];
                salary_be = salary_all - Config::ndfl_max[Config::ndfl_level[i]];
                salary_was = Config::ndfl_max[Config::ndfl_level[i]];
                continue;
            }
            else {
                tax_need += salary_be * Config::ndfl_level[i];
                break;
            }
        }

        return(tax_need - tax_be);
    }

    RUB property_tax(Person& person) {                                      // Расчет налога на недвижимость //
        if (!person.has_home) {
            return 0;
        }
        if (person.cadastral_value == 0 or person.square_meter == 0) {
            return 0;
        }
        if (person.square_meter <= Config::PROPERTY_FREE_AREA) {
            return 0;
        }

        return static_cast<RUB>(
            (person.cadastral_value / person.square_meter)
            * (person.square_meter - Config::PROPERTY_FREE_AREA)
            * Config::PROPERTY_TAX
            );
    }

    void apply_deductions(Person& person) {                     // Принятие возврата налогов //
        if (!person.alive) {
            return;
        }
        if (person.pending_home_deduction > 0) {
            person.earn(person.pending_home_deduction);   
            person.pending_home_deduction = 0;
        }
    }

    void pay_ndfl(Person& person) {                         // Оплата налога НДФЛ //
        if (!person.alive) {
            return;
        }

        RUB amount = ndfl_debt(person);

        if (person.can_buy(amount)) {
            person.spend(amount);         
        }
        else {
            person.alive = false;         
        }
    }

    void pay_property_tax(Person& person) {                 // Оплата налога на недвижимость //
        if (!person.alive) {
            return;
        }

        RUB tax = person.pending_property_tax;       // Cумма за прошедший год

        if (tax == 0) {
            return;
        }
        if (person.can_buy(tax)) {
            person.spend(tax);
        }
        else {
            person.alive = false;             
        }
    }
};

class Work {
    Random random;
public:

    void find_work_better(Person& person) {                                 // Поиск работы или повышение квалификации //
        if (person.kind_work1 < 1) {
            if (person.work1_experience >= Config::WORK_EXP_1) {
                if (random.chance(Config::WORK_EXP_1_CH)) {
                    person.kind_work1 = 1;
                }
            }
        }
        if (person.kind_work1 < 2) {
            if (person.work1_experience >= Config::WORK_EXP_2) {
                if (random.chance(Config::WORK_EXP_2_CH)) {
                    person.kind_work1 = 2;
                }
            }
        }
        if (person.kind_work1 < 3) {
            if (person.work1_experience >= Config::WORK_EXP_3) {
                if (random.chance(Config::WORK_EXP_3_CH)) {
                    person.kind_work1 = 3;
                }
            }
        }
        if (person.kind_work1 < 4) {
            if (person.work1_experience >= Config::WORK_EXP_4) {
                if (random.chance(Config::WORK_EXP_4_CH)) {
                    person.kind_work1 = 4;
                }
            }
        }
        if (person.kind_work1 < 5) {
            if (person.work1_experience >= Config::WORK_EXP_5) {
                if (random.chance(Config::WORK_EXP_5_CH)) {
                    person.kind_work1 = 5;
                }
            }
        }
        if (person.kind_work1 < 6) {
            if (person.work1_experience >= Config::WORK_EXP_6) {
                if (random.chance(Config::WORK_EXP_6_CH)) {
                    person.kind_work1 = 6;
                }
            }
        }
    }

    void find_second_work(Person& person) {                             // Поиск второй работы //
        if (person.happy >= 70) {
            person.kind_work2 = random.random_index(Config::count_works2);
        }
    }

    void receive_salary(Person& person) {                   // Получение зарплаты //
        float mult = 1.0f;
        if (person.happy >= Config::HAPPY_SALARY_THRESHOLD)
            mult += Config::HAPPY_SALARY_BONUS;
        if (person.happy_streak >= Config::HAPPY_STREAK_LENGTH)
            mult += Config::HAPPY_STREAK_BONUS;

        if (person.kind_work1) {
            RUB salary = static_cast<RUB>(Config::works1[person.kind_work1] * mult);                             /* Проверка на переход на новый уровень НДФЛ для первого работодателя */
            if (person.year_salary_work1 + salary                                       /* Остаемся */
                <=
                Config::ndfl_max[Config::ndfl_level[person.NDFL_level_work1]]) 
            {
                RUB tax = salary * Config::ndfl_level[person.NDFL_level_work1];

                person.earn(salary - tax);
                person.year_tax_work1 += tax;
            }
            else {                                                                      /* Переходим */
                RUB salary_last = Config::ndfl_max[Config::ndfl_level[person.NDFL_level_work1]] - person.year_salary_work1;
                RUB salary_new  = salary - salary_last;

                RUB tax_last = salary_last * Config::ndfl_level[person.NDFL_level_work1];
                person.NDFL_level_work1++;
                RUB tax_new  = salary_new * Config::ndfl_level[person.NDFL_level_work1];

                person.earn(salary - tax_last - tax_new);
                person.year_tax_work1 += tax_last + tax_new;
            }
            person.year_salary_work1 += salary;
            person.work1_experience++;
        }
        if (person.kind_work2) {
            RUB salary = static_cast<RUB>(Config::works2[person.kind_work2] * mult);                             /* Проверка на переход на новый уровень НДФЛ для второго работодателя */
            if (person.year_salary_work2 + salary                                       /* Остаемся */
                <=
                Config::ndfl_max[Config::ndfl_level[person.NDFL_level_work2]])
            {
                RUB tax = salary * Config::ndfl_level[person.NDFL_level_work2];

                person.earn(salary - tax);
                person.year_tax_work2 += tax;
            }
            else {                                                                      /* Переходим */
                RUB salary_last = Config::ndfl_max[Config::ndfl_level[person.NDFL_level_work2]] - person.year_salary_work2;
                RUB salary_new = salary - salary_last;

                RUB tax_last = salary_last * Config::ndfl_level[person.NDFL_level_work2];
                person.NDFL_level_work2++;
                RUB tax_new = salary_new * Config::ndfl_level[person.NDFL_level_work2];

                person.earn(salary - tax_last - tax_new);
                person.year_tax_work2 += tax_last + tax_new;
            }
            person.year_salary_work2 += salary;
        }
    }

};

void Person::do_hobby(World& world) {                               // Занятие хобби в случае грусти //
    if (happy >= 85) {
        return;
    }

    RUB cost = 0;
    cost = static_cast<RUB>(Config::HOBBY_COST * world.inflation_percent);

    if (can_buy(cost) and interested_in(cost)) {
        spend(cost);
        changing_happiness(Config::HOBBY_HAPPY_BUFF);
    }
}
void Person::do_vacation(World& world) {                        // Отпуск //
    if (months_since_vacation < 12) {
        return;
    }
    if (happy >= 70) {
        return;
    }

    RUB cost = 0;
    cost = static_cast<RUB>(Config::VACATION_COST * world.inflation_rent_percent);

    if (can_buy(cost + Config::VACATION_SAFETY_PILLOW) and interested_in(cost)) {
        spend(cost);
        changing_happiness(Config::VACATION_HAPPY_BUFF);
        months_since_vacation = 0;
    }
}

void simulation(Person person[], Animal animal[], Car car[], World& world, Bank& bank,             // Симуляция //
    Tax& tax, Hospital& hospital, Work& work, bool silent) {

    world.set_target_apartment(silent);

    for (int year = 2026; year <= Config::END_YEAR; ++year) {

        world.set_inflation();

        for (int month = 1; month <= 12; ++month) {

            for (int i = 0; i < n; i++) {
                if (person[i].alive) {

                    world.random_event_for(person[i]);

                    person[i].do_hobby(world);
                    person[i].do_vacation(world);
                    person[i].update_happiness();

                    work.find_work_better(person[i]);

                    if (!person[i].kind_work2) {
                        work.find_second_work(person[i]);
                    }
                    work.receive_salary(person[i]);
                    person[i].pay_utilities(world);

                    person[i].disease(hospital);
                    person[i].treatment(hospital);

                    person[i].nutritional_composition(world);
                    person[i].apply_nutrition_effects();

                    person[i].do_shopping_food(world);
                    person[i].do_shoppind_medecine(world);

                    person[i].do_shopping_animal(animal[i]);
                    person[i].do_shopping_animal_food(animal[i],  world);
                    
                    animal[i].do_shopping_toys(person[i], world);
                    animal[i].check_sickness(person[i]);

                    if (animal[i].sick) {
                        animal[i].treatment(person[i], world);
                    }

                    car[i].try_buy(person[i]);          
                    car[i].monthly_update(person[i]);

                    if (person[i].var == 0) {
                        bank.pay_mortgage(person[i]);
                        bank.take_mortgage(person[i], world);
                    }
                    else if (person[i].var == 1) {
                        bank.housing_monthly(person[i], world);
                    }

                    if (person[i].alive) {
                        bank.save_to_bank(person[i]);
                        bank.bank_percents(person[i]);
                    }

                    person[i].month_spent = 0;
                }
            }

            if (month == 11) {
                for (int i = 0; i < n; i++) {
                    if (person[i].alive and person[i].pending_property_tax > 0) {
                        tax.pay_property_tax(person[i]);
                        person[i].pending_property_tax = 0;
                    }
                }
            }

            if (year == Config::END_YEAR and month == Config::END_MONTH) {
                break;
            }
        }

        for (int i = 0; i < n; i++) {

            tax.pay_ndfl(person[i]);
            tax.apply_deductions(person[i]);

            person[i].pending_property_tax = tax.property_tax(person[i]);

            car[i].pay_yearly_tax(person[i]);

            person[i].year_salary_work1 = 0;
            person[i].year_salary_work2 = 0;
            person[i].year_tax_work1 = 0;
            person[i].year_tax_work2 = 0;
            person[i].NDFL_level_work1 = 1;
            person[i].NDFL_level_work2 = 1;
        }
    }

    if (!silent) {
        for (int i = 0; i < n; i++) {
            person[i].print_report();
        }
    }
}

struct Stats {
    int runs = 0;
    int alice_mortgage_paid_off = 0;
    int bob_apartment_bought = 0;
    int alice_wins = 0;                     // При обоих успешных сценариях
    int bob_wins = 0;
    int both_succeeded = 0;                 // Сколько раз оба выполнили цель
    int alice_happy_wins = 0;
    int bob_happy_wins = 0;
};

int main() {
    Config::array_h();

    constexpr int NUM_RUNS = 1000;
    Stats stats;

    for (int run = 0; run < NUM_RUNS; ++run) {
                                                            // Свежий мир на каждый прогон
        Person Alice(
            "Alice",            // name
            0,                  // var
            100'000,            // money
            50'000              // safety_pillow
        );

        Person Bob(
            "Bob",              // name
            1,                  // var
            100'000,            // money
            20'000              // safety_pillow
        );

        Animal Alice_animal;
        Animal Bob_animal;

        Car Alice_car;
        Car Bob_car;

        Person persons[2] = { Alice, Bob };
        Animal animals[2] = { Alice_animal, Bob_animal };
        Car cars[2]       = { Alice_car, Bob_car };

        World    world;
        Bank     bank;
        Tax      tax;
        Hospital hospital;
        Work     work;

        simulation(persons, animals, cars, world, bank, tax, hospital, work, true);

        // Алиса погасила ипотеку: квартира есть и ипотека уже не активна
        const bool alice_paid_off =
            persons[0].has_home and !persons[0].is_mortgage;

        // Боб купил квартиру за наличные
        const bool bob_bought = persons[1].has_home;

        stats.runs++;

        if (alice_paid_off) {
            stats.alice_mortgage_paid_off++;
        }
        if (bob_bought) {
            stats.bob_apartment_bought++;
        }

        /* Сравнение только при обоих успешных исходах  */
        if (alice_paid_off and bob_bought) {
            stats.both_succeeded++;

            // Сравниваем суммарное благосостояние (наличные + вклад + рыночная стоимость квартиры + стоимость машины по состоянию)
            const RUB alice_total =
                persons[0].money + persons[0].bank_money + persons[0].market_value + cars[0].current_value();
            const RUB bob_total =
                persons[1].money + persons[1].bank_money + persons[1].market_value + cars[1].current_value();

            if (alice_total > bob_total) {
                stats.alice_wins++;
            }
            else if (bob_total > alice_total) {
                stats.bob_wins++;
            }
        }

        // Критерий счастья
        if (persons[0].happy > persons[1].happy) {
            stats.alice_happy_wins++;
        }
        else if (persons[1].happy > persons[0].happy) {
            stats.bob_happy_wins++;
        }
    }

    // --- Сводка ---
    printf("COMPARISON (%d runs)\n", stats.runs);
    printf("----------------------------------------------\n");
    printf("Alice paid off mortgage      : %d\n", stats.alice_mortgage_paid_off);
    printf("Bob bought apartment         : %d\n", stats.bob_apartment_bought);
    printf("Both succeeded (comparable)  : %d\n", stats.both_succeeded);
    printf("Alice won (wealth comparison): %d\n", stats.alice_wins);
    printf("Bob   won (wealth comparison): %d\n", stats.bob_wins);
    printf("----------------------------------------------\n");
    printf("Alice won (happy comparison) : %d\n", stats.alice_happy_wins);
    printf("Bob   won (happy comparison) : %d\n", stats.bob_happy_wins);
    printf("----------------------------------------------\n");

    return 0;
}
