#include "Employment.h"


Emloyment::Employment(unsigned int id, unsigned int person_id, unsigned int employer_id,
                    unsigned long long salary, unsigned int start_month, unsigned int end_month,
                    unsigned int start_year, unsigned int end_year, bool is_available)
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
}


unsigned long long Employment::calculate_salary(){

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