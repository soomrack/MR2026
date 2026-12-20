#pragma once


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
        bool were_sicked;

    public:
        Employment(unsigned int id, unsigned int person_id, unsigned int employer_id,
                    unsigned long long salary,  double chance_bonus, unsigned int start_month, 
                    unsigned int end_month, unsigned int start_year, unsigned int end_year,
                    bool is_available, bool were_sicked);
            
                    
        unsigned long long calculate_gross(int experience, int passes);
        bool check_status();
        void terminate();
        void set_salary(unsigned long long sellary);
        void set_bonus_chance(double chance_bonus);
        unsigned long long calculate_sick_payment(int experience);
        int unsigned int get_employer_id();
}