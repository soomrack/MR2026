#pragma once
#include <random>


class Employment{
    private:
        unsigned int id;
        unsigned int person_id;
        unsigned int employer_id;
        unsigned long long salary;
        double chance_bonus;

        unsigned int start_month;
        unsigned int end_month;
        unsigned int start_year;
        unsigned int end_year;
        
        bool is_available;
 

    public:
        Employment(unsigned int id, unsigned int person_id, unsigned int employer_id,
                    unsigned long long salary,  double chance_bonus, unsigned int start_month, 
                    unsigned int end_month, unsigned int start_year, unsigned int end_year,
                    bool is_available);
            
                    
        unsigned long long calculate_gross(int experience, int passes, std::mt19937& gen);
        bool check_status();
        void terminate();
        void set_salary(unsigned long long sellary);
        void set_bonus_chance(double chance_bonus);
        unsigned long long calculate_sick_payment(int experience);
        int get_employer_id();
};