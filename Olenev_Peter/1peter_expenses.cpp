#include "struct_peter.h"
#include "struct_world.h"
#include "struct_time.h"
#include "struct_agama.h"


extern Person peter;
extern World world;
extern Time time;
extern Pet agama;

void birthday(const MONTHES birthday_month, 
              const RUB expenses, 
              const MP mental_bonus,
              const std::string& person)
{
    if (time.month != birthday_month) {
        return;
    }

    peter.month_expenses_birthdays += expenses;
    peter.month_expenses_on_entertainment += expenses;
    peter_add_mental(mental_bonus, person);
}


void birthdays()
{
    birthday(
        peter.birthday_month,
        peter.birthday_expenses,
        peter.birthday_mental_bonus,
        "день рождения Петра"
    );
    birthday(
        world.birthday_month_mother,
        world.birthday_expenses_mother,
        world.birthday_mental_bonus,
        "день рождения мамы"
    );
    birthday(
        world.birthday_month_father,
        world.birthday_expenses_father,
        world.birthday_mental_bonus,
        "день рождения папы"
    );

    if (peter.girlfriend) {
        birthday(
            world.birthday_month_girlfriend,
            world.birthday_expenses_girlfriend,
            world.birthday_mental_bonus,
            "день рождения девушки"
        );
    }
    if (peter.married) {
        birthday(
            world.birthday_month_wife,
            world.birthday_expenses_wife,
            world.birthday_mental_bonus,
            "день рождения жены"
        );
    }
    if (peter.childs >= 1) {
        birthday(
            world.birthday_month_first_child,
            world.birthday_expenses_first_child,
            world.birthday_mental_bonus,
            "день рождения первого ребёнка"
        );
    }
    if (peter.childs >= 2) {
        birthday(
            world.birthday_month_second_child,
            world.birthday_expenses_second_child,
            world.birthday_mental_bonus,
            "день рождения второго ребёнка"
        );
    }
}


void peter_food()
{
    if (peter.girlfriend == false 
        && peter.married == false
        && peter.dependent_childs == 0) {
        peter.month_expenses_on_food = static_cast<RUB>(
        world.expenses_food_one_person * double_number_generator(0.9, 1.1)
        );
    }
    else if (peter.dependent_childs == 0) {
        peter.month_expenses_on_food = static_cast<RUB>(
        world.expenses_food_with_partner * double_number_generator(0.9, 1.1)
        );
    }
    else if (peter.dependent_childs == 1) {
        peter.month_expenses_on_food = static_cast<RUB>(
        world.expenses_food_with_one_child * double_number_generator(0.9, 1.1)
        );
    }
    else {
        peter.month_expenses_on_food = static_cast<RUB>(
        world.expenses_food_with_two_childs * double_number_generator(0.9, 1.1)
        );
    }
}


void peter_entertainment()
{
    birthdays();
    if (peter.age < 35) {
        int k = int_number_generator(2, 4);
        peter.month_expenses_playing_airsoft = static_cast<RUB>(
        world.expenses_playing_airsoft * k
        * double_number_generator(0.9, 1.1)
        );
        peter.month_expenses_on_entertainment += peter.month_expenses_playing_airsoft;
        peter_add_mental(k, "страйкбол");
    }

    if (peter.girlfriend) {
        int k = int_number_generator(2, 4);
        peter_add_mental(k, "свидания с девушкой");
        peter.month_expenses_dating = static_cast<RUB>(
        world.expenses_dating * k
        * double_number_generator(0.9, 1.1)
        );
        peter.month_expenses_on_entertainment += peter.month_expenses_dating;
    }

    if (peter.married) {
        int k = int_number_generator(1, 4);
        peter_add_mental(k, "свидания с женой");
        peter.month_expenses_dating = static_cast<RUB>(
        world.expenses_dating * k
        * double_number_generator(0.9, 1.1)
        );
        peter.month_expenses_on_entertainment += peter.month_expenses_dating;
    }

    if (peter.dependent_childs > 0) {
        int k = int_number_generator(2, 6);
        peter_add_mental(k, "развлечения с детьми");
        peter.month_expenses_chids_entertainment = static_cast<RUB>(
        world.chids_entertainment * peter.dependent_childs * k
        * double_number_generator(0.9, 1.1)
        );
        peter.month_expenses_on_entertainment += peter.month_expenses_chids_entertainment;
    }
}


void peter_month_expenses()
{
    RUB expenses = peter.month_expenses_on_food
        + peter.month_expenses_on_healing
        + peter.month_expenses_on_entertainment;
    if (peter.cash < expenses) {
        RUB help = expenses - peter.cash;
        peter.cash += help;
        peter.month_income += help;
        peter.month_parent_help += help;
    }
    peter.cash -= expenses;
    peter.month_expenses += expenses;
}


void peter_agama()
{

    if (!peter.agama and peter.flat) {
        agama.active = true;
        peter.agama_months_left = world.agama_lifespan_months;
        peter.month_expenses_on_entertainment += world.agama_purchase_cost;
        peter_add_mental(8, "покупка домашней агамы");
    }

    if (peter.agama) {
        if (peter.agama_months_left == 0) {
            agama.active = false;
            peter.month_agama_died = true;
            peter_remove_mental(10, "смерть домашней агамы");
        }
        else {
            peter.month_expenses_on_entertainment = world.agama_month_cost;
            --peter.agama_months_left;
            peter_add_mental(1, "домашняя агама");
        }
    }
}


void peter_car()
{
    if (!peter.car and peter.flat and peter.cash > world.car_purchase_cost) {
        peter.car = true;
        peter.car_months = 0;
        peter.month_expenses += world.car_purchase_cost;
        peter_add_mental(8, "покупка машины");
    }

    if (peter.car) {
        if (peter.car_months >= world.car_replacement_months) {
            peter.car_months = 0;
            peter.month_expenses += world.car_purchase_cost;
            peter_add_mental(5, "замена машины");
        }
        ++peter.car_months;
        peter.month_expenses = world.car_month_cost;
    }
    if (time.month == 12) {
        peter.month_expenses += world.car_annual_casco;
        peter.month_expenses += world.car_annual_osago;
        peter.month_expenses += world.car_tax;
    }
}

void peter_flat()
{
    if (time.month == 12) {
        for (const Flat& flat : peter.flats) {
            peter.month_expenses += static_cast<RUB>((flat.quad_meters-10*flat.room_count) * 
                                                      world.tax_cost_per_quad_meter / 10000);
            peter.month_expenses += static_cast<RUB>(flat.quad_meters * world.factor_tax_cost_indexation);
        }
    }
    
}