#pragma once

#include "Human.h"                                                // Human state

constexpr int SALARY_INDEXATION_MONTH = 12;                       // Indexation and promotion in December
constexpr double DEFAULT_SALARY_INDEXATION = 4.5;                 // Yearly salary indexation %
constexpr double PROMOTION_CHANCE = 0.20;                         // Promotion chance in December
constexpr double PROMOTION_FACTOR = 1.10;                         // +10% salary on promotion
constexpr int PROMOTION_MIN_RATING = 75;                          // Min work rating for promotion

constexpr int WORK_RATING_START = 70;                             // Starting work rating
constexpr int WORK_RATING_MAX = 100;                              // Max work rating
constexpr int WORK_RATING_DEPRESSION_HIT = -6;                    // Monthly rating change in depression
constexpr int WORK_RATING_LOW_MOOD_HIT = -3;                      // Monthly rating change when happiness < 30
constexpr int WORK_RATING_GOOD_MOOD_BONUS = 2;                    // Monthly rating change when happiness > 70
constexpr int WORK_RATING_NORMAL_RECOVERY = 1;                    // Monthly rating recovery

constexpr double DISMISSAL_CHANCE_TOP = 0.001;                    // Dismissal chance at rating >= 80
constexpr double DISMISSAL_CHANCE_NORMAL = 0.005;                 // Dismissal chance at rating 50..79
constexpr double DISMISSAL_CHANCE_LOW = 0.03;                     // Dismissal chance at rating 30..49
constexpr double DISMISSAL_CHANCE_CRITICAL = 0.10;                // Dismissal chance at rating < 30
constexpr double DISMISSAL_CHANCE_PROBATION = 0.05;               // Dismissal chance on probation

constexpr double NEW_JOB_CHANCE = 0.25;                           // Monthly chance to find a job
constexpr double NEW_JOB_SALARY_FACTOR = 0.90;                    // New salary = 90% of old
constexpr int NEW_JOB_START_RATING = 60;                          // Starting rating on new job
constexpr int PROBATION_MONTHS = 3;                               // Probation length

constexpr int SIDE_JOB_DEFICIT_MONTHS = 2;                        // Deficit months before side job
constexpr int SIDE_JOB_DURATION_MONTHS = 6;                       // Side job length
constexpr RUB DEFAULT_SIDE_JOB_INCOME = 30000;                    // Side job gross pay

constexpr RUB BONUS_AMOUNT = 50000;                               // Max gross bonus at rating 100
constexpr double CASHBACK_RATE = 0.01;                            // Cashback on food
constexpr RUB GIFT_MIN = 5000;                                    // Min gift
constexpr RUB GIFT_MAX = 30000;                                   // Max gift
constexpr RUB INHERITANCE_MIN = 300000;                           // Min inheritance
constexpr RUB INHERITANCE_MAX = 1500000;                          // Max inheritance

RUB income_apply_salary(Human& h);                                // Pay monthly salary or benefits
void income_set_second_job(Human& h, bool active, RUB monthly_salary);   // Set second job
void income_update_side_job(Human& h);                            // Track deficits and side job

double income_sick_leave_share(const Human& h);                   // Sick pay share by experience
RUB income_unemployment_benefit(const Human& h);                  // Benefit for this unemployment month
void income_update_work_rating(Human& h);                         // Update work rating from mood
double income_dismissal_chance(const Human& h);                   // Monthly dismissal risk
bool income_try_dismissal(Human& h, int year, int month);         // Roll dismissal
bool income_try_new_job(Human& h, int year, int month);           // Roll job search

bool income_try_promotion(Human& h, int year, int month);         // Roll December promotion
RUB income_try_bonus(Human& h, int year, int month);              // Roll work bonus
RUB income_track_deposit_interest(Human& h);                      // Record deposit interest in stats
RUB income_apply_tax_refund(Human& h, int year, int month);       // April tax refund
RUB income_apply_cashback(Human& h);                              // Food cashback
RUB income_apply_gift(Human& h, int year, int month);             // Cash gift
RUB income_apply_inheritance(Human& h, int year, int month);      // Inheritance
