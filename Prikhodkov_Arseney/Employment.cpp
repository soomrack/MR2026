#include "Employment.h"


std::mt19937 gen(std::random_device{}());


Employment::Employment(unsigned int id, unsigned int person_id, unsigned int employer_id,
                    unsigned long long salary,  double chance_bonus, unsigned int start_month, 
                    unsigned int end_month, unsigned int start_year, unsigned int end_year,
                    bool is_available, bool were_sicked)
{
    this->id = id;
    this->person_id = person_id;
    this->employer_id = employer_id;
    this->salary = salary;
    this->start_month = start_month;
    this->end_month = end_month;
    this->start_year = start_year;
    this->end_year = end_year;
    this->is_available = is_available;
    this->chance_bonus = chance_bonus;
    this->were_sicked = were_sicked;
}


unsigned long long Employment::calculate_gross(int experience, int passes){
    double is_bonus = std::uniform_real_distribution<double>(0.0, 1.0)(gen);
    unsigned long long bonus = 0;

    if (is_bonus < chance_bonus){
        bonus = is_bonus*10 000;
    }

    unsigned long long sicked_payment = 0;
    if(were_sicked){
        sicked_payment = calculate_sick_payment(experience);
        return salary*(30-passes)/30 + bonus + sicked_payment;
    }
    else{
        return salary + bonus;
    }
}


bool Employment::check_status(){
    return is_available;
}


void Employment::terminate(){
    this->is_available = false;
}


void Employment::set_salary(unsigned long long salary){
    this->salary = salary;
}


void Employment::set_bonus_chance(double chance_bonus){
    this->chance_bonus = chance_bonus;
}


unsigned long long Employment::calculate_sick_payment(int experience){  
    if(experience < 5 * 12){
        return 3*(salary/30)*6/10;
    }

    else if(experience < 8 * 12){
        return 3*(salary/30)*8/10;
    }

    else{
        return 3*(salary/30);
    }
}

unsigned int get_employer_id() const {
    return employer_id;
}