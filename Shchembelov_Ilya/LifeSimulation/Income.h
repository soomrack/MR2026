#pragma once

#include "Human.h"                                                // Struct and functions for human

constexpr int SALARY_INDEXATION_MONTH = 12;                       // Month of annual salary indexation and promotion review
constexpr double DEFAULT_SALARY_INDEXATION = 4.5;                 // Typical annual salary review in RF commercial companies
constexpr double PROMOTION_CHANCE = 0.20;                         // Chance of salary promotion in December
constexpr double PROMOTION_FACTOR = 1.10;                         // Salary multiplier on promotion
constexpr int PROMOTION_MIN_RATING = 75;                          // Minimum work rating required for promotion

constexpr int WORK_RATING_START = 70;                             // Starting work performance rating
constexpr int WORK_RATING_MAX = 100;                              // Maximum work performance rating
constexpr int WORK_RATING_DEPRESSION_HIT = -6;                    // Monthly work rating loss during depression
constexpr int WORK_RATING_LOW_MOOD_HIT = -3;                      // Monthly work rating loss when happiness < 30
constexpr int WORK_RATING_GOOD_MOOD_BONUS = 2;                    // Monthly work rating gain when happiness > 70
constexpr int WORK_RATING_NORMAL_RECOVERY = 1;                    // Monthly work rating recovery in stable state

constexpr double DISMISSAL_CHANCE_TOP = 0.001;                    // Monthly dismissal chance at work rating >= 80
constexpr double DISMISSAL_CHANCE_NORMAL = 0.005;                 // Monthly dismissal chance at work rating 50..79
constexpr double DISMISSAL_CHANCE_LOW = 0.03;                     // Monthly dismissal chance at work rating 30..49
constexpr double DISMISSAL_CHANCE_CRITICAL = 0.10;                // Monthly dismissal chance at work rating < 30
constexpr double DISMISSAL_CHANCE_PROBATION = 0.05;               // Monthly dismissal chance during probation period

constexpr double NEW_JOB_CHANCE = 0.25;                           // Monthly chance to find a new job while unemployed
constexpr double NEW_JOB_SALARY_FACTOR = 0.90;                    // New job offers 90% of previous salary
constexpr int NEW_JOB_START_RATING = 60;                          // Starting work rating on a new job
constexpr int PROBATION_MONTHS = 3;                               // Standard probation period in RF (ст. 70 ТК РФ)

constexpr int SIDE_JOB_DEFICIT_MONTHS = 2;                        // Consecutive deficit months before taking a side job
constexpr int SIDE_JOB_DURATION_MONTHS = 6;                       // Duration of temporary side job in months
constexpr RUB DEFAULT_SIDE_JOB_INCOME = 30000;                    // Default monthly gross income from side job

constexpr RUB BONUS_AMOUNT = 50000;                               // Maximum monthly/quarterly gross bonus at rating 100
constexpr double CASHBACK_RATE = 0.01;                            // Debit card cashback share on monthly food spending
constexpr RUB GIFT_MIN = 5000;                                    // Minimum random cash gift
constexpr RUB GIFT_MAX = 30000;                                   // Maximum random cash gift
constexpr RUB INHERITANCE_MIN = 300000;                           // Minimum inheritance amount
constexpr RUB INHERITANCE_MAX = 1500000;                          // Maximum inheritance amount

RUB income_apply_salary(Human& h);                                // Function pays contractual salary or benefits after NDFL and garnishment
void income_set_second_job(Human& h, bool active, RUB monthly_salary);   // Function configures permanent second job
void income_update_side_job(Human& h);                            // Function tracks deficits and starts or stops temporary side job

double income_sick_leave_share(const Human& h);                   // Function returns sick leave pay share by insurance experience
RUB income_unemployment_benefit(const Human& h);                  // Function calculates RF unemployment benefit for current month
void income_update_work_rating(Human& h);                         // Function updates work performance rating from mood and depression
double income_dismissal_chance(const Human& h);                   // Function returns monthly dismissal probability by work rating
bool income_try_dismissal(Human& h, int year, int month);         // Function rolls dismissal risk and starts unemployment
bool income_try_new_job(Human& h, int year, int month);           // Function rolls job search with probation period

bool income_try_promotion(Human& h, int year, int month);         // Function tries December salary promotion by 10%
RUB income_try_bonus(Human& h, int year, int month);              // Function tries work bonus depending on rating and depression
RUB income_track_deposit_interest(Human& h);                      // Function records interest accrued on savings account this month
RUB income_apply_tax_refund(Human& h, int year, int month);       // Function applies April tax deduction and logs it
RUB income_apply_cashback(Human& h);                              // Function credits debit card cashback on food spending
RUB income_apply_gift(Human& h, int year, int month);             // Function credits random cash gift
RUB income_apply_inheritance(Human& h, int year, int month);      // Function credits random inheritance amount
