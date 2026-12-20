#pragma once


class Employment{
    private:
        unsigned int id;
        unsigned int person_id;
        unsigned int employer_id;
        unsigned long long salary;

        unsigned int start_month;
        unsigned int end_month;
        unsigned int start_year;
        unsigned int end_year;
        
        bool is_available;

    public:
        Employment(unsigned int id, unsigned int person_id, unsigned int employer_id,
                    unsigned long long salary, unsigned int start_month, unsigned int end_month,
                    unsigned int start_year, unsigned int end_year, bool is_available)
            
                    
        unsigned long long calculate_salary();
        bool check_status();
        void terminate();
        void set_salary(unsigned long long salary);       
}