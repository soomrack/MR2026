
// добавить индиксы инфляции для каждой функции
// ндфл

#include <stdio.h>  
#include <time.h>
#include <random>
#include <iostream>

using RUB = long long;

struct Person{
    
    std::string name;
    RUB count_year_salary;

    RUB cash;

    //job
    int length_job;
    RUB salary;
    RUB second_salary;
    bool having_job;
    bool having_second_job;
    bool sick_leave;

    //EXPENDITURE
    RUB rent;
    RUB product_cost;

    //BANK
    RUB investment;
    RUB loan;
    bool have_mortgage;
    
    //HAVING
    bool having_car;
    bool having_flat;
    
    //STATUS
    bool ill;

    //POINTS
    short health;
};

struct Costs{

    RUB products;
    RUB car;
    RUB car_repair;
    RUB fuel;
    RUB medicines;
    RUB hobby;
    RUB traffic_fine;
    RUB car_insurance;
    RUB flat;
};

struct Inflation{

    double products;
    double fuel;
    double rent;
    double medicines;
    double car;
    double salary;
    double MROT;
};

struct Bank{
    float sick_leave_coef; //coefficient for paid sick leave
    RUB MROT;
    RUB down_payment;
    RUB month_payment_mortgage;
    RUB credit;
    double annual_rate;
    int mortgage_period;
};

struct Points{
    unsigned short health;
};

struct Bank bank;
struct Costs cost;
struct Person alice;
struct Points points_alice;
struct Inflation inflation;

unsigned short month = 9;
unsigned short year = 2026;

short count_paid_sick_leave = 2;
short count = 0;

short car_age = 1; 
short month_buy_car = 1; 
unsigned short year_buy_car = 0;

struct Home{
    RUB utilities = 6'500;
    RUB internet = 900;
    RUB transport_card = 3'500;
    RUB clothes = 15'000;
    RUB repair = 8'000;
};

struct Job{
    RUB unemployment_money = 16'966;
    int months_without = 0;
};

struct Tax{
    RUB year_ndfl = 0;
    RUB year_medical = 0;
    RUB property_left = 260'000;
};

struct Cat{
    bool having = false;
    RUB food = 3'000;
    RUB vet = 4'000;
};

// ипотека
struct Mortgage{
    RUB debt = 0;
    bool closed = false;
    double rate = 0;
    double k = 1;
    int i = 0;
};

struct Loan{
    RUB debt = 0;
};

struct Home home;
struct Job job;
struct Tax tax;
struct Cat cat;
struct Mortgage mortgage;
struct Loan loan;

struct Food{
    RUB coffee = 250;
    RUB lunch = 400;
    RUB delivery = 1'500;
    RUB seeds = 1'500;
    RUB harvest = 6'000;
};

// спорт и уход за собой
struct Care{
    RUB gym = 3'000;
    RUB vitamins = 900;
    RUB haircut = 2'000;
    RUB cosmetics = 3'000;
    RUB glasses = 12'000;
    bool have_gym = false;
};

// учёба
struct Study{
    RUB course = 40'000;
    int months = 0;
    bool studying = false;
    bool finished = false;
};

// друзья и семья
struct Social{
    RUB parents_help = 5'000;
    RUB gift = 3'000;
    RUB cinema = 700;
    RUB theatre = 2'500;
    int happiness = 70;
};

// вещи и техника
struct Things{
    RUB phone = 35'000;
    RUB laptop = 70'000;
    RUB furniture = 60'000;
    int phone_age = 0;
    int laptop_age = 0;
    bool have_furniture = false;  
};


struct Extra{
    RUB freelance = 12'000;
    RUB old_things = 3'000;
    RUB present = 5'000;
    RUB cashback = 0;
};

struct Food food;
struct Care care;
struct Study study;
struct Social social;
struct Things things;
struct Extra extra; 

struct Other{
    RUB bank_card = 150;
    RUB charity = 500;
    RUB lottery = 200;
    RUB lottery_win = 10'000;
    RUB trip = 7'000;
    RUB checkup = 6'000;
    RUB flat_insurance = 5'000;
    RUB flood_repair = 25'000;
    RUB lost_wallet = 3'000;
    int months = 0;
    int debt_months = 0;
};

struct Other other; 

// FUNCTIONS 
void alice_init()
{
    alice.name = "Alice";

    alice.cash = 20'000; 
    
    //income
    alice.salary = 80'000;
    alice.second_salary = 20'000;

    //expenditure
    alice.rent = 50'000;

    //having
    alice.having_car = false;
    alice.having_job = false;
    alice.having_second_job = false;
    alice.having_flat = false;
    alice.sick_leave = false;

    //points
    alice.health = 100;
    
}

void cost_init()
{
    cost.products = 20'000;
    cost.car = 500'000;
    cost.car_repair = 50'000;
    cost.fuel = 70.62 * 96;
    cost.medicines = 5'000;
    cost.hobby = 5'000;
    cost.flat = 5'522'500;
    cost.traffic_fine = 5'000; 
    cost.car_insurance = 15'000; 
}

void inflation_init()
{
    inflation.products = 0.06 / 12;
    inflation.fuel = 0.10 / 12;
    inflation.rent = 0.06 / 12;
    inflation.medicines = 0.07 / 12;
    inflation.car = 0.05 / 12;
    inflation.salary = 0.07 / 12;
    inflation.MROT = 0.05 / 12;
}

void bank_init()
{
    bank.sick_leave_coef = 0;
    bank.MROT = 27'093;
    //mortgage
    bank.down_payment = 1'110'023;
    bank.month_payment_mortgage = 0;
    bank.annual_rate = 19.7;
    bank.mortgage_period = 20;
}

void inflation_calculate()
{
    cost.products += cost.products * inflation.products;
    cost.fuel += cost.fuel * inflation.fuel;
    cost.medicines += cost.medicines * inflation.medicines;
    cost.car += cost.car * inflation.car;
    cost.car_repair += cost.car_repair * inflation.car;
    alice.rent += alice.rent * inflation.rent;
    alice.salary += alice.salary * inflation.salary;
    alice.second_salary += alice.second_salary * inflation.salary;
    bank.MROT += bank.MROT * inflation.MROT;
    std::cout << "Inflation change cost" << std::endl;
}

void print_output()        
{
    std::cout << "----------------------------------------" << std::endl;
    std::cout << "Simulation ended!" << std::endl;
    std::cout << "Simulation ended in month: " << month << ", year: " << year << std::endl;
    std::cout << "Alice's cash: " << alice.cash << " RUB" << std::endl;
    std::cout << "Alice's investment: " << alice.investment << " RUB" << std::endl;
}

void print_monthly_output()
{
    std::cout << "   Alice's monthly cash: " << alice.cash << " RUB" << std::endl;
    std::cout << "   Alice's investment: " << alice.investment << " RUB" << std::endl;
}

//NDFL
void taxes_salary()
{
    if (alice.count_year_salary <= 2'400'000) {
        tax.year_ndfl = alice.count_year_salary * 0.13;
    }
    else if (alice.count_year_salary <= 5'000'000) {
        tax.year_ndfl = 312'000 + (alice.count_year_salary - 2'400'000) * 0.15;
    }
    else if (alice.count_year_salary <= 20'000'000) {
        tax.year_ndfl = 702'000 + (alice.count_year_salary - 5'000'000) * 0.18;
    }
    else if (alice.count_year_salary <= 50'000'000) {
        tax.year_ndfl = 3'402'000 + (alice.count_year_salary - 20'000'000) * 0.20;
    }
    else {
        tax.year_ndfl = 9'402'000 + (alice.count_year_salary - 50'000'000) * 0.22;
    }
    alice.cash -= tax.year_ndfl;
}

    //health

void alice_medical_deduction()
{
    if (month != 4) return;

    alice.cash += tax.year_medical * 0.13;
    tax.year_medical = 0;
}

void alice_ill()
{
    alice.ill = false;
    short a = rand()%100;
    if (alice.ill == false && a < 5) { //5% chance of getting ill
        alice.health -= 20;
        alice.ill = true;
        std::cout << " | " << alice.name << " got ill! Health decreased by 20 points." << std::endl;
    }
        else if (a < 1){ //1% chance of getting seriously ill
            alice.health -= 50;
            alice.ill = true;
            std::cout << " | " << alice.name << " got seriously ill! Health decreased by 50 points." << std::endl;
        }
}

void paid_sick_leave()
{    
    if (alice.having_job == false) return;
    
    alice.cash += alice.salary * bank.sick_leave_coef;
    
    if (bank.sick_leave_coef == 0) {
        alice.cash += bank.MROT; 
    }
    count_paid_sick_leave -= 1;
    std::cout << " | " << alice.name << " received salary during paid sick leave." << std::endl;
}

void not_paid_sick_leave() 
{
    if (alice.having_job == false) return;

    std::cout << " | " << alice.name << " took a not paid sick leave." << std::endl;
}

void alice_health_check()
{
    if (alice.health <= 50) {
        std::cout << " | " << alice.name << "'s health is low (" << alice.health << ")." << std::endl;
        if (count_paid_sick_leave > 0) {
            std::cout << " | " << alice.name << " took a paid sick leave." << std::endl;
            paid_sick_leave();
        }
            else {
                not_paid_sick_leave();
            }
        }
}

void alice_counter_paid_sick_leave()
{
    if (month == 13){
        count_paid_sick_leave = 2;
    }
}

void alice_dentist()
{
    if (rand()%100 >= 5) return;

    alice.cash -= cost.medicines * 2;
    tax.year_medical += cost.medicines * 2;
    std::cout << " | Alice went to the dentist." << std::endl;
}
//HOME
void alice_utilities()
{
    if (alice.having_flat == false) {
        alice.cash -= home.utilities / 3;
        return;
    }
    alice.cash -= home.utilities;
    std::cout << " | Alice paid utilities " << home.utilities << " RUB." << std::endl;
    
    if (month != 1) return;
    home.utilities += home.utilities * 0.09;
}

void alice_heating()
{
    if (alice.having_flat == false) return;
    if (month > 4 && month < 10) return;

    alice.cash -= home.utilities * 0.35;
}

void alice_internet()
{
    alice.cash -= home.internet;
    if (month != 1) return;
    home.internet += home.internet * 0.08;
}

void alice_transport()
{
    if (alice.having_car == true) return;

    alice.cash -= home.transport_card;
    if (month != 1) return;
    home.transport_card += home.transport_card * 0.07;
}

void alice_buy_clothes()
{
    if (month != 4 && month != 10) return;
    if (alice.cash < 25'000) return;

    alice.cash -= home.clothes;
    std::cout << " | Alice bought clothes for " << home.clothes << " RUB." << std::endl;
    if (month != 1) return;
    home.clothes += home.clothes * 0.08;
}

void alice_broken_appliance()
{
    if (rand()%100 >= 3) return;

    alice.cash -= home.repair + rand() % 30'000;
    std::cout << " | Something broke at home!" << std::endl;
    if (month != 1) return;
    home.repair += home.repair * 0.08;
}

//CAT
void alice_get_cat()
{
    if (cat.having == true || alice.having_flat == false) return;
    if (rand()%100 >= 5) return;

    cat.having = true;
    alice.cash -= 8'000;
    std::cout << " | Alice got a cat!" << std::endl;
}

void alice_cat_food()
{
    if (cat.having == false) return;

    alice.cash -= cat.food;
}

void alice_cat_vet()
{
    if (cat.having == false) return;
    if (rand()%100 >= 4) return;

    alice.cash -= cat.vet;
    std::cout << " | Alice took her cat to the vet." << std::endl;
}


//BANK
void update_MROT() // Минимальный размер оплаты труда (МРОТ) в России пересматривают ежегодно, обычно с 1 января нового года. 
{
    if (month == 1){
        bank.MROT += bank.MROT * inflation.MROT;
    }
}

void alice_investing() 
{
    if (alice.cash < 10'000) return;

    int amount = alice.cash - 10'000;
    alice.cash -= amount;
    alice.investment += amount;
    std::cout << " | " << alice.name << " invested " << (amount) << " RUB." << std::endl; 
}

void alice_investment_profit() 
{
    alice.investment += alice.investment * (13/12)*0.01; // 13% profit per year, calculated monthly
}

void withdraw_investment(Person& p) 
{
    p.cash += p.investment;
    p.investment = 0;
}

void alice_salary() 
{
    if (alice.having_job == false || alice.ill == true) return;

    alice.cash += alice.salary;
    std::cout << " | Alice received her salary of " << alice.salary << " RUB." << std::endl;
}

void alice_second_salary()
{
    if (alice.having_second_job == false || alice.ill == true) return;

    alice.cash += alice.second_salary;
    std::cout << " | Alice received her second job salary of " << alice.second_salary << " RUB." << std::endl;
    }

void alice_cash_check()
{
    if (alice.cash > 10'000) return;
    
    std::cout << " | " << alice.name << "'s cash is low (" << alice.cash << ")." << std::endl;

        if (alice.investment > 0) {
            alice.investment -= 20'000;
            alice.cash += 20'000;
            std::cout << " | " << alice.name << " withdrew her investment to cover expenses." << std::endl;
        }
        else if (alice.cash < 0){
            std::cout << "! Alise has monetary debt" << std::endl;
        }
}

void alice_take_loan()
{
    if (alice.cash >= 0) return;

    withdraw_investment(alice);
    if (alice.cash >= 0) return;

    loan.debt += -alice.cash;
    alice.cash = 0;
    std::cout << " | Alice took a loan. Debt: " << loan.debt << " RUB." << std::endl;
}

void alice_loan_percent()
{
    loan.debt += loan.debt * 0.26 / 12;
}

void alice_pay_loan()
{
    if (loan.debt <= 0 || alice.cash <= 10'000) return;

    if (alice.cash - 10'000 >= loan.debt) {
        alice.cash -= loan.debt;
        loan.debt = 0;
    }
    else {
        loan.debt -= alice.cash - 10'000;
        alice.cash = 10'000;
    }
}

void counter_sick_leave_coef() //https://kontur.ru/extern/spravka/50487-raschet_bolnichnogo_lista?ysclid=mv8av3vxnh323345825
{
    if (alice.length_job > 12 * 8) {
        bank.sick_leave_coef = 1;
    }
    else if (alice.length_job > 12 * 5) {
        bank.sick_leave_coef = 0.8;
    }
    else if (alice.length_job > 6) {
        bank.sick_leave_coef = 0.6;
    }
    else {
        bank.sick_leave_coef = 0;
    }
}

void alice_print_year_salary()
{
    std::cout << " | Alice's total salary for the year: " << alice.count_year_salary << " RUB." << std::endl;
}

void alice_count_year_salary()
{
    count += 1;
    alice.count_year_salary += alice.salary;
    if (count == 12) {
        taxes_salary();   
        alice_print_year_salary();
        count = 0;
        alice.count_year_salary = 0;
    }
}

//mortgage
void alice_count_mortage()
{
    if (alice.have_mortgage == true) return;

    bank.credit = cost.flat - bank.down_payment;
    mortgage.rate = bank.annual_rate / 12 / 100;

    mortgage.k = 1;
    for (mortgage.i = 0; mortgage.i < bank.mortgage_period * 12; mortgage.i++) {
        mortgage.k *= 1 + mortgage.rate;
    }
    bank.month_payment_mortgage = bank.credit * mortgage.rate * mortgage.k / (mortgage.k - 1);
}

void alice_mortgage_start()
{
    if (alice.have_mortgage == false || mortgage.debt > 0) return;

    mortgage.debt = bank.credit;
    alice.having_flat = true;
}

void alice_mortgage_debt()
{
    if (alice.have_mortgage == false) return;

    mortgage.debt -= bank.month_payment_mortgage - mortgage.debt * mortgage.rate;
}

void alice_early_repayment()
{
    if (alice.have_mortgage == false) return;
    if (alice.investment < 300'000) return;

    alice.investment -= 200'000;
    mortgage.debt -= 200'000;
    std::cout << " | Alice made an early repayment." << std::endl;
}

void alice_mortgage_close()
{
    if (alice.have_mortgage == false || mortgage.debt > 0) return;

    alice.cash -= mortgage.debt;    // лишняя оплата возвращается
    mortgage.debt = 0;
    alice.have_mortgage = false;
    mortgage.closed = true;
    std::cout << " | !!! Mortgage is paid off !!!" << std::endl;
}

void alice_take_mortgage()
{
    if (alice.have_mortgage == true || mortgage.closed == true) return;
    if (alice.cash + alice.investment < bank.down_payment) return;

    withdraw_investment(alice);
    alice.cash -= bank.down_payment;
    alice.have_mortgage = true;
    std::cout << " | !!! Alice took a mortgage !!!" << std::endl;
}


void alice_month_payment_mortgage()
{
    if (alice.have_mortgage == false) return;

    alice.cash -= bank.month_payment_mortgage;
}

void alice_property_deduction()
{
    if (month != 4 || alice.having_flat == false) return;
    if (tax.year_ndfl <= 0 || tax.property_left <= 0) return;

    if (tax.year_ndfl > tax.property_left) tax.year_ndfl = tax.property_left;
    alice.cash += tax.year_ndfl;
    tax.property_left -= tax.year_ndfl;
    std::cout << " | Alice got tax back " << tax.year_ndfl << " RUB." << std::endl;
    tax.year_ndfl = 0;
}

    //EXPENDITURE

void alice_rent() 
{
    if (alice.having_flat == true) return;
    alice.cash -= alice.rent;
    std::cout << " | Alice paid her rent of " << alice.rent << " RUB." << std::endl;
}

void alice_buy_products()
{
        alice.cash -= cost.products;
        std::cout << " | Alice bought products for " << cost.products << " RUB." << std::endl;
}




void alice_buying_medicines()
{
    if (alice.ill == false && alice.health > 50) return;
        
    alice.cash -= cost.medicines;
    alice.health += 30;
    std::cout << " | " << alice.name << " bought medicines for " << cost.medicines << " RUB. Health improved to " << alice.health << "." << std::endl;
    if (alice.health > 100) alice.health = 100;
}

void alice_hobby()
{
    alice.cash -= cost.hobby;
    std::cout << " | Alice spend "<< cost.hobby <<" to hobby." << std::endl;
    }


//FOOD
void alice_coffee()
{
    if (alice.having_job == false) return;
    if (alice.cash < 15'000) return;

    alice.cash -= food.coffee * 10;
}

void alice_lunch()
{
    if (alice.having_job == false) return;
    if (alice.cash < 10'000) return;

    alice.cash -= food.lunch * 12;
}

void alice_delivery()
{
    if (rand()%100 >= 30) return;
    if (alice.cash < 20'000) return;

    alice.cash -= food.delivery;
    social.happiness += 2;
    std::cout << " | Alice ordered food delivery." << std::endl;
}

void alice_buy_seeds()
{
    if (month != 4) return;

    alice.cash -= food.seeds;
    std::cout << " | Alice planted a garden." << std::endl;
}

void alice_harvest()
{
    if (month != 9) return;

    alice.cash += food.harvest;
    std::cout << " | Alice got a harvest." << std::endl;
}

//CARE
void alice_get_gym()
{
    if (care.have_gym == true) return;
    if (alice.cash < 40'000) return;

    care.have_gym = true;
    std::cout << " | Alice joined a gym." << std::endl;
}

void alice_gym_payment()
{
    if (care.have_gym == false) return;

    alice.cash -= care.gym;
    if (alice.health < 100) alice.health += 2;
}

void alice_quit_gym()
{
    if (care.have_gym == false) return;
    if (alice.cash > 10'000) return;

    care.have_gym = false;
    std::cout << " | Alice quit the gym." << std::endl;
}

void alice_vitamins()
{
    if (month > 4 && month < 11) return;
    if (alice.cash < 10'000) return;

    alice.cash -= care.vitamins;
    if (alice.health < 100) alice.health += 1;
}

void alice_haircut()
{
    if (month % 2 != 0) return;
    if (alice.cash < 10'000) return;

    alice.cash -= care.haircut;
}

void alice_cosmetics()
{
    if (month % 3 != 0) return;
    if (alice.cash < 15'000) return;

    alice.cash -= care.cosmetics;
}

void alice_glasses()
{
    if (rand()%100 >= 2) return;

    alice.cash -= care.glasses;
    tax.year_medical += care.glasses;
    std::cout << " | Alice bought new glasses." << std::endl;
}

//STUDY
void alice_start_study()
{
    if (study.studying == true || study.finished == true) return;
    if (alice.cash + alice.investment < 150'000) return;

    alice.cash -= study.course;
    study.studying = true;
    std::cout << " | Alice started courses." << std::endl;
}

void alice_studying()
{
    if (study.studying == false) return;

    study.months++;
    social.happiness -= 2;
}

void alice_finish_study()
{
    if (study.studying == false || study.months < 6) return;

    study.studying = false;
    study.finished = true;
    alice.salary += alice.salary * 0.15;
    std::cout << " | Alice finished courses, salary is higher." << std::endl;
}

//SOCIAL
void alice_help_parents()
{
    if (alice.cash < 40'000) return;

    alice.cash -= social.parents_help;
    social.happiness += 3;
    std::cout << " | Alice helped her parents." << std::endl;
}

void alice_friend_gift()
{
    if (rand()%100 >= 15) return;
    if (alice.cash < 10'000) return;

    alice.cash -= social.gift;
    social.happiness += 4;
    std::cout << " | Alice bought a gift for a friend." << std::endl;
}

void alice_cinema()
{
    if (rand()%100 >= 40) return;
    if (alice.cash < 10'000) return;

    alice.cash -= social.cinema;
    social.happiness += 3;
}

void alice_theatre()
{
    if (rand()%100 >= 8) return;
    if (alice.cash < 30'000) return;

    alice.cash -= social.theatre;
    social.happiness += 6;
    std::cout << " | Alice went to the theatre." << std::endl;
}

void alice_debt_stress()
{
    if (loan.debt <= 0) return;

    social.happiness -= 5;
}

void alice_bad_mood()
{
    if (social.happiness > 30) return;

    alice.health -= 3;
    std::cout << " | Alice is sad." << std::endl;
}

void alice_happiness_limit()
{
    if (social.happiness > 100) social.happiness = 100;
    if (social.happiness < 0) social.happiness = 0;
}

//THINGS
void things_aging()
{
    things.phone_age++;
    things.laptop_age++;
}

void alice_new_phone()
{
    if (things.phone_age < 36) return;
    if (alice.cash + alice.investment < 100'000) return;

    alice.cash -= things.phone;
    things.phone_age = 0;
    std::cout << " | Alice bought a new phone." << std::endl;
}

void alice_new_laptop()
{
    if (things.laptop_age < 60) return;
    if (alice.cash + alice.investment < 200'000) return;

    alice.cash -= things.laptop;
    things.laptop_age = 0;
    std::cout << " | Alice bought a new laptop." << std::endl;
}

void alice_buy_furniture()
{
    if (alice.having_flat == false || things.have_furniture == true) return;
    if (alice.cash + alice.investment < 150'000) return;

    alice.cash -= things.furniture;
    things.have_furniture = true;
    social.happiness += 10;
    std::cout << " | Alice bought furniture." << std::endl;
}

//EXTRA
void alice_freelance()
{
    if (alice.ill == true) return;
    if (rand()%100 >= 10) return;

    alice.cash += extra.freelance;
    std::cout << " | Alice did freelance work." << std::endl;
}

void alice_sell_old_things()
{
    if (month != 3) return;

    alice.cash += extra.old_things;
    std::cout << " | Alice sold old things." << std::endl;
}

void alice_birthday_money()
{
    if (month != 5) return;

    alice.cash += extra.present;
    social.happiness += 5;
}

void alice_save_cashback()
{
    extra.cashback += cost.products * 0.01;
}

void alice_get_cashback()
{
    if (month != 12) return;

    alice.cash += extra.cashback;
    std::cout << " | Alice got cashback " << extra.cashback << " RUB." << std::endl;
    extra.cashback = 0;
}

//INFLATION
void index_small_costs()
{
    if (month != 1) return;

    food.coffee += food.coffee * 0.08;
    food.lunch += food.lunch * 0.08;
    food.delivery += food.delivery * 0.08;
    food.seeds += food.seeds * 0.07;
    food.harvest += food.harvest * 0.07;
    care.gym += care.gym * 0.07;
    care.vitamins += care.vitamins * 0.07;
    care.haircut += care.haircut * 0.08;
    care.cosmetics += care.cosmetics * 0.07;
    care.glasses += care.glasses * 0.06;
}

void index_other_costs()
{
    if (month != 1) return;

    study.course += study.course * 0.07;
    social.parents_help += social.parents_help * 0.06;
    social.gift += social.gift * 0.06;
    social.cinema += social.cinema * 0.08;
    social.theatre += social.theatre * 0.08;
    things.phone += things.phone * 0.05;
    things.laptop += things.laptop * 0.05;
    things.furniture += things.furniture * 0.06;
    extra.freelance += extra.freelance * 0.05;
}

//OTHER
void alice_card_payment()
{
    if (alice.cash <= 0) return;

    alice.cash -= other.bank_card;
}

void alice_charity()
{
    if (month != 12 || alice.cash < 30'000) return;

    alice.cash -= other.charity;
    social.happiness += 3;
    std::cout << " | Alice donated to charity." << std::endl;
}

void alice_lottery()
{
    if (rand()%100 >= 10 || alice.cash < 10'000) return;

    alice.cash -= other.lottery;
    if (rand()%100 >= 2) return;

    alice.cash += other.lottery_win;
    social.happiness += 10;
    std::cout << " | Alice won the lottery!" << std::endl;
}

void alice_weekend_trip()
{
    if (month != 6 || alice.cash + alice.investment < 100'000) return;

    alice.cash -= other.trip;
    social.happiness += 8;
    std::cout << " | Alice went on a weekend trip." << std::endl;
}

void alice_medical_checkup()
{
    if (month != 3 || alice.cash < 30'000) return;

    alice.cash -= other.checkup;
    tax.year_medical += other.checkup;
    if (alice.health < 100) alice.health += 3;
    std::cout << " | Alice had a medical checkup." << std::endl;
}

void alice_flat_insurance()
{
    if (alice.having_flat == false || month != 1) return;

    alice.cash -= other.flat_insurance;
    std::cout << " | Alice insured her flat." << std::endl;
}

void alice_flood()
{
    if (alice.having_flat == false) return;
    if (rand()%100 >= 1) return;

    alice.cash -= other.flood_repair;
    social.happiness -= 10;
    std::cout << " | Neighbors flooded Alice's flat!" << std::endl;
}

void alice_lose_wallet()
{
    if (rand()%100 >= 1 || alice.cash < other.lost_wallet) return;

    alice.cash -= other.lost_wallet;
    social.happiness -= 5;
    std::cout << " | Alice lost her wallet." << std::endl;
}

void index_last_costs()
{
    if (month != 1) return;

    other.bank_card += other.bank_card * 0.05;
    other.charity += other.charity * 0.05;
    other.trip += other.trip * 0.08;
    other.checkup += other.checkup * 0.07;
    other.flat_insurance += other.flat_insurance * 0.05;
    other.flood_repair += other.flood_repair * 0.08;
}

//STATISTIC
void alice_count_months()
{
    other.months++;
    if (loan.debt > 0) other.debt_months++;
}

void print_alice_state()
{
    std::cout << "   Health: " << alice.health << std::endl;
    std::cout << "   Happiness: " << social.happiness << std::endl;
    std::cout << "   Mortgage debt: " << mortgage.debt << " RUB" << std::endl;
    std::cout << "   Loan debt: " << loan.debt << " RUB" << std::endl;
}

void print_life_result()
{
    std::cout << "Months: " << other.months << std::endl;
    std::cout << "Months with loan: " << other.debt_months << std::endl;

    if (mortgage.closed == true && social.happiness >= 60) {
        std::cout << "Alice has a good life." << std::endl;
    }
    else if (loan.debt > 500'000) {
        std::cout << "Alice has a hard life." << std::endl;
    }
    else {
        std::cout << "Alice has an ordinary life." << std::endl;
    }
}

void alice_other_events()
{
    index_last_costs();
    alice_card_payment();
    alice_charity();
    alice_lottery();
    alice_weekend_trip();
    alice_medical_checkup();
    alice_flat_insurance();
    alice_flood();
    alice_lose_wallet();
    alice_happiness_limit();
    alice_count_months();
}

//JOB

void alice_unemployment()
{
    if (alice.having_job == true) {
        job.months_without = 0;
        return;
    }
    job.months_without++;
    if (job.months_without > 6) return;

    alice.cash += job.unemployment_money;
}

void lengthing_job()
{
    if (alice.having_job == false) return;

    alice.length_job++;
}

void alice_get_job() 
{
    if (alice.having_job == true) return;

    alice.having_job = true;
    std::cout << " | Alice got a job!" << std::endl;
}

void alice_get_second_job()
{
    if (alice.cash > 5'000) return;

    alice.having_second_job = true;
    std::cout << " | Alice got a second job, she need more money" << std::endl;
}

void alice_quit_second_job() 
{
    if (alice.having_second_job == false || alice.cash + alice.investment < 100'000) return;

    alice.having_second_job = false;
    std::cout << " | Alice quit her second job, it's enough money." << std::endl;
}

//CAR


void car_breaking() 
{
    if (rand()%100 >= (10+(car_age*0.01))) return;
     //10% chance of breaking
    alice.cash -= cost.car_repair;
    std::cout << " | Alice's car broke down! She had to pay " << cost.car_repair << " RUB for repairs." << std::endl;
}

void car_aging()
{
    if (alice.having_car == false) return;
        car_age++;
}

void alice_car_fuel() 
{
    if (alice.having_car == false) return;

    alice.cash -= cost.fuel;
    std::cout << " | Alice paid for fuel: " << cost.fuel << " RUB." << std::endl;
    car_breaking();
}

void alice_buy_car() 
{
    if (alice.having_car == true || alice.cash + alice.investment < 2'000'000) return;
    withdraw_investment(alice);
    alice.cash -= cost.car;
    alice.having_car = true;
    car_age = 1;
    month_buy_car = month;
    year_buy_car = year;
    std::cout << " | Alice bought a new car for " << cost.car << " RUB." << std::endl;
}

void alice_car_insurance_payment()
{
    if (alice.having_car == false) return;
    if (month != month_buy_car) return;

    alice.cash -= cost.car_insurance;
    std::cout << " | Alice bought insurance for her car" << std::endl;
}

void alice_traffic_fine()
{
    if (rand()%100 > 3) return;
        
    alice.cash -= cost.traffic_fine;
    std::cout << " | Alice get traffic fine " << cost.traffic_fine <<" RUB."<< std::endl;
}

void alice_small_events()
{
    index_small_costs();
    index_other_costs();
    things_aging();

    alice_freelance();
    alice_sell_old_things();
    alice_birthday_money();
    alice_harvest();
    alice_get_cashback();

    alice_coffee();
    alice_lunch();
    alice_delivery();
    alice_buy_seeds();
    alice_save_cashback();

    alice_get_gym();
    alice_quit_gym();
    alice_gym_payment();
    alice_vitamins();
    alice_haircut();
    alice_cosmetics();
    alice_glasses();

    alice_start_study();
    alice_studying();
    alice_finish_study();

    alice_help_parents();
    alice_friend_gift();
    alice_cinema();
    alice_theatre();

    alice_new_phone();
    alice_new_laptop();
    alice_buy_furniture();

    alice_debt_stress();
    alice_happiness_limit();
    alice_bad_mood();
}

void simulation()
{

    std::cout << alice.cash << std::endl;

    while ((mortgage.closed == false || other.months < 120) && loan.debt < 3'000'000 && year < 2066){
        
        std::cout << "Month: " << month << ", Year: " << year << std::endl;
        
        alice_get_job();
        lengthing_job();
        counter_sick_leave_coef();
        alice_counter_paid_sick_leave();
        update_MROT();
        alice_get_second_job();
        alice_ill();
        alice_quit_second_job();
        //Income

        alice_salary();
        alice_second_salary();
        alice_unemployment();
        alice_count_year_salary();
        alice_medical_deduction();
        alice_property_deduction();

        //Expenditure

        alice_rent();
        alice_utilities();
        alice_heating();
        alice_internet();
        alice_transport();
        alice_buy_products();
        alice_buy_clothes();
        alice_buying_medicines();
        alice_dentist();
        alice_hobby();
        alice_broken_appliance();
        alice_get_cat();
        alice_cat_food();
        alice_cat_vet();
        
        //health
        alice_health_check();

        //mortgage
        alice_count_mortage();
        alice_take_mortgage();
        alice_mortgage_start();
        alice_month_payment_mortgage();
        alice_mortgage_debt();
        alice_early_repayment();
        alice_mortgage_close();

        //bank
        alice_loan_percent();
        alice_pay_loan();
        alice_cash_check();
        alice_investing();
        alice_investment_profit();

        //car
        alice_buy_car();
        car_aging();
        alice_car_fuel();
        alice_car_insurance_payment();
        alice_traffic_fine();

        alice_take_loan();

        alice_small_events();
        alice_other_events();

        inflation_calculate();

        print_monthly_output();
        print_alice_state();
        month++;
        if (month == 13){
            year++;
            month = 1;
        }
    }

}

// ===================== BOB =====================

struct Person bob;
struct Home bob_home;
struct Job bob_job;
struct Tax bob_tax;
struct Cat bob_cat;
struct Loan bob_loan;
struct Food bob_food;
struct Care bob_care;
struct Study bob_study;
struct Social bob_social;
struct Things bob_things;
struct Extra bob_extra;
struct Other bob_other;

void bob_init()
{
    bob.name = "Bob";
    bob.cash = 20'000;
    bob.salary = 150'000;
    bob.second_salary = 20'000;
    bob.rent = 50'000;
    bob.having_car = false;
    bob.having_job = false;
    bob.having_second_job = false;
    bob.having_flat = false;
    bob.sick_leave = false;
    bob.health = 100;
}

// общие переменные возвращаются в начало после Алисы
void bob_start()
{
    month = 9;
    year = 2026;
    count = 0;
    count_paid_sick_leave = 2;
    car_age = 1;
    month_buy_car = 1;
    year_buy_car = 0;

    inflation_init();
    cost_init();
    bank_init();
    bob_init();
}

void bob_inflation_calculate()
{
    cost.products += cost.products * inflation.products;
    cost.fuel += cost.fuel * inflation.fuel;
    cost.medicines += cost.medicines * inflation.medicines;
    cost.car += cost.car * inflation.car;
    cost.car_repair += cost.car_repair * inflation.car;
    cost.flat += cost.flat * inflation.rent;
    bob.rent += bob.rent * inflation.rent;
    bob.salary += bob.salary * inflation.salary;
    bob.second_salary += bob.second_salary * inflation.salary;
    bank.MROT += bank.MROT * inflation.MROT;
}

void bob_print_output()
{
    std::cout << "----------------------------------------" << std::endl;
    std::cout << "Bob's simulation ended in month: " << month << ", year: " << year << std::endl;
    std::cout << "Bob's cash: " << bob.cash << " RUB" << std::endl;
    std::cout << "Bob's investment: " << bob.investment << " RUB" << std::endl;
}

void bob_print_monthly_output()
{
    std::cout << "   Bob's monthly cash: " << bob.cash << " RUB" << std::endl;
    std::cout << "   Bob's investment: " << bob.investment << " RUB" << std::endl;
}

//NDFL
void bob_taxes_salary()
{
    if (bob.count_year_salary <= 2'400'000) {
        bob_tax.year_ndfl = bob.count_year_salary * 0.13;
    }
    else if (bob.count_year_salary <= 5'000'000) {
        bob_tax.year_ndfl = 312'000 + (bob.count_year_salary - 2'400'000) * 0.15;
    }
    else if (bob.count_year_salary <= 20'000'000) {
        bob_tax.year_ndfl = 702'000 + (bob.count_year_salary - 5'000'000) * 0.18;
    }
    else if (bob.count_year_salary <= 50'000'000) {
        bob_tax.year_ndfl = 3'402'000 + (bob.count_year_salary - 20'000'000) * 0.20;
    }
    else {
        bob_tax.year_ndfl = 9'402'000 + (bob.count_year_salary - 50'000'000) * 0.22;
    }
    bob.cash -= bob_tax.year_ndfl;
}

void bob_medical_deduction()
{
    if (month != 4) return;

    bob.cash += bob_tax.year_medical * 0.13;
    bob_tax.year_medical = 0;
}

//HEALTH
void bob_ill()
{
    bob.ill = false;
    short a = rand()%100;
    if (a < 1) {
        bob.health -= 50;
        bob.ill = true;
        std::cout << " | Bob got seriously ill!" << std::endl;
    }
    else if (a < 6) {
        bob.health -= 20;
        bob.ill = true;
        std::cout << " | Bob got ill!" << std::endl;
    }
}

void bob_paid_sick_leave()
{
    if (bob.having_job == false) return;

    bob.cash += bob.salary * bank.sick_leave_coef;
    if (bank.sick_leave_coef == 0) bob.cash += bank.MROT;
    count_paid_sick_leave -= 1;
    std::cout << " | Bob received salary during paid sick leave." << std::endl;
}

void bob_not_paid_sick_leave()
{
    if (bob.having_job == false) return;

    std::cout << " | Bob took a not paid sick leave." << std::endl;
}

void bob_health_check()
{
    if (bob.health > 50) return;

    std::cout << " | Bob's health is low (" << bob.health << ")." << std::endl;
    if (count_paid_sick_leave > 0) bob_paid_sick_leave();
    else bob_not_paid_sick_leave();
}

void bob_counter_paid_sick_leave()
{
    if (month == 1) count_paid_sick_leave = 2;
}

void bob_dentist()
{
    if (rand()%100 >= 5) return;

    bob.cash -= cost.medicines * 2;
    bob_tax.year_medical += cost.medicines * 2;
    std::cout << " | Bob went to the dentist." << std::endl;
}

void bob_buying_medicines()
{
    if (bob.ill == false && bob.health > 50) return;

    bob.cash -= cost.medicines;
    bob.health += 30;
    if (bob.health > 100) bob.health = 100;
    std::cout << " | Bob bought medicines." << std::endl;
}

//HOME
void bob_utilities()
{
    if (bob.having_flat == false) {
        bob.cash -= bob_home.utilities / 3;
        return;
    }
    bob.cash -= bob_home.utilities;
    if (month == 1) bob_home.utilities += bob_home.utilities * 0.09;
}

void bob_heating()
{
    if (bob.having_flat == false) return;
    if (month > 4 && month < 10) return;

    bob.cash -= bob_home.utilities * 0.35;
}

void bob_internet()
{
    bob.cash -= bob_home.internet;
    if (month == 1) bob_home.internet += bob_home.internet * 0.08;
}

void bob_transport()
{
    if (bob.having_car == true) return;

    bob.cash -= bob_home.transport_card;
    if (month == 1) bob_home.transport_card += bob_home.transport_card * 0.07;
}

void bob_buy_clothes()
{
    if (month != 4 && month != 10) return;
    if (bob.cash + bob.investment < 25'000) return;

    bob.cash -= bob_home.clothes;
    std::cout << " | Bob bought clothes." << std::endl;
}

void bob_broken_appliance()
{
    if (rand()%100 >= 3) return;

    bob.cash -= bob_home.repair + rand() % 30'000;
    std::cout << " | Something broke at Bob's home!" << std::endl;
}

void bob_rent()
{
    if (bob.having_flat == true) return;

    bob.cash -= bob.rent;
    std::cout << " | Bob paid his rent of " << bob.rent << " RUB." << std::endl;
}

void bob_buy_products()
{
    bob.cash -= cost.products;
    std::cout << " | Bob bought products for " << cost.products << " RUB." << std::endl;
}

void bob_hobby()
{
    bob.cash -= cost.hobby;
}

//CAT
void bob_get_cat()
{
    if (bob_cat.having == true || bob.having_flat == false) return;
    if (rand()%100 >= 5) return;

    bob_cat.having = true;
    bob.cash -= 8'000;
    std::cout << " | Bob got a cat!" << std::endl;
}

void bob_cat_food()
{
    if (bob_cat.having == false) return;

    bob.cash -= bob_cat.food;
}

void bob_cat_vet()
{
    if (bob_cat.having == false) return;
    if (rand()%100 >= 4) return;

    bob.cash -= bob_cat.vet;
    std::cout << " | Bob took his cat to the vet." << std::endl;
}

//BANK
void bob_update_MROT()
{
    if (month == 1) bank.MROT += bank.MROT * inflation.MROT;
}

void bob_investing()
{
    if (bob.cash < 10'000) return;

    bob.investment += bob.cash - 10'000;
    bob.cash = 10'000;
}

void bob_investment_profit()
{
    bob.investment += bob.investment * 0.13 / 12;
}

void bob_withdraw_investment()
{
    bob.cash += bob.investment;
    bob.investment = 0;
}

void bob_take_loan()
{
    if (bob.cash >= 0) return;

    if (bob.investment >= -bob.cash) {
        bob.investment += bob.cash;
        bob.cash = 0;
        return;
    }
    bob_withdraw_investment();
    if (bob.cash >= 0) return;

    bob_loan.debt += -bob.cash;
    bob.cash = 0;
    std::cout << " | Bob took a loan. Debt: " << bob_loan.debt << " RUB." << std::endl;
}

void bob_loan_percent()
{
    bob_loan.debt += bob_loan.debt * 0.26 / 12;
}

void bob_pay_loan()
{
    if (bob_loan.debt <= 0 || bob.cash <= 10'000) return;

    if (bob.cash - 10'000 >= bob_loan.debt) {
        bob.cash -= bob_loan.debt;
        bob_loan.debt = 0;
    }
    else {
        bob_loan.debt -= bob.cash - 10'000;
        bob.cash = 10'000;
    }
}

//JOB
void bob_salary()
{
    if (bob.having_job == false || bob.ill == true) return;

    bob.cash += bob.salary;
    std::cout << " | Bob received his salary of " << bob.salary << " RUB." << std::endl;
}

void bob_second_salary()
{
    if (bob.having_second_job == false || bob.ill == true) return;

    bob.cash += bob.second_salary;
}

void bob_counter_sick_leave_coef()
{
    if (bob.length_job > 12 * 8) bank.sick_leave_coef = 1;
    else if (bob.length_job > 12 * 5) bank.sick_leave_coef = 0.8;
    else if (bob.length_job > 6) bank.sick_leave_coef = 0.6;
    else bank.sick_leave_coef = 0;
}

void bob_count_year_salary()
{
    count += 1;
    bob.count_year_salary += bob.salary;
    if (count == 12) {
        bob_taxes_salary();
        count = 0;
        bob.count_year_salary = 0;
    }
}

void bob_unemployment()
{
    if (bob.having_job == true) {
        bob_job.months_without = 0;
        return;
    }
    bob_job.months_without++;
    if (bob_job.months_without > 6) return;

    bob.cash += bob_job.unemployment_money;
}

void bob_lengthing_job()
{
    if (bob.having_job == true) bob.length_job++;
}

void bob_get_job()
{
    if (bob.having_job == true) return;

    bob.having_job = true;
    std::cout << " | Bob got a job!" << std::endl;
}

void bob_get_second_job()
{
    if (bob.cash + bob.investment > 5'000) return;

    bob.having_second_job = true;
    std::cout << " | Bob got a second job." << std::endl;
}

void bob_quit_second_job()
{
    if (bob.having_second_job == false || bob.cash + bob.investment < 100'000) return;

    bob.having_second_job = false;
    std::cout << " | Bob quit his second job." << std::endl;
}

//FLAT
// Боб покупает квартиру, когда накопил всю сумму
void bob_buy_flat()
{
    if (bob.having_flat == true) return;
    if (bob.cash + bob.investment < cost.flat) return;

    bob_withdraw_investment();
    bob.cash -= cost.flat;
    bob.having_flat = true;
    std::cout << " | !!! Bob bought a flat for " << cost.flat << " RUB !!!" << std::endl;
}

void bob_property_deduction()
{
    if (month != 4 || bob.having_flat == false) return;
    if (bob_tax.year_ndfl <= 0 || bob_tax.property_left <= 0) return;

    if (bob_tax.year_ndfl > bob_tax.property_left) bob_tax.year_ndfl = bob_tax.property_left;
    bob.cash += bob_tax.year_ndfl;
    bob_tax.property_left -= bob_tax.year_ndfl;
    bob_tax.year_ndfl = 0;
}

//FOOD
void bob_coffee()
{
    if (bob.having_job == true) bob.cash -= bob_food.coffee * 10;
}

void bob_lunch()
{
    if (bob.having_job == true) bob.cash -= bob_food.lunch * 12;
}

void bob_delivery()
{
    if (rand()%100 >= 30) return;
    if (bob.cash + bob.investment < 20'000) return;

    bob.cash -= bob_food.delivery;
    bob_social.happiness += 2;
}

void bob_buy_seeds()
{
    if (month == 4) bob.cash -= bob_food.seeds;
}

void bob_harvest()
{
    if (month == 9) bob.cash += bob_food.harvest;
}

//CARE
void bob_get_gym()
{
    if (bob_care.have_gym == true) return;
    if (bob.cash + bob.investment < 40'000) return;

    bob_care.have_gym = true;
    std::cout << " | Bob joined a gym." << std::endl;
}

void bob_gym_payment()
{
    if (bob_care.have_gym == false) return;

    bob.cash -= bob_care.gym;
    if (bob.health < 100) bob.health += 2;
}

void bob_quit_gym()
{
    if (bob_care.have_gym == false) return;
    if (bob.cash + bob.investment > 10'000) return;

    bob_care.have_gym = false;
}

void bob_vitamins()
{
    if (month > 4 && month < 11) return;

    bob.cash -= bob_care.vitamins;
    if (bob.health < 100) bob.health += 1;
}

void bob_haircut()
{
    if (month % 2 == 0) bob.cash -= bob_care.haircut;
}

void bob_cosmetics()
{
    if (month % 3 == 0) bob.cash -= bob_care.cosmetics;
}

void bob_glasses()
{
    if (rand()%100 >= 2) return;

    bob.cash -= bob_care.glasses;
    bob_tax.year_medical += bob_care.glasses;
}

//STUDY
void bob_start_study()
{
    if (bob_study.studying == true || bob_study.finished == true) return;
    if (bob.cash + bob.investment < 150'000) return;

    bob.cash -= bob_study.course;
    bob_study.studying = true;
    std::cout << " | Bob started courses." << std::endl;
}

void bob_studying()
{
    if (bob_study.studying == false) return;

    bob_study.months++;
    bob_social.happiness -= 2;
}

void bob_finish_study()
{
    if (bob_study.studying == false || bob_study.months < 6) return;

    bob_study.studying = false;
    bob_study.finished = true;
    bob.salary += bob.salary * 0.15;
    std::cout << " | Bob finished courses." << std::endl;
}

//SOCIAL
void bob_help_parents()
{
    if (bob.cash + bob.investment < 40'000) return;

    bob.cash -= bob_social.parents_help;
    bob_social.happiness += 3;
}

void bob_friend_gift()
{
    if (rand()%100 >= 15) return;

    bob.cash -= bob_social.gift;
    bob_social.happiness += 4;
}

void bob_cinema()
{
    if (rand()%100 >= 40) return;

    bob.cash -= bob_social.cinema;
    bob_social.happiness += 3;
}

void bob_theatre()
{
    if (rand()%100 >= 8) return;
    if (bob.cash + bob.investment < 30'000) return;

    bob.cash -= bob_social.theatre;
    bob_social.happiness += 6;
}

void bob_debt_stress()
{
    if (bob_loan.debt > 0) bob_social.happiness -= 5;
}

void bob_happiness_limit()
{
    if (bob_social.happiness > 100) bob_social.happiness = 100;
    if (bob_social.happiness < 0) bob_social.happiness = 0;
}

void bob_bad_mood()
{
    if (bob_social.happiness > 30) return;

    bob.health -= 3;
    std::cout << " | Bob is sad." << std::endl;
}

//THINGS
void bob_things_aging()
{
    bob_things.phone_age++;
    bob_things.laptop_age++;
}

void bob_new_phone()
{
    if (bob_things.phone_age < 36 || bob.cash + bob.investment < 100'000) return;

    bob.cash -= bob_things.phone;
    bob_things.phone_age = 0;
    std::cout << " | Bob bought a new phone." << std::endl;
}

void bob_new_laptop()
{
    if (bob_things.laptop_age < 60 || bob.cash + bob.investment < 200'000) return;

    bob.cash -= bob_things.laptop;
    bob_things.laptop_age = 0;
    std::cout << " | Bob bought a new laptop." << std::endl;
}

void bob_buy_furniture()
{
    if (bob.having_flat == false || bob_things.have_furniture == true) return;
    if (bob.cash + bob.investment < 150'000) return;

    bob.cash -= bob_things.furniture;
    bob_things.have_furniture = true;
    bob_social.happiness += 10;
}

//EXTRA
void bob_freelance()
{
    if (bob.ill == true || rand()%100 >= 10) return;

    bob.cash += bob_extra.freelance;
}

void bob_sell_old_things()
{
    if (month == 3) bob.cash += bob_extra.old_things;
}

void bob_birthday_money()
{
    if (month != 5) return;

    bob.cash += bob_extra.present;
    bob_social.happiness += 5;
}

void bob_save_cashback()
{
    bob_extra.cashback += cost.products * 0.01;
}

void bob_get_cashback()
{
    if (month != 12) return;

    bob.cash += bob_extra.cashback;
    bob_extra.cashback = 0;
}

//INFLATION
void bob_index_small_costs()
{
    if (month != 1) return;

    bob_food.coffee += bob_food.coffee * 0.08;
    bob_food.lunch += bob_food.lunch * 0.08;
    bob_food.delivery += bob_food.delivery * 0.08;
    bob_food.seeds += bob_food.seeds * 0.07;
    bob_food.harvest += bob_food.harvest * 0.07;
    bob_care.gym += bob_care.gym * 0.07;
    bob_care.vitamins += bob_care.vitamins * 0.07;
    bob_care.haircut += bob_care.haircut * 0.08;
    bob_care.cosmetics += bob_care.cosmetics * 0.07;
    bob_care.glasses += bob_care.glasses * 0.06;
}

void bob_index_other_costs()
{
    if (month != 1) return;

    bob_study.course += bob_study.course * 0.07;
    bob_social.parents_help += bob_social.parents_help * 0.06;
    bob_social.gift += bob_social.gift * 0.06;
    bob_social.cinema += bob_social.cinema * 0.08;
    bob_social.theatre += bob_social.theatre * 0.08;
    bob_things.phone += bob_things.phone * 0.05;
    bob_things.laptop += bob_things.laptop * 0.05;
    bob_things.furniture += bob_things.furniture * 0.06;
    bob_extra.freelance += bob_extra.freelance * 0.05;
}

void bob_index_last_costs()
{
    if (month != 1) return;

    bob_other.bank_card += bob_other.bank_card * 0.05;
    bob_other.charity += bob_other.charity * 0.05;
    bob_other.trip += bob_other.trip * 0.08;
    bob_other.checkup += bob_other.checkup * 0.07;
    bob_other.flat_insurance += bob_other.flat_insurance * 0.05;
    bob_other.flood_repair += bob_other.flood_repair * 0.08;
}

//OTHER
void bob_card_payment()
{
    if (bob.cash > 0) bob.cash -= bob_other.bank_card;
}

void bob_charity()
{
    if (month != 12 || bob.cash + bob.investment < 30'000) return;

    bob.cash -= bob_other.charity;
    bob_social.happiness += 3;
}

void bob_lottery()
{
    if (rand()%100 >= 10) return;

    bob.cash -= bob_other.lottery;
    if (rand()%100 >= 2) return;

    bob.cash += bob_other.lottery_win;
    std::cout << " | Bob won the lottery!" << std::endl;
}

void bob_weekend_trip()
{
    if (month != 6 || bob.cash + bob.investment < 100'000) return;

    bob.cash -= bob_other.trip;
    bob_social.happiness += 8;
}

void bob_medical_checkup()
{
    if (month != 3 || bob.cash + bob.investment < 30'000) return;

    bob.cash -= bob_other.checkup;
    bob_tax.year_medical += bob_other.checkup;
    if (bob.health < 100) bob.health += 3;
}

void bob_flat_insurance()
{
    if (bob.having_flat == false || month != 1) return;

    bob.cash -= bob_other.flat_insurance;
}

void bob_flood()
{
    if (bob.having_flat == false || rand()%100 >= 1) return;

    bob.cash -= bob_other.flood_repair;
    bob_social.happiness -= 10;
    std::cout << " | Neighbors flooded Bob's flat!" << std::endl;
}

void bob_lose_wallet()
{
    if (rand()%100 >= 1 || bob.cash < bob_other.lost_wallet) return;

    bob.cash -= bob_other.lost_wallet;
    bob_social.happiness -= 5;
    std::cout << " | Bob lost his wallet." << std::endl;
}

//CAR
void bob_car_breaking()
{
    if (rand()%100 >= 10) return;

    bob.cash -= cost.car_repair;
    std::cout << " | Bob's car broke down!" << std::endl;
}

void bob_car_aging()
{
    if (bob.having_car == true) car_age++;
}

void bob_car_fuel()
{
    if (bob.having_car == false) return;

    bob.cash -= cost.fuel;
    bob_car_breaking();
}

void bob_buy_car()
{
    if (bob.having_car == true || bob.having_flat == false || bob.investment < 2'000'000) return;

    bob_withdraw_investment();
    bob.cash -= cost.car;
    bob.having_car = true;
    car_age = 1;
    month_buy_car = month;
    year_buy_car = year;
    std::cout << " | Bob bought a new car." << std::endl;
}

void bob_car_insurance_payment()
{
    if (bob.having_car == false || month != month_buy_car) return;

    bob.cash -= cost.car_insurance;
}

void bob_traffic_fine()
{
    if (bob.having_car == false || rand()%100 > 3) return;

    bob.cash -= cost.traffic_fine;
    std::cout << " | Bob get traffic fine." << std::endl;
}

//STATISTIC
void bob_count_months()
{
    bob_other.months++;
    if (bob_loan.debt > 0) bob_other.debt_months++;
}

void print_bob_state()
{
    std::cout << "   Health: " << bob.health << std::endl;
    std::cout << "   Happiness: " << bob_social.happiness << std::endl;
    std::cout << "   Flat price: " << cost.flat << " RUB" << std::endl;
    std::cout << "   Loan debt: " << bob_loan.debt << " RUB" << std::endl;
}

void bob_print_life_result()
{
    std::cout << "Months: " << bob_other.months << std::endl;
    std::cout << "Months with loan: " << bob_other.debt_months << std::endl;

    if (bob.having_flat == true && bob_social.happiness >= 60) {
        std::cout << "Bob has a good life." << std::endl;
    }
    else if (bob_loan.debt > 500'000) {
        std::cout << "Bob has a hard life." << std::endl;
    }
    else {
        std::cout << "Bob has an ordinary life." << std::endl;
    }
}

//EVENTS
void bob_small_events()
{
    bob_index_small_costs();
    bob_index_other_costs();
    bob_things_aging();
    bob_freelance();
    bob_sell_old_things();
    bob_birthday_money();
    bob_harvest();
    bob_get_cashback();
    bob_coffee();
    bob_lunch();
    bob_delivery();
    bob_buy_seeds();
    bob_save_cashback();
    bob_get_gym();
    bob_quit_gym();
    bob_gym_payment();
    bob_vitamins();
    bob_haircut();
    bob_cosmetics();
    bob_glasses();
    bob_start_study();
    bob_studying();
    bob_finish_study();
    bob_help_parents();
    bob_friend_gift();
    bob_cinema();
    bob_theatre();
    bob_new_phone();
    bob_new_laptop();
    bob_buy_furniture();
    bob_debt_stress();
    bob_happiness_limit();
    bob_bad_mood();
}

void bob_other_events()
{
    bob_index_last_costs();
    bob_card_payment();
    bob_charity();
    bob_lottery();
    bob_weekend_trip();
    bob_medical_checkup();
    bob_flat_insurance();
    bob_flood();
    bob_lose_wallet();
    bob_happiness_limit();
    bob_count_months();
}

void bob_simulation()
{
    while ((bob.having_flat == false || bob_other.months < 120) && bob_loan.debt < 3'000'000 && year < 2066){

        std::cout << "Month: " << month << ", Year: " << year << std::endl;

        bob_get_job();
        bob_lengthing_job();
        bob_counter_sick_leave_coef();
        bob_counter_paid_sick_leave();
        bob_update_MROT();
        bob_get_second_job();
        bob_ill();
        bob_quit_second_job();

        //Income
        bob_salary();
        bob_second_salary();
        bob_unemployment();
        bob_count_year_salary();
        bob_medical_deduction();
        bob_property_deduction();

        //Expenditure
        bob_rent();
        bob_utilities();
        bob_heating();
        bob_internet();
        bob_transport();
        bob_buy_products();
        bob_buy_clothes();
        bob_buying_medicines();
        bob_dentist();
        bob_hobby();
        bob_broken_appliance();
        bob_get_cat();
        bob_cat_food();
        bob_cat_vet();
        bob_health_check();

        //bank
        bob_loan_percent();
        bob_pay_loan();
        bob_investing();
        bob_investment_profit();
        bob_buy_flat();

        //car
        bob_buy_car();
        bob_car_aging();
        bob_car_fuel();
        bob_car_insurance_payment();
        bob_traffic_fine();

        bob_small_events();
        bob_other_events();
        bob_take_loan();

        bob_inflation_calculate();

        bob_print_monthly_output();
        print_bob_state();

        month++;
        if (month == 13){
            year++;
            month = 1;
        }
    }
}

int main()
{
    srand(time(NULL));

    std::cout << "========== ALICE ==========" << std::endl;
    inflation_init();
    cost_init();
    bank_init();
    alice_init();
    simulation();
    print_output();
    print_life_result();

    std::cout << "========== BOB ==========" << std::endl;
    bob_start();
    bob_simulation();
    bob_print_output();
    bob_print_life_result();
}




