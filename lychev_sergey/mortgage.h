// ============================================================
// Ипотека: параметры, взятие, ежемесячный платёж и досрочное
// погашение
// ============================================================

#ifndef MORTGAGE_H
#define MORTGAGE_H

#include "person.h"
#include "bank.h"

// Первоначальный взнос (25% от стоимости квартиры)
constexpr double MORTGAGE_DOWN_PERCENT  = 25.0;

// Годовая ставка по ипотеке (11%)
constexpr double MORTGAGE_RATE_YEAR     = 11.0;

// Срок ипотеки по умолчанию (20 лет)
constexpr int    MORTGAGE_YEARS         = 20;

// Сколько ежемесячных расходов должно быть в запасе,
// чтобы досрочно гасить ипотеку (подушка безопасности)
constexpr int    MORTGAGE_BUFFER_MONTHS = 3;

// На сколько продлеваем ипотеку при реструктуризации (5 лет)
constexpr int    MORTGAGE_RESTRUCTURE_MONTHS = 5 * 12;

// Аннуитетный платёж по ипотеке (обертка над bank_annuity)
RUB mortgage_annuity(RUB body, double rate_year_percent, int months);

// Взятие ипотеки. Возвращает false, если не хватает на первый взнос
// или платёж превышает 50% дохода
bool mortgage_take           (Person& p, RUB price, int year, int month);

// Ежемесячная оплата ипотеки
void mortgage_pay            (Person& p);

// Досрочное погашение (если есть свободные деньги сверх буфера)
void mortgage_try_early_repay(Person& p, int year, int month);

#endif
