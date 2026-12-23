#include <iostream>
#include <stdio.h>
#include <random>
#include <string>
#include <unordered_map>
#include <ranges>

using RUB = unsigned long int;
using HEALTH = unsigned int;

namespace Config {
    // Дата
    constexpr int END_MONTH = 7;
    constexpr int END_YEAR  = 2036;
    // Банк
    constexpr float BASE_BANK_PERCENT       = 0.10;
    constexpr float SPEND_BONUS_PERCENT     = 0.07;
    constexpr RUB   SPEND_BONUS_THRESHOLD   = 5'000;
    // Интерес (границы)
    constexpr float INTEREST_HIGH   = 0.10;
    constexpr float INTEREST_MEDIUM = 0.30;
    constexpr float INTEREST_LOW    = 0.50;
    // Интерес (шансы)
    constexpr int CHANCE_MEDIUM = 50; // %
    constexpr int CHANCE_LOW    = 10; // %
    // Животное
    constexpr float CHANCE_NEW_OWNER = 50; // %
}

class random_int;
class World;
class Person;
class Animal;
class Bank;

class random_int {
    std::mt19937 gen_;
public:

    random_int() : gen_(std::random_device{}()) {}                              // Случайное число

    RUB integerRUB(RUB low, RUB upp) {
        return std::uniform_int_distribution<RUB>(low, upp)(gen_);              // Случайное число в пределах
    }

    bool chance(int percent) {
        return std::uniform_int_distribution<int>(1, 100)(gen_) <= percent;     // Cлучайное число в процентах шанса
    }
};

class Person {
    random_int r_int;
public:

    // Имя
    std::string name = "";

    // Вариант развития
    bool var;

    // Состояние 
    bool alive = true;
    HEALTH health = 100;

    // Деньги
    RUB money;
    RUB safety_pillow;
    RUB bank_money  = 0;
    RUB month_spent = 0;

    // Доходы
    RUB salary = 10'000;

    // Обязательные траты
    RUB spents_food         = 8'000;
    RUB spents_health       = 0;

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

    void receive_salary() {                                 // Зарплата //
        earn(salary);
    }

    void do_shopping_food() {                               // Покупка еды 
        if (spents_food) {
            spend(spents_food);
        }
    }

    void do_shopping_animal(Animal& animal);                              // Покупка животного 
    void do_shopping_animal_food(Animal& animal);                         // Покупка еды для животного 

    void print_report() const {                                         // Сводка результатов 
        if (!alive) {
            printf("-----"); std::cout << name;; printf("-----\n");
            printf("You are bankrupt :(\n");
            return;
        }

        printf("-----"); std::cout << name;; printf("-----\n");
        printf("My money         : %lu\n", money);
        printf("My money in bank : %lu\n", bank_money);
        printf("Total            : %lu\n", money + bank_money);

        if (is_animal) {
            printf("You have an animal\n");
        }
        printf("\n");
    }

private:

    bool interested_in(const RUB cost) {                                     // Интерес в покупке //

        if (!alive) {
            return false;
        }

        if (bank_money+money == 0) {
            return false;
        }

        float interest = static_cast<float>(cost) / static_cast<float>(bank_money+money);

        if (interest <= Config::INTEREST_HIGH) {
            return true;
        }
        else if (interest <= Config::INTEREST_MEDIUM) {
            if (r_int.chance(Config::CHANCE_MEDIUM)) {
                return true;
            }
            else {
                return false;
            }
        }
        else if (interest <= Config::INTEREST_LOW) {
            if (r_int.chance(Config::CHANCE_LOW)) {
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
};

class Animal {
public:
    random_int r_int;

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
        if (r_int.chance(Config::CHANCE_NEW_OWNER)) {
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
public:
    // Добавить болезни!
    std::unordered_map<std::string, int> sickness = {
    { "ill", 1 },
    { "oll", 2 },
    { "all", 3 }
    };

    std::vector<std::string> sickness_name;

    void array() {
        for (const auto& key : sickness | std::views::keys) {
            sickness_name.push_back(key);
        }
    }












    float inflation_food = 1.0;

    void inflations(Person person[]) {
        inf_food(person);
    }

private:
    void inf_food(Person person[]) {                                                // Реультат инфляции  (Реализовывается)
        
        
        for (int i = 0; i <= 1; i++) {
            person[i].spents_food = person[i].spents_food * inflation_food;               // и т.д.
        }
    }
};

class Bank {
public:
        
    void save_to_bank(Person person) {                                               // Накопление в банк //
        if (person.money > person.safety_pillow) {
            RUB transfer = person.money - person.safety_pillow;
            person.money -= transfer;
            person.bank_money += transfer;
        }
    }

    void bank_percents(Person person) {                                              // Начисление процентов за месяц //
        float percent = Config::BASE_BANK_PERCENT;
        if (person.month_spent >= Config::SPEND_BONUS_THRESHOLD) {
            percent += Config::SPEND_BONUS_PERCENT;
        }
        person.bank_money += static_cast<RUB>(person.bank_money * percent / 12);
    }

private:

};

void simulation(Person person[], Animal animal[], World world, Bank bank) {

    world.array();

    for (int year = 2026; year <= Config::END_YEAR; ++year) {
        for (int month = 1; month <= 12; ++month) {
            for (int i = 0; i <= 1; i++) {
                if (!person[i].alive) {
                    person[i].print_report();
                    break;
                }

                world.inflations(person);

                person[i].receive_salary();

                person[i].do_shopping_food();

                person[i].do_shopping_animal(animal[i]);
                person[i].do_shopping_animal_food(animal[i]);

                // Банковские операции
                bank.save_to_bank(person[i]);
                bank.bank_percents(person[i]);

                // Ежемесячные сбросы
                person[i].month_spent = 0;

                if (year == Config::END_YEAR && month == Config::END_MONTH) {
                    person[i].print_report();
                }
            }
        }
    }
}

Person Alice(
    "Alice",            // name
    0,                  // var
    50'000,             // money
    50'000              // safety_pillow
);

Person Bob(
    "Bob",              // name
    1,                  // var
    50'000,             // money
    20'000              // safety_pillow
);

Animal Alice_animal;
Animal Bob_animal;

Person Persons[2] = {Alice, Bob};
Animal Animals[2] = {Alice_animal, Bob_animal};

World world;
Bank bank;


int main() {
    simulation(Persons, Animals, world, bank);
}
