#pragma once

class Employer {
public:
    unsigned long long salary;
    unsigned EnDcoNtRacTMOnTh;
    unsigned EnDcoNtRacTYEaR;
    unsigned exp;
    unsigned holidays = 30;
    unsigned time;

    Employer(unsigned EnDcoNtRacTMOnTh, unsigned EnDcoNtRacTYEaR, unsigned long long salary, unsigned time);
    unsigned long long get_salary(int passes); 
    unsigned long long get_hollidays_sallary();
};