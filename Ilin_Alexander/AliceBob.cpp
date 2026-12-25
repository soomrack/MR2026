#include <iostream>
#include <stdio.h>
#include <random>
#include <string>
#include <unordered_map>
#include <ranges>
#include <cmath>
#include <vector>

/*
Моделирование должно учитывать:
+ доходы
  1. зарплата (может быть две работы) +
  2. проценты по накоплениям +
  3. возврат налогов +-
+ расходы
  1. еда +----
  2. коммуналка -
  3. ипотека -
  4. аренда -
  5. домашнее животное (на время его жизни) +----
  6. машина -
+ инфляцию (индивидуальная для еды, коммуналки и т.д.) +----
*/

int n = 2; // Кол-во людей

using RUB = unsigned long int;
using HEALTH = unsigned int;
using HAPPY = unsigned int;

namespace Config {
    // Дата
    constexpr int END_MONTH = 7;
    constexpr int END_YEAR = 2036;
    // Человек (Здоровье)
    constexpr int CHANCE_DISEASE = 10; // %
    constexpr HEALTH MAX_HEALTH = 100;
    constexpr HAPPY MAX_HAPPY = 100;
    constexpr HEALTH HEALTHCARE_SEEKING_THRESHOLD = 2;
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
    constexpr float CHANCE_NEW_OWNER = 50; // %
    // Мир
    constexpr float FOOD_INFLATION_COEF = 0.08 / 12;
    constexpr float MEDICINES_INFLATION_COEF = 0.10 / 12;
    // Налоги
    constexpr RUB MEDICAL_DEDUCTION_LIMIT = 150'000;            // Лечение, возвращаем ежегодно
    constexpr RUB HOME_DEDUCTION_LIMIT = 2'000'000;             // Покупка жилья, один раз в жизни
    constexpr RUB PERCENT_HOME_DEDUCTION_LIMIT = 3'000'000;     // Проценты по ипотеке, один раз в жизни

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

    constexpr RUB DEPOSIT_TAX_FREE = 160'000;       // проценты по вкладам без налога, в год
    constexpr int BANK_TAX_START_YEAR = 2027;       // с этого года банки сами удерживают налог
    constexpr int TAX_PAY_MONTH = 11;           // уведомление ФНС нужно оплатить до 1 декабря
    constexpr float PROPERTY_TAX = 0.1;          // налог на квартиру, % от стоимости
    constexpr int FLAT_AREA = 40;           // площадь квартиры, м2
    constexpr int PROPERTY_FREE_AREA = 20;           // столько м2 налогом не облагается
    constexpr RUB TRANSPORT_TAX_PER_HP = 25;           // руб. за лошадиную силу (зависит от региона
    constexpr float IP_EXTRA_PERCENT = 1.0;          // взносы ИП с выручки свыше порога, %
    constexpr RUB IP_EXTRA_FREE_MONTH = 25'000;       // порог 300 000 в год, в пересчёте на месяц

    std::unordered_map<int, RUB> works1 = {                // Список работ
    { 0, 0 },
    { 1, 85'000 },                 // 
    { 2, 110'000 },                 //  
    { 3, 140'000 },                 // 
    { 4, 180'000 },                 // 
    { 5, 220'000 },                 // 
    { 6, 300'000 },                 // 
    };
    int count_works1 = 6;

    std::unordered_map<int, RUB> works2 = {                // Список работ
    { 0, 0 },
    { 1, 10'000 },                 // 
    { 2, 20'000 },                 //  Подумать
    { 3, 30'000 },                 // 
    { 4, 40'000 },                 // 
    { 5, 50'000 },                 // 
    { 6, 60'000 },                 // 
    };
    int count_works2 = 6;

    std::unordered_map<std::string, HEALTH> sickness = {                // Список болезней
    { "Common cold", 10 },              // Простуда
    { "Сoronavirus", 30 },              // Тяжелая болезнь
    { "Influenza", 20 },                // Грипп
    { "Injuries", 70 },                 // Травма
    { "Viral conjunctivitis", 40 },     // Коньюктивит
    { "Mild allergic reactions", 35 },  // Алергическая реакция
    };
    std::vector<std::string> sickness_name;

    std::unordered_map<std::string, RUB> food_cost = {
        { "Terrible nutrition", 12'000 },
        { "Bad nutrition", 18'000 },
        { "Normal nutrition", 22'000 },
        { "Good nutrition ", 28'000 },
        { "Excellent nutrition", 35'000 }
    };

    std::unordered_map<int, std::string> food_name = {
        { 1, "Terrible nutrition" },
        { 2, "Bad nutrition" },
        { 3, "Normal nutrition" },
        { 4, "Good nutrition " },
        { 5, "Excellent nutrition" }
    };

    void array_h() {
        sickness_name.clear();
        for (const auto& key : sickness | std::views::keys) {
            sickness_name.push_back(key);
        }
    }


}

class World;
class Person;
class Animal;
class Bank;
class Hospital;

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

class Person {
    Random random;
public:

    // Имя
    std::string name;

    // Вариант развития
    bool var;

    // Состояние 
    bool alive = true;
    HEALTH health = Config::MAX_HEALTH;
    HAPPY happy = 100;

    // Деньги
    RUB money;
    RUB safety_pillow;
    RUB bank_money  = 0;
    RUB bank_debt = 0;
    RUB month_spent = 0;

    // Доходы
    int kind_work1   = 0;
    int work1_experience     = 0;
    RUB year_salary_work1 = 0;
    RUB year_tax_work1 = 0;
    int NDFL_level_work1 = 1;

    int kind_work2 = 0;
    RUB year_salary_work2 = 0;
    RUB year_tax_work2 = 0;
    int NDFL_level_work2 = 1;

    // Обязательные траты
    RUB spents_food         = 8'000;
    RUB spents_medicines = 0;

    // Животное
    RUB animal_cost = 10'000;
    bool is_animal  = false;
    //--------------------------------------------------------------------------------------------------------------
    Person(std::string name_, bool var_, RUB money_, RUB safety_pillow_)
        :name(name_), var(var_), money(money_), safety_pillow(safety_pillow_) {}
    //--------------------------------------------------------------------------------------------------------------
    void earn(const RUB amount)                             // Заработок //
    {
        if (!alive) {
            return;
        }

        money += amount;
        increasing_happiness(2);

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

    void nutritional_composition() {                        // Состав питания

        for (int i = 5; i > 0; i--) {
            if (interested_in(Config::food_cost[Config::food_name[i]])) {
                spents_food = Config::food_cost[Config::food_name[i]];
                if (i == 5) {
                    increasing_happiness(15);
                }
                else if (i == 4) {
                    increasing_happiness(5);
                }
                else if (i == 3) {
                    increasing_happiness(0);
                }
                else if (i == 2) {
                    increasing_happiness(-5);
                }
                else if (i == 1) {
                    increasing_happiness(-15);
                }
                break;
            }
            if (i == 1) {
                spents_food = Config::food_cost[Config::food_name[i]];
                increasing_happiness(-15);
            }
        }
    }

    void do_shopping_food() {                               // Покупка еды 
        if (spents_food) {
            spend(spents_food);
        }
    }
    void do_shoppind_medecine() {

        if (spents_medicines and can_buy(spents_medicines)) {
            spend(spents_medicines);
            increasing_happiness(-10);
            health = Config::MAX_HEALTH;
            spents_medicines = 0;
        }
        else if (spents_medicines) {
            improving_health(-5);
            increasing_happiness(-10);
        }
    }

    void do_shopping_animal(Animal& animal);                              // Покупка животного 
    void do_shopping_animal_food(Animal& animal);                         // Покупка еды для животного

    void disease(Hospital& hospital);                                     // Заболевание
    void treatment(Hospital& hospital);

    void print_report() const {                                         // Сводка результатов 
        if (!alive) {
            printf("-----"); std::cout << name; printf("-----\n");
            printf("You are bankrupt :(\n");
            printf("Total            : %lu\n", money + bank_money);
            printf("Health           : %u\n", health);
            printf("Happy            : %u\n", happy);
            return;
        }

        printf("-----"); std::cout << name; printf("-----\n");
        printf("My money         : %lu\n", money);
        printf("My money in bank : %lu\n", bank_money);
        printf("Total            : %lu\n", money + bank_money);
        printf("Health           : %u\n", health);
        printf("Happy            : %u\n", happy);


        if (is_animal) {
            printf("You have an animal\n");
        }
        printf("\n");
    }

private:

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

    void increasing_happiness(const int buff) {                                       // Изменение счастья //
        if ((happy + buff) < 0) {
            happy = 0;
        }
        else if ((happy + buff) <= Config::MAX_HAPPY) {
            happy += buff;
        }
        else {
            happy = Config::MAX_HAPPY;
        }
    }

    void improving_health(const int buff) {                                          // Изменение здоровья //
        if ((health + buff) < 0) {
            health = 0;
        }
        else if ((health + buff) <= Config::MAX_HEALTH) {
            health += buff;
        }
        else {
            health = Config::MAX_HEALTH;
        }
    }

};

class Animal {
    Random random;
public:

    // Жизнь
    bool alive = true;
    unsigned int hunger = 0;

    // 
    RUB spents_food = 10'000;

    void me_alife(Person& person) {
        if (hunger >= 3) {
            alive = false;
            hunger = 0;
            person.is_animal = false;
        }
    }

    bool find_new_owner() {
        if (random.chance(Config::CHANCE_NEW_OWNER)) {
            alive = false;
            hunger = 0;
            return true;
        }
        else {
            return false;
        }
    }
};

void Person::do_shopping_animal(Animal& animal) {
    if (!is_animal and interested_in(animal_cost)) {
        if (can_buy(animal_cost)) {
            spend(animal_cost);
            is_animal = true;
            animal.alive = true;
            animal.hunger = 0;
        }
    }
}
void Person::do_shopping_animal_food(Animal& animal) {

    if (!is_animal) {
        return;
    }

    if (interested_in(animal.spents_food)) {
        if (can_buy(animal.spents_food)) {
            spend(animal.spents_food);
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

class World {                                                                       // Окружающий мир
    Random random;
public:

    float inflation_percent = 1.0;

    void set_inflation() {
        inflation_percent += random.percent(-2, 2);
    }

    void inflations(Person& person) {
        inf_food(person);
        inf_medicines(person);
    }

private:

    void inf_food(Person& person) {                                                                   // Реультат инфляции еда
        float inflation_food_percent;
        inflation_food_percent = inflation_percent * Config::FOOD_INFLATION_COEF;
        person.spents_food = person.spents_food * (1.00f + inflation_food_percent);    
    }

    void inf_medicines(Person& person) {                                                             // Реультат инфляции лекартства
        float inflation_medicines_percent;
        inflation_medicines_percent = inflation_percent * Config::MEDICINES_INFLATION_COEF;
        person.spents_medicines = person.spents_medicines * (1.00f + inflation_medicines_percent);           
    }
};

class Hospital {
public:

    void medical_examination(Person& person) {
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

void Person::disease(Hospital& hospital) {                                          // Заболевание (шанс)
    if (random.chance(Config::CHANCE_DISEASE)) {
        int i = random.random_index(Config::sickness_name.size());

        std::string  debuff_name = Config::sickness_name[i];
        int       debuff      = Config::sickness[debuff_name];

        if (debuff <= health) {
            improving_health(-debuff);
        }
        else {
            health = 0;
        }
    }
}
void Person::treatment(Hospital& hospital)  {                                         // Лечение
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

    void bank_percents(Person& person) {                                              // Начисление процентов за месяц //
        float percent = Config::BASE_BANK_PERCENT;
        if (person.month_spent >= Config::SPEND_BONUS_THRESHOLD) {
            percent += Config::SPEND_BONUS_PERCENT;
        }
        person.bank_money += static_cast<RUB>(person.bank_money * percent / 12);
    }

private:

};

class Tax {
public:

    RUB ndfl_debt(Person& person) {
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
};

class Work {
    Random random;
public:

    void find_work_better(Person& person) {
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

    void find_second_work(Person& person) {
        person.kind_work2 = random.random_index(Config::count_works2);
    }

    void receive_salary(Person& person, Tax& tax) {
        if (person.kind_work1) {
            RUB salary = Config::works1[person.kind_work1];                             /* Проверка на переход на новый уровень НДФЛ для первого работодателя */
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
        }
        if (person.kind_work2) {
            RUB salary = Config::works2[person.kind_work2];                             /* Проверка на переход на новый уровень НДФЛ для второго работодателя */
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

void simulation(Person person[], Animal animal[], World& world, Bank& bank, Tax& tax, Hospital& hospital, Work& work) {

    for (int year = 2026; year <= Config::END_YEAR; ++year) {

        world.set_inflation();

        for (int month = 1; month <= 12; ++month) {

            for (int i = 0; i < n; i++) {
                if (person[i].alive) {

                    work.find_work_better(person[i]);
                    if (!person[i].kind_work2) {
                        work.find_second_work(person[i]);
                    }

                    work.receive_salary(person[i], tax);

                    person[i].disease(hospital);
                    person[i].treatment(hospital);

                    person[i].nutritional_composition();

                    world.inflations(person[i]);

                    person[i].do_shopping_food();
                    person[i].do_shoppind_medecine();

                    person[i].do_shopping_animal(animal[i]);
                    person[i].do_shopping_animal_food(animal[i]);

                    // Банковские операции
                    bank.save_to_bank(person[i]);
                    bank.bank_percents(person[i]);

                    // Ежемесячные сбросы
                    person[i].month_spent = 0;
                }
            }
            if (year == Config::END_YEAR && month == Config::END_MONTH) {
                break;
            }
        }

        for (int i = 0; i < n; i++) {

            person[i].bank_debt += tax.ndfl_debt(person[i]);

            person[i].year_salary_work1 = 0;
            person[i].year_salary_work2 = 0;
            person[i].year_tax_work1 = 0;
            person[i].year_tax_work2 = 0;
            person[i].NDFL_level_work1 = 1;
            person[i].NDFL_level_work2 = 1;
        }
    }
    for (int i = 0; i < n; i++) {
        person[i].print_report();
    }
}

Person Alice(
    "Alice",            // name
    0,                  // var
    100'000,             // money
    50'000              // safety_pillow
);

Person Bob(
    "Bob",              // name
    1,                  // var
    100'000,             // money
    20'000              // safety_pillow
);

Animal Alice_animal;
Animal Bob_animal;

Person Persons[2] = {Alice, Bob};
Animal Animals[2] = {Alice_animal, Bob_animal};

World world;
Bank bank;
Tax tax;
Hospital hospital;
Work work;




int main() {

    Config::array_h();

    simulation(Persons, Animals, world, bank, tax, hospital, work);
}
