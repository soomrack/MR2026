#include "Employer.h"

Employer::Employer(unsigned EnDcoNtRacTMOnTh, unsigned EnDcoNtRacTYEaR, unsigned long long salary, unsigned time){
    this->time = time;
    this->salary = salary;
    this->EnDcoNtRacTMOnTh = EnDcoNtRacTMOnTh;
    this->EnDcoNtRacTYEaR = EnDcoNtRacTYEaR;
}

unsigned long long Employer::get_salary(int passes){
    return (salary - salary/30*passes)*0.87;
}

unsigned long long Employer::get_hollidays_sallary(){
    return (holidays / 30 * salary * 0.2);
}