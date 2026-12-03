
#include <stdio.h>
#include <random>
#include <iostream>
#include <cmath>
#include <algorithm>
#include <string>


std::random_device rd;
std::mt19937 gen(rd());
using RUB = unsigned long long int;
using percent = double;
struct Bank;
struct Pet;
struct Person;
struct Nutrition;
struct Hobby;





struct Country
{
    double inflation_rate;
    percent inflation_percent;
    percent interest_rate;
    percent deposite_input;

};




struct Person
{
    RUB cash;
    RUB salary;
    RUB second_salary;
    RUB black_salary;
    RUB black_second_salary;
    RUB full_salary = salary + second_salary;
    bool second_work_flag;

    //RUB savings;

    RUB food_expenses;
    RUB gym_cost;
    RUB base_health_expenses;
    RUB health_expenses;
    RUB psychologist_cost;
    RUB qualification_cost;

    RUB health_cash;

    bool financial_condition;
    Bank* mortgage_bank = nullptr;
    Bank* deposit_bank = nullptr;
    Nutrition* nutrition = nullptr;
    bool mortage_flag;
    bool mortgage_want_flag;
    bool mortage_end;
    std::string type_mortage;
    bool deposite_want_flag;
    bool property_paid;


    int stress_point;
    int lack_money;
    bool have_pet;
    Pet* my_pet = nullptr;
    //int energy;

    int qualification_rate;
    int education_month_number;
    bool education_flag;
    int education_time;

    int book_skill;
    bool hobby_flag;
    Hobby* hobby = nullptr;

    bool vegan_flag;
    int discipline;
    double weight;
    int calories_norm;
    int protein_norm;
    bool diet_flag;
    bool gym_flag;
    int base_calories_norm;


    int flat_number;


    void freelance(){
        cash += salary*0.3;
        stress_point += 14;
    }


    void pay(const RUB sum){
        if(cash >= sum){
            cash -= sum;
        }
        else{
            freelance();
            lack_money += 1;
            if(cash>=sum){
                cash -= sum;
            }
            else{
                printf("malo money");
            }

        }

    }

};

struct Flat
{
    RUB rent_expenses;
    RUB summer_utilities;
    RUB winter_utilities;
    RUB start;
    RUB repair_expences;
    RUB medium_repair_expences;
    RUB flat_price;

    void repair()
    {
        std::uniform_int_distribution<int> probab_repair(1,20);
        std::uniform_real_distribution<double> importance_rate(0.8,2);
        if(probab_repair(gen) == 19){
            repair_expences = std::lround(medium_repair_expences*importance_rate(gen));
        }
        else{
            repair_expences = 0;
        }
    }
};


struct Pet
{
    std::string type;
    int age;
    int hungry;
    int happy;
    int health;
    int angry;
    bool live;
    RUB food;
    RUB vet;
    RUB toys;


    void init_pet()
    {
        age = 0;
        hungry = 0;
        std::uniform_int_distribution<int> ang(0,100);
        if(type == "cat"){
            angry = ang(gen) +10;
            if(angry >100){
                angry = 100;
            }
            hungry = 20;
            health = 100;
            happy = 40;
            live = true;
            food = 5000;
            vet = 8000;
            toys = 2500;
        }
        if(type == "dog"){
            angry = ang(gen);
            hungry = 30;
            health = 100;
            happy = 60;
            live = true;
            food = 6000;
            vet = 8000;
            toys = 1000;
        }

    }


    void feed(Person &person){

            if (person.cash >= food){
                person.pay(food);
                hungry -= 40;
                angry -= 10;
                if(person.stress_point <0){
                    person.stress_point = 0;
                }
                if (hungry < 0){
                    hungry = 0;
                }
                if (angry < 0){
                    angry = 0;
                }
                happy += 10;
                if (happy > 100) happy = 100;
            }
            else{
                if(type == "cat"){
                    hungry += 10;
                    happy -= 15;
                    angry += 5;
                }
                if(type == "dog"){
                    hungry += 12;
                    happy -= 20;
                }

            }
        }


        void agression(Person &person)
        {
            if (angry > 100) angry = 100;
            if (angry < 0) angry = 0;
            std::uniform_int_distribution<int> agr(angry,100);
            int agressive_beh = agr(gen);
            if(angry >= 50 and agressive_beh >= 70){
                if(type == "cat"){
                    happy += 7;
                    angry -= 3;
                    person.stress_point += 4; //кот царапается
                }
                if(type == "dog"){
                    happy -= 2;
                    health -= 8;
                    hungry += 5;
                    if (person.cash >= 1500) {
                        person.pay(1500);
                    }
                    else {
                        person.stress_point += 20;
                    }            //собака кого-то укусила
                }
            }
        }



        void play(Person &person)
        {
            if(type == "cat"){
                if(angry < 60){
                    if(person.cash >= toys and person.financial_condition == true){
                        person.pay(toys);
                        happy += 15;
                        angry -= 10;
                        if (happy > 100){
                            happy = 100;
                        }
                        if (angry < 0){
                            angry = 0;
                        }
                        person.stress_point -= 6;
                        if(person.stress_point < 0){
                            person.stress_point = 0;
                        }
                    }
                    else{
                        happy += 10;
                        angry -= 4;
                        if (happy > 100){
                            happy = 100;
                        }
                        if (angry < 0){
                            angry = 0;
                        }
                        person.stress_point -= 2;
                        if(person.stress_point < 0){
                            person.stress_point = 0;
                        }
                    }
                }
            }
            if(type == "dog"){
                if(person.stress_point < 30){
                    hungry += 5;
                    angry -= 10;
                    happy += 20;
                }
                else{
                    hungry += 5;
                    angry -= 5;
                    happy += 10;
                }
                person.stress_point -= 6;
                if(person.stress_point < 0){
                    person.stress_point = 0;
                }
                if (happy > 100){
                    happy = 100;
                }
                if (angry < 0){
                    angry = 0;
                }
                if(hungry > 100){
                    hungry = 100;
                }


            }
        }


        void ill()
        {
            if(hungry > 100){
                hungry = 100;
            }
            if (happy < 0){
                happy = 0;
            }
            std::uniform_int_distribution<int> il(hungry,100);
            std::uniform_int_distribution<int> hap(0,happy);
            int hungry_problem = il(gen);
            int happy_problem = hap(gen);

            if(hungry_problem >= 85 and hungry > 50){
                health -= 5;
            }
            if(happy_problem <= 5 and happy < 40){
                health -= 1;
            }
        }


        void vet_doc(Person &person){
            if(health < 60){
                if(person.cash >= vet){
                    person.pay(vet);
                    agression(person);
                    health += 15;
                    happy -= 5;
                }
            }
            if(health < 30){
                if(person.cash >= vet){
                    person.pay(vet);
                    health += 5; //доп лечение
                }
            }

        }


        void pet_change(const int month)
        {
            if (not live) return;

            if(month == 3){
                age++;
            }

            hungry += 20;
            health -= (age-2);
            if (hungry > 100){
                hungry = 100;
            }

            if(hungry>= 60){
                if(type == "cat"){
                    angry += 10;
                    happy -= 10;
                }
                if(type == "dog"){
                    angry += 15;
                    happy -= 10;
                }
            }
            if (angry > 100){
                angry = 100;
            }
            if (happy < 0){
                happy = 0;
            }

        }


        void check_death(Person &person)
        {
            if (health <= 0 or hungry >= 100) {
                live = false;
                person.stress_point += 50;
                printf("Pet died:(\n");
            }
        }


        void bad_behavior(Flat &flat, Person &person){
            std::uniform_int_distribution<int> ran(0,100);
            int chance = ran(gen);
            if((angry > 70 or happy < 50) and chance <= 5){
               if(type == "cat"){
                    if(person.cash >= flat.repair_expences){
                        person.pay(flat.repair_expences);
                        angry -= 5;
                        happy += 25;
                        if (angry < 0){
                            angry = 0;
                        }
                        if (happy > 100){
                            happy = 100;
                        }

                    }
                }
                if(type == "dog"){
                    if(person.cash >= flat.repair_expences*2){
                        person.pay(flat.repair_expences*2);
                        angry -= 10;
                        happy += 10;
                        if (angry < 0){
                            angry = 0;
                        }
                        if (happy > 100){
                            happy = 100;
                        }
                    }
                }
            }
        }


        void pet_trained(Person &person){
            if(person.financial_condition == true and angry > 40){
                if(person.cash >= 3000){
                    person.pay(3000);
                    if(type == "cat"){
                        std::uniform_int_distribution<int> chan(1,10);
                        int chance = chan(gen);
                        if(chance == 2){
                            agression(person);
                        }
                        angry -= 8;
                        if(angry<0){
                            angry = 0;
                        }
                    }
                    else{
                        angry -= 6;
                        happy += 2;
                        if(angry<0){
                            angry = 0;
                        }
                        if(happy>100){
                            happy = 100;
                        }
                }
            }
        }
    }



    void pet_live(Person &person, Flat &flat, const int month)
    {
        if(person.have_pet == true){
            if (not live) {
                return;
            }

            pet_change(month);
            feed(person);
            ill();
            vet_doc(person);
            play(person);
            agression(person);
            bad_behavior(flat, person);
            pet_trained(person);
            check_death(person);
        }
    }





};


struct Product
{
    RUB price;
    int calories;
    int protein;
    int fat;
    int carbs;
    int number;

};


struct Nutrition
{
    Product meat;
    Product milk;
    Product vegetable;
    Product pasta;
    Product sweets;
    Product soya;
    RUB nutritionist_cost = 4000;


    long int full_calories = 0;
    int full_protein;
    int full_fat;
    int full_carbs;
    int dop_protein;
    int prop;

    void init_products(Person &person){
        meat.price = 450;
        meat.calories = 2000;
        meat.fat = 110;
        meat.carbs = 0;
        meat.protein = 200;
        meat.number = 0;

        milk.price = 70;
        milk.calories = 550;
        milk.fat = 25;
        milk.carbs = 0;
        milk.protein = 30;
        milk.number = 0;

        vegetable.price = 300;
        vegetable.calories = 400;
        vegetable.fat = 5;
        vegetable.carbs = 60;
        vegetable.protein = 20;
        vegetable.number = 0;

        pasta.price = 100;
        pasta.calories = 1300;
        pasta.fat = 10;
        pasta.carbs = 300;
        pasta.protein = 50;
        pasta.number = 0;

        soya.price = 120;
        soya.calories = 800;
        soya.fat = 20;
        soya.carbs = 40;
        soya.protein = 100;
        soya.number = 0;

        sweets.price = 700;
        sweets.calories = 1200;
        sweets.fat = 80;
        sweets.carbs = 100;
        sweets.protein = 10; //200 грамм
        sweets.number = 0;

    }

    void stress(Person &person)
    {
        std::uniform_int_distribution<int> chan(1,10);
        int chance = chan(gen);

        if(person.stress_point >= 40 or person.discipline < 10){
            if(chance == 1){
                if(person.cash >= sweets.price){
                    person.pay(sweets.price);
                    full_calories += sweets.calories;
                    full_carbs += sweets.carbs;
                    full_fat += sweets.fat;
                    full_protein += sweets.protein;
                    person.stress_point -= 2;
                }
                else{
                    person.stress_point += 5;
                }
            }
        }
    }


    void buy_products(Person &person)
    {
        int protein_month_norm = 30*person.protein_norm;
        long int calories_month_norm = 30*person.calories_norm;
        if(person.gym_flag == true){
            calories_month_norm += 3000;
        }
        int iterations = 0;
        while (true)
        {
            int old_calories = full_calories;
            if(person.vegan_flag == false){
                if(meat.number < std::lround((0.5*protein_month_norm)/meat.protein + dop_protein)){
                    if(person.cash >= meat.price){
                        person.pay(meat.price);
                        full_calories += meat.calories;
                        full_carbs += meat.carbs;
                        full_fat += meat.fat;
                        full_protein += meat.protein;
                        meat.number ++;
                    }
                }
            }
            else{
                if(soya.number < std::lround((0.6*protein_month_norm)/soya.protein + dop_protein)){
                    if(person.cash >= soya.price){
                        person.pay(soya.price);
                        full_calories += soya.calories;
                        full_carbs += soya.carbs;
                        full_fat += soya.fat;
                        full_protein += soya.protein;
                        soya.number ++;

                    }
                }
            }



            if((full_calories + vegetable.calories) < calories_month_norm){
                if(person.cash >= vegetable.price){
                    person.pay(vegetable.price);
                    full_calories += vegetable.calories;
                    full_carbs += vegetable.carbs;
                    full_fat += vegetable.fat;
                    full_protein += vegetable.protein;
                    vegetable.number ++;
                }
                else{
                    if(person.cash >= pasta.price){
                    person.pay(pasta.price);
                    full_calories += pasta.calories;
                    full_carbs += pasta.carbs;
                    full_fat += pasta.fat;
                    full_protein += pasta.protein;
                    pasta.number ++;
                    }
                }
            }



            if(calories_month_norm < (pasta.calories + full_calories)and (pasta.number - prop) <= vegetable.number){
                if(person.cash >= pasta.price){
                    person.pay(pasta.price);
                    full_calories += pasta.calories;
                    full_carbs += pasta.carbs;
                    full_fat += pasta.fat;
                    full_protein += pasta.protein;
                    pasta.number ++;
                }
            }


            if(calories_month_norm < (full_calories + milk.calories)){
                if(person.cash >= milk.price){
                    person.pay(milk.price);
                    full_calories += milk.calories;
                    full_carbs += milk.carbs;
                    full_fat += milk.fat;
                    full_protein += milk.protein;
                    milk.number ++;
                }
                else{
                    break;
                }

            }

            if(calories_month_norm < (full_calories + sweets.calories) and person.diet_flag == false and sweets.number<1){
                if(person.cash >= pasta.price){
                    person.pay(sweets.price);
                    full_calories += sweets.calories;
                    full_carbs += sweets.carbs;
                    full_fat += sweets.fat;
                    full_protein += sweets.protein;
                    sweets.number ++;
                }
            }

            if (full_calories >= calories_month_norm) {
                break;
            }
            if (full_calories == old_calories) {
                break;
            }




        }

    }




    void weight_change(Person &person){
        int calories_month_norm = 30 * person.base_calories_norm;
        if(person.gym_flag == true){
            calories_month_norm += 3000;
            person.gym_flag = false;
        }

        double diff = full_calories - calories_month_norm;

        person.weight += diff / 7700.0;

    }







    void health_weight(Person &person)
    {

    if(person.weight < -5){
        person.health_expenses = person.base_health_expenses + 1000;
        person.stress_point += 10;
    }
    // Если сильный перебор
    else if(person.weight > 10){
        person.health_expenses = person.base_health_expenses + 1500;
        person.stress_point += 5;
    }

    else {
        person.health_expenses = person.base_health_expenses;
    }
    }


    void nutritionist(Person &person)
    {


        if(person.cash >= nutritionist_cost and (person.weight > 2.0 or person.weight < -2.0)){
            person.pay(nutritionist_cost);
            person.stress_point -= 1;
            person.diet_flag = true;

            if(person.weight > 2.0){
                person.calories_norm = person.base_calories_norm - 450;
                dop_protein = 3;
                prop = 2;
            }
            else if(person.weight < -2.0){
                person.calories_norm = person.base_calories_norm + 500;
                dop_protein = 1;
                prop = 0;
            }
        }
        else if(person.weight >= -2.0 and person.weight <= 2.0){
            person.calories_norm = person.base_calories_norm;
            dop_protein = 0;
            prop = 1;
            person.diet_flag = false;
        }
    }


    void want_vegan(Person &person)
    {
    std::uniform_int_distribution<int> chance(1, 100);
    int event = chance(gen);

    if(person.vegan_flag == false and person.stress_point > 50){
        if(event <= 10){
            person.vegan_flag = true;
            person.stress_point -= 10;
            if(person.stress_point < 0) person.stress_point = 0;
        }
    }
    else if(person.vegan_flag == true){
        person.stress_point -= 1;
        if(event <= 2){
            person.vegan_flag = false;
        }
    }
    }


     void healthyu_food(Person &person)
    {
        nutritionist(person);
        buy_products(person);
        stress(person);
        weight_change(person);
        health_weight(person);
        want_vegan(person);
        full_calories = 0;
        full_protein = 0;
        full_fat = 0;
        full_carbs = 0;
    }


};


struct Hobby
{
    int level;
    std::string type; //films, books, basketbol paint
    int money_from_hobby;
    RUB cost;
    int stress_low;
    bool skill_flag;
    int contest_cost = 1000;


    void init_hobby(Person &person){
        if(type == "books"){
            level = 1;
            cost = 1000;
            stress_low = 1;
        }
        else{
            if(type == "films"){
            level = 1;
            cost = 500;
            stress_low = 2;
            }
            else{
                if(type == "basketbol"){
                    level = 1;
                    cost = 3000;
                    stress_low = 2;
                    person.base_health_expenses -= 500;
                }
                else{
                   if(type == "paint"){
                    level = 1;
                    cost = 4000;
                    stress_low = 2;
                   }
                }
            }
        }
    }


    void do_hobby(Person &person, const int month){
        if(person.stress_point>40){
            std::uniform_int_distribution<int> chan(1,10);
            int chance = chan(gen);
            if(chance == 2){
                return;
            }
        }
        if(person.financial_condition == true){
            if(person.cash>= cost){
                person.pay(cost);
                if(month % 2 == 0){
                    level += 1;
                }
                person.stress_point -= stress_low;
                if(person.stress_point<0){
                    person.stress_point = 0;
                }
            }

        }
    }


    void spesial_skill_open(){
        if(level > 8 and skill_flag == false){
            skill_flag = true;
        }
    }


    void paint_contest(Person &person,const int month){

        if(person.cash >= contest_cost){
            if(month % 3 == 0){
                person.pay(contest_cost);
                person.stress_point += 5;

                std::uniform_int_distribution<int> chanc(level*2,120);
                int chance = chanc(gen);
                if(chance > 110){
                    person.cash += contest_cost*50;
                    person.stress_point -= 10;
                }

            }
        }
    }

    void travm(Person &person){
        std::uniform_int_distribution<int> chanc(0,level*3);
        int chance = chanc(gen);
        if(chance <= 3){
            if(person.cash>= person.health_expenses){
                person.pay(person.health_expenses);
            }
            else{
                person.stress_point += 3;
            }
        }
    }


    void health_body(Person &person){
        if((person.weight - 0.1) > 0){
            person.weight -= 0.1;
        }
        if((person.weight + 0.1) < 0){
            person.weight += 0.1;
        }
    }


    void spesial_skill(Person &person,const int month){
        if(skill_flag == true){
            if(type == "books" and person.book_skill == 0){
                person.book_skill = 1;
            }
            else{
                if(type == "films"){
                    person.stress_point -= 1;
                }
                else{
                    if(type == "paint"){
                        paint_contest(person, month);
                    }
                    else{
                        if(type == "basketbol"){
                            travm(person);
                            health_body(person);

                        }
                    }
                }
            }
        }
    }

    void change_hobby(Person &person)
    {
        std::uniform_int_distribution<int> chanc(1, 1000);
        int chance = chanc(gen);
        if (chance <= 5) {
            std::uniform_int_distribution<int> pick(1, 4);
            int new_hobby = pick(gen);
            std::string old_type = type;

            if (new_hobby == 1){
                type = "books";
            }
            if (new_hobby == 2){
                type = "films";
            }
            if (new_hobby == 3){
                type = "basketbol";
            }
            if (new_hobby == 4){
                type = "paint";
            }

            if (old_type == type){
                return;
            }

            level = 1;
            skill_flag = false;

            if (old_type == "books") {
                person.book_skill = 0;
            }

            init_hobby(person);
        }
    }


    void hobby(Person &person, const int month)
    {
        change_hobby(person);
        do_hobby(person, month);
        spesial_skill_open();
        spesial_skill(person, month);
    }


};



struct Bank
{
    percent interest_bank_rate;
    percent deposit_bank_rate;
    percent start_pay_percent;
    percent requirements_to_salary;
    int deposite_time;


    struct Mortgage
    {
        Bank* bank = nullptr;
        RUB mortgage_sum;
        percent mortgage_rate;
        RUB payment;
        RUB start_payment;
        RUB wanted_sum;
        int deposit_term;
        int start_month;
        int start_year;
        int total_month;
        RUB initial_sum;


        RUB annuity_payment(const int year,const int month)
        {
            printf("%d, %f, %llu\n", total_month,mortgage_rate,mortgage_sum);
            double month_rate_pow = std::pow((1+mortgage_rate/1200.0),total_month);
            RUB pay = std::lround(mortgage_sum*(((mortgage_rate/1200.0)*(month_rate_pow))/((month_rate_pow)-1)));
            printf("%d\n", pay);
            return std::lround(mortgage_sum*(((mortgage_rate/1200.0)*(month_rate_pow))/((month_rate_pow)-1)));
        }


        RUB diff_payment(const int year,const int month)
        {

            double body = double(initial_sum) / total_month;
            double percent = mortgage_sum * (mortgage_rate / 1200.0);
            return std::lround(body + percent);
        }


        bool requirements(const int year,const int month,Person &person,const RUB sum)
        {
            wanted_sum = sum;
            start_payment = std::lround(wanted_sum * ((bank->start_pay_percent)/100.0));
            mortgage_rate = bank->interest_bank_rate;
            mortgage_sum = wanted_sum - start_payment;
            total_month = (std::abs(9-month)+(2036-year)*12)-1;

            initial_sum = mortgage_sum;
            if(person.type_mortage == "an"){
                payment = annuity_payment(year,month);
            }
            if(person.type_mortage == "dif"){
                payment = diff_payment(year,month);
            }

            std::uniform_int_distribution<int> probability_approval(1,3);
            double approval_part = bank->requirements_to_salary/100.0;

            RUB total_cash = person.cash;
            if(person.deposit_bank != nullptr){
                total_cash += person.deposit_bank->deposit.deposite_bank_cash;
            }


            printf("%llu, %llu / %llu, %llu\n", total_cash, start_payment, std::lround((approval_part)*person.full_salary),payment);
            if(total_cash > start_payment and (approval_part)*person.full_salary > payment){
                return true;
            }

            if(approval_part*person.full_salary < payment and payment <(approval_part+0.15)*person.full_salary and total_cash > start_payment){
                if(not(probability_approval(gen) == 3)){
                    return true;
                }
                else{
                    return false;
                }
            }
            else{
                return false;
            }

        }


        void init_mortage(const int year,const int month, const RUB sum,Person &person)
        {
            wanted_sum = sum;
            start_month = month;
            start_year = year;
            person.mortage_flag = true;
            person.stress_point += 50;
            printf("mortage coming\n");
            person.flat_number += 1;


        }


        void alice_mortage(Person &person,const int year,const int month)
            {   if(person.mortage_flag == true and person.mortgage_bank != nullptr){

                    if(person.type_mortage == "dif"){
                        payment = diff_payment(year,month);
                    }
                    RUB percents = std::lround(mortgage_sum*mortgage_rate/1200.00);

                    if(person.type_mortage == "dif"){
                        percents = 0;
                    }

                    if(mortgage_sum > 0){
                        if(mortgage_sum > payment){
                            mortgage_sum -= (payment-percents);
                            person.pay(payment);
                            person.stress_point += 7;
                            //printf("pay %llu ", mortgage_sum);
                        }
                        else{
                            person.pay(mortgage_sum);
                            mortgage_sum = 0;
                        }
                    }
                    else{
                        printf("mortage closed\n");
                        person.mortage_flag = false;
                        person.mortage_end = true;
                    }
                }
            }


    };


    struct Deposite
    {
        Bank* bank = nullptr;
        percent deposit_rate;
        RUB deposite_bank_cash;
        bool actually_deposite = false;
        int actually_month = 0;

        void init_deposite(Person &person)
        {   if(person.deposite_want_flag == true and actually_deposite == false){
                deposit_rate = bank->deposit_bank_rate;
                RUB payment = std::lround(0.3*person.salary);
                deposite_bank_cash += payment;
                person.pay(payment);
                actually_deposite = true;
            }
        }


        void accrued()
        {
            deposite_bank_cash += (std::lround(deposite_bank_cash*deposit_rate/100)/12);
        }

        void upper(Person &person)
        {
            if(person.financial_condition == true){
                RUB pay = std::lround(0.1*person.salary);
                person.pay(pay);
                deposite_bank_cash += pay;
            }
        }


        bool need_end(Person &person)
        {
            if(person.financial_condition == false and person.second_work_flag == true){
                deposite_bank_cash -= (std::lround(deposite_bank_cash*deposit_rate/100)/12)*(actually_month+1);
                deposite_bank_cash += (std::lround(deposite_bank_cash*0.01)/12)*(actually_month+1);
                person.cash += deposite_bank_cash;
                deposite_bank_cash = 0;
                actually_deposite = false;
                actually_month = 0;
                return true;
            }
            return false;

        }


        void deposite_end(Person &person, Flat &flat)
        {
            if(not need_end(person)){
                if(actually_month >= bank->deposite_time and person.cash+deposite_bank_cash >= std::lround(0.2*flat.flat_price) and person.mortage_flag == false){
                    person.cash += deposite_bank_cash;
                    deposite_bank_cash = 0;
                    actually_deposite = false;
                    actually_month = 0;
                    return;
                }
                if(actually_month >= bank->deposite_time){
                    actually_month = 0;
                }
            }
        }


        void month_deposite(Person &person, Flat &flat)
        {
            if(actually_deposite == true){
                accrued();
                upper(person);
                actually_month ++;
                deposite_end(person,flat);
            }


        }


    };


    Mortgage mortgage;
    Deposite deposit;

    //Функции добавления банка для депозита и ипотеки
    void add_bank_mortgage()
    {
        mortgage.bank = this;
    }


    void add_bank_deposit()
    {
        deposit.bank = this;

    }

    // функция изменения условий банка
    double banks_salary_requirements_change()
    {
        if(interest_bank_rate <= 14.5){
            return interest_bank_rate * 5.3;
        }
        if(14.5 < interest_bank_rate && interest_bank_rate < 17){
            return interest_bank_rate * 5.6;
        }
        else{
            return interest_bank_rate * 6.8;
        }

    }

    double banks_start_pay_change()
    {
        if(interest_bank_rate <= 15){
            return 20 + (interest_bank_rate*2.0)/100.0 ;
        }
        else{
            return 20 - (interest_bank_rate*2.0)/100.0;
        }

    }

    void banks_change(Country &Russia)
    {
        std::uniform_real_distribution<double> interest_bank_rate_rand(Russia.interest_rate+0.3,Russia.interest_rate+3);
        std::uniform_real_distribution<double> deposit_rate_rand(Russia.deposite_input-2,Russia.deposite_input-0.1);

        deposit_bank_rate = deposit_rate_rand(gen);
        interest_bank_rate = interest_bank_rate_rand(gen);
        requirements_to_salary = banks_salary_requirements_change();
        start_pay_percent = banks_start_pay_change();
    }


};


struct Tax_system
{
    percent NDFL;
    percent upper_NDFL;
    RUB revenue_roof;
    percent property_tax;
    percent transport_tax;
    RUB tax_sum;


    int ndfl_sum(const RUB salary)
    {
        if(salary*12 <= revenue_roof){
            tax_sum += std::lround((NDFL/100.00)*salary);
            return std::lround((NDFL/100.00)*salary);
        }
        else{
            tax_sum += std::lround((NDFL/100.0)*salary+(((salary*12-revenue_roof))*(upper_NDFL/100.0)));
            return std::lround((NDFL/100.0)*salary+(((salary-revenue_roof/12))*(upper_NDFL/100.0)));
        }
    }


    void property_sum(Person &person, Flat &flat,const int month)
    {
        if(month == 12){
            if(person.flat_number > 0) {
                double rate = property_tax / 100.0;
                RUB tax = std::lround(flat.flat_price * rate);
                tax_sum += tax;
                person.pay(tax);

            }
        }

    }

    void alice_deduction(const int month, Person &person, Flat &flat)
    {
        if(month == 12){

            if(person.flat_number > 0 and person.property_paid == false){
                person.cash += 260000;
                person.property_paid = true;
            }


            if(person.health_cash > 0){
                RUB deduction = std::lround(person.health_cash * 0.13);
                person.cash += deduction;
                person.health_cash = 0;
            }


            if(person.education_flag == false and person.qualification_cost > 0){
                RUB edu_deduction = std::lround(person.qualification_cost * 0.13);
                person.cash += edu_deduction;
                person.qualification_cost = 0;
            }
        }

    }
};




struct Person alice;
struct Country Russia;
struct Flat flat;
struct Bank Alfa;
struct Bank VTB;
struct Bank sber;
struct Tax_system tax_system;







//ввод стартовых данных
void flat_init()
{
    flat.rent_expenses = 30000;
    flat.start = 20000;
    flat.summer_utilities = 6000;
    flat.winter_utilities = 10000;
    flat.medium_repair_expences = 3000;
    flat.flat_price = 8000000;

}


void alice_init()
{
    alice.cash = 40000;
    alice.black_salary = 90000;
    alice.base_health_expenses = 2500;
    alice.base_health_expenses = alice.base_health_expenses;
    alice.stress_point = 20;
    alice.mortage_flag = false;
    alice.financial_condition = true;
    alice.gym_cost = 2500;
    alice.psychologist_cost = 5000;
    alice.qualification_cost = 15000;
    alice.education_flag = false;
    alice.mortgage_want_flag = false;
    alice.type_mortage = "an";
    alice.deposit_bank = &sber;
    alice.mortage_end = false;
    alice.flat_number = 0;
    alice.have_pet = false;
    alice.weight = 0;
    alice.discipline = 0;
    alice.base_calories_norm = 1800;
    alice.calories_norm = alice.base_calories_norm;
    alice.protein_norm = 70;
    alice.vegan_flag = false;
    alice.nutrition = new Nutrition;
    alice.gym_flag = false;
    alice.property_paid = false;
    alice.book_skill = 0;
    alice.hobby_flag = false;

}


void country_init()
{
    Russia.inflation_rate = 1.0;
    Russia.inflation_percent = 7.0;
    Russia.interest_rate = 14.0;

}


void tax_system_init(){
    tax_system.NDFL = 13;
    tax_system.upper_NDFL = 15;
    tax_system.revenue_roof = 2400000;
    tax_system.property_tax = 0.15;
    tax_system.tax_sum = 0;

}


void banks_init()
{
    Alfa.deposit_bank_rate = Russia.deposite_input - 0.5;
    Alfa.interest_bank_rate = Russia.interest_rate + 1;
    Alfa.start_pay_percent = 20;
    Alfa.deposite_time = 4;

    VTB.deposit_bank_rate = Russia.deposite_input - 0.8;
    VTB.interest_bank_rate = Russia.interest_rate + 1.2;
    VTB.start_pay_percent = 20;
    VTB.deposite_time = 9;

    sber.deposit_bank_rate = Russia.deposite_input - 0.4;
    sber.interest_bank_rate = Russia.interest_rate + 0.8;
    sber.start_pay_percent = 20;
    sber.deposite_time = 6;

    Alfa.banks_change(Russia);
    sber.banks_change(Russia);
    VTB.banks_change(Russia);

}


// блок изменения страны/доходов
int inflation(int mean, double rate)
{
    return std::lround(mean*rate);
}

void alice_salary(const int year,const int month)
{
    if(year <= 2028 and month == 1){
    alice.black_salary += 25000;
    }

    if(year>2029 and month == 1 and not(year % 3 == 0)){
        alice.black_salary = alice.black_salary * 1.1;
    }

    alice.salary = alice.black_salary - tax_system.ndfl_sum(alice.black_salary);
    alice.cash += alice.salary;


}


// вторая работа
void alice_second_work_start(const int year,const int month)
{
    if(alice.lack_money >= 4 or alice.mortgage_want_flag == true){
        alice.second_work_flag = true;
        alice.second_salary = (alice.black_salary)/3 - tax_system.ndfl_sum((alice.black_salary)/3);
    }
}


void alice_second_salary(const int year,const int month){
    if(alice.second_work_flag == true){
        alice.stress_point += 8;
        alice.cash += alice.second_salary;
    }

}


void alice_full_salary()
{
    alice.full_salary = alice.salary + alice.second_salary;
}

void alice_education(const int month, const int year)
{
    if(month == 1){
        alice.qualification_cost = inflation(alice.qualification_cost,Russia.inflation_rate);
     }

    if((month == 6 and year % 5 ==0) or not(alice.education_time == 0)){
        std::uniform_real_distribution<double> level_education(1.05, 1.10);
        std::uniform_real_distribution<double> cost_rate(0.8, 2);
        double level = level_education(gen);
        int cost = std::lround(cost_rate(gen)*alice.qualification_cost);

        if(level <= 1.08 and alice.education_time == 0){
            alice.education_month_number = 2 - alice.book_skill;
            alice.pay(cost);
            alice.education_flag = true;
        }
        if(level > 1.08 and alice.education_time == 0){
            alice.education_month_number = 4-alice.book_skill;
            alice.pay(cost);
            alice.education_flag = true;
        }

        alice.education_time += 1;
        alice.stress_point += 10;
        if(alice.education_time > alice.education_month_number){
            alice.black_salary = std::lround(alice.black_salary * level);
            alice.education_time = 0;
            alice.education_flag = false;
        }
    }


}

void country_change(const int month){
    if(month == 1){
        std::uniform_real_distribution<double> inflation(5.0,9.0);
        std::uniform_real_distribution<double> interest_rate(13.0,17.0);

        Russia.inflation_percent = std::round(inflation(gen)*10)/10;
        Russia.interest_rate = std::round(interest_rate(gen)*10)/10;
        Russia.inflation_rate = 1 + Russia.inflation_percent/100;

    }

}





//функции связанные с банком

void alice_want_mortgage(){
    if(alice.cash >= std::lround(flat.flat_price*0.2)){
        alice.mortgage_want_flag = true;

    }

}

void alice_find_bank(const int year, const int month)
{
    if(alice.mortgage_want_flag == false or alice.mortage_flag == true or alice.mortage_end == true){
        return;
    }

    Bank* banks[] = {&Alfa, &VTB, &sber};
    Bank* target = banks[0];

    for (Bank* b : banks){
        b->add_bank_mortgage();

        if(b->interest_bank_rate < target->interest_bank_rate){
            target = b;
        }
    }

    if(target->mortgage.requirements(year,month,alice,flat.flat_price)){
        alice.mortgage_bank = target;
        alice.mortgage_bank->add_bank_mortgage();
        alice.mortgage_bank->mortgage.init_mortage(year,month,flat.flat_price,alice);
    }
    else{
        // если до желаемого банка немного, то идём учиться
        if(target->requirements_to_salary < alice.salary*1.1){
            if(alice.education_flag == false){
                alice_education(month,year);
            }
        }
    }


}


void alice_mortage(Person &person, const int year, const int month)
{
    if(person.mortage_flag == true and person.mortgage_bank != nullptr){
        person.mortgage_bank->mortgage.alice_mortage(person, year, month);
    }
}


void alice_want_deposite(){
    if(alice.financial_condition == true){
        alice.deposite_want_flag = true;
    }


}


void alice_find_deposite(){
    if(alice.deposite_want_flag == true){
        Bank* banks[] = {&Alfa, &VTB, &sber};
        Bank* target = banks[0];
        for (Bank *b : banks){
            b ->add_bank_deposit();
            if(b->deposit_bank_rate > target->deposit_bank_rate){
                target = b;
            }
        }
        alice.deposit_bank = target;
        alice.deposit_bank->add_bank_deposit();

    }
}


void alice_deposite(Person &person, Flat &flat){
    if(person.deposit_bank != nullptr){
        person.deposit_bank->deposit.init_deposite(person);
        person.deposit_bank->deposit.month_deposite(person, flat);
    }
}

// алиса прикидывает хватит ли ей имеющихся денег на жизнь


void cash_plans(){
        RUB mandatory_expenses;

        if(alice.mortage_flag == false){
            mandatory_expenses = alice.food_expenses + flat.rent_expenses;
        }
        else{
           mandatory_expenses = alice.mortgage_bank->mortgage.payment + alice.food_expenses;
        }

        if(mandatory_expenses*3> alice.cash){
            alice.financial_condition = false;
        }
        else{
            alice.financial_condition = true;
        }

}


// функции базовых расходов на жизнь


void alice_rent(const int year, const int month,Person &alice)
{
    if (alice.flat_number == 0){
        if(month == 1 and ((year-2026) % 3 == 0) and not(year == 2026)){
            flat.rent_expenses = inflation(flat.rent_expenses,Russia.inflation_rate);
        }
        // стартовый взнос
        if(year == 2026 and month == 9){
            alice.pay(flat.start);
        }

        alice.pay(flat.rent_expenses + flat.repair_expences);
    }
}


void alice_utilities(const int mounth)
{

if(4 >= mounth >= 1 or mounth == 12){
    alice.pay(flat.winter_utilities);
}
else{
    alice.pay(flat.summer_utilities);
}
}


void alice_health(const int month)
{
    if(month == 1){
        alice.base_health_expenses = inflation(alice.health_expenses,Russia.inflation_rate);
        alice.health_expenses += (alice.base_health_expenses - alice.health_expenses);
    }

    //в сезон простуд вероятность заболеть выше
    int ceiling_probability;
    if(9 <= month <= 12 or 1 <= month <= 3){
        ceiling_probability = 15;
    }
    else{
        ceiling_probability = 25;
    }

    // если заболели - тратимся на лечение
    std::uniform_int_distribution<int> ver(1,ceiling_probability);
    int probability_healht = ver(gen);
    if(probability_healht == 2){
        alice.pay(alice.health_expenses);
        alice.health_cash += alice.health_expenses;
    }

// шанс серьезно заболеть  если высокий уровень стресса
    if(alice.stress_point >= 55){
        ceiling_probability = 30;
        if(ver(gen) == 2){
            alice.cash -= alice.health_expenses*10;
            alice.health_cash += alice.health_expenses*10;

        }

    }
}


void alice_gym(const int month){
        if(month == 1){
            alice.gym_cost = inflation(alice.gym_cost,Russia.inflation_rate);
        }

        if(alice.financial_condition == true and (alice.discipline > 12 or alice.weight > 2)){
            alice.pay(alice.gym_cost);
            alice.stress_point -= 3;
            if(month % 2 == 0){
                alice.weight -= 0.1;
            }
            alice.gym_flag = true;
        }
    }


void alice_psychologist(const int month){
    if(month == 1){
    alice.psychologist_cost = inflation(alice.psychologist_cost,Russia.inflation_rate);
    }

    if(alice.stress_point >=35 and alice.stress_point <=55 and alice.financial_condition == true){
        alice.pay(alice.psychologist_cost);
        alice.stress_point -= 5;
        }
    if(alice.stress_point >=55){
        alice.pay(alice.psychologist_cost);
        alice.stress_point -= 5;
    }
    }


void alice_want_hobby(){
    if(alice.hobby_flag == false){
        if(alice.financial_condition == true){
            std::uniform_int_distribution<int> chan(1,10);
            int chance = chan(gen);

            if(chance == 1){
                alice.hobby_flag = true;
                alice.hobby = new Hobby;
            }
        }
    }
}


void alice_hobby(const int month){
    if(alice.hobby_flag == true){
        alice.hobby->hobby(alice,month);

        alice.hobby->cost = inflation(alice.hobby->cost,Russia.inflation_rate);
    }

}


void alice_food(const int month){
    alice.nutrition->healthyu_food(alice);
    if(month == 1){
        alice.nutrition->meat.price = inflation(alice.nutrition->meat.price, Russia.inflation_rate);
        alice.nutrition->milk.price = inflation(alice.nutrition->milk.price, Russia.inflation_rate);
        alice.nutrition->vegetable.price = inflation(alice.nutrition->vegetable.price, Russia.inflation_rate);
        alice.nutrition->pasta.price = inflation(alice.nutrition->pasta.price, Russia.inflation_rate);
        alice.nutrition->soya.price = inflation(alice.nutrition->soya.price, Russia.inflation_rate);
        alice.nutrition->sweets.price = inflation(alice.nutrition->sweets.price, Russia.inflation_rate);
        alice.nutrition->nutritionist_cost = inflation(alice.nutrition->nutritionist_cost, Russia.inflation_rate);
    }
}


void alice_relax_with_time(int month){
    if(alice.stress_point >= 2){
        alice.stress_point -= 5;
    }

    if(month % 3 == 0){
        alice.lack_money = 0;
    }
    if(alice.stress_point < 40){
        alice.discipline += 1;
    }
    }

//питомец
void alice_want_pet()
{
    if(alice.have_pet == false and alice.stress_point >= 30){
        std::uniform_int_distribution<int> pt(0,1);
        int pet = pt(gen);

        alice.my_pet = new Pet();

        if(pet == 0){
            alice.my_pet->type = "cat";
        }
        else{
            alice.my_pet->type = "dog";
        }

        alice.my_pet->init_pet();
        alice.have_pet = true;

    }
}


void alice_pet(const int month){
    if(alice.my_pet != nullptr){
        alice.my_pet->pet_live(alice,flat,month);

        inflation(alice.my_pet->food,Russia.inflation_rate);
        inflation(alice.my_pet->toys,Russia.inflation_rate);
        inflation(alice.my_pet->vet,Russia.inflation_rate);
    }

}


void alice_print(){
	printf("Alice cash = %llu\nAlice salary = %llu\nAlice stress = %d\n Alice weight = %f\n", alice.cash,alice.salary,alice.stress_point,alice.weight);
}



void simulation()
{
int year = 2026;
int month = 9;
while(not(year == 2036 and month ==9)){
    alice_salary(year,month);
    alice_second_work_start(year,month);
    alice_second_salary(year,month);
    alice_full_salary();

    alice_food(month);

    alice_rent(year,month, alice);
    alice_utilities(month);
    flat.repair();

    alice_gym(month);
    alice_psychologist(month);
    alice_health(month);
    alice_want_pet();
    alice_pet(month);

    alice_want_hobby();
    alice_hobby(month);

    alice_education(month,year);



    cash_plans();
    alice_want_deposite();
    alice_find_deposite();
    alice_deposite(alice,flat);

    alice_want_mortgage();
    alice_find_bank(year, month);
    alice_mortage(alice, year, month);

    alice_relax_with_time(month);

    country_change(month);

    ++month;
    if(month == 13){
        ++year;
        month = 1;
}
}
}


int main()
{
    flat_init();
    country_init();
    banks_init();
    alice_init();
    tax_system_init();
    alice.nutrition->init_products(alice);

    simulation();

    alice_print();

}
