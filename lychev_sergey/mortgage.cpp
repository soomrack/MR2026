// ============================================================
// Логика ипотечного кредитования. Ипотека отличается от обычного
// кредита тем, что она привязана к квартире (залогу)
// ============================================================

#include "mortgage.h"

#include <cmath>

// Просто перенаправляем вызов в общую банковскую функцию
RUB mortgage_annuity(RUB body, double rate_year_percent, int months)
{
    return bank_annuity(body, rate_year_percent, months);
}

// Попытка взять ипотеку
// Проверяем: нет ли уже ипотеки/квартиры, хватает ли на первый взнос,
// и не слишком ли большая платёж по сравнению с доходом
bool mortgage_take(Person& p, RUB price, int year, int month)
{
    (void)year;
    (void)month;

    if (p.has_mortgage || p.has_apartment) {
        return false;
    }

    // Считаем первоначальный взнос (25% от цены)
    double down_raw = static_cast<double>(price) * MORTGAGE_DOWN_PERCENT / 100.0;
    RUB down = static_cast<RUB>(down_raw);

    // Смотрим, сколько у человека есть ВСЕГО (наличка + вклад)
    RUB total = p.cash;
    if (p.deposit_acc >= 0) {
        total += bank_balance(*p.bank, p.deposit_acc);
    }
    
    if (total < down) {
        return false;
    }

    // Тело кредита = цена за вычетом взноса
    RUB body = price - down;
    
    // Считаем платёж на 20 лет (240 месяцев)
    RUB payment = mortgage_annuity(body, MORTGAGE_RATE_YEAR, MORTGAGE_YEARS * 12);

    // Проверяем, потянет ли человек платёж
    // По правилам банка, платёж не должен превышать 50% дохода
    RUB monthly_income = p.salary + p.salary2;
    if (monthly_income == 0) {
        return false;
    }
    if (payment > monthly_income * 5 / 10) {
        return false;
    }

    // Если налички на взнос не хватает, снимаем с вклада
    if (p.cash < down) {
        person_ensure_cash(p, down);
    }
    if (p.cash < down) {
        return false;
    }

    // Оплачиваем взнос
    p.cash -= down;

    // Оформляем ипотеку
    p.mortgage_debt        = body;
    p.mortgage_payment     = payment;
    p.mortgage_months_left = MORTGAGE_YEARS * 12;
    p.has_mortgage         = true;
    p.has_apartment        = true;
    p.apartment_price      = price;
    p.rent                 = 0; // Больше не платим за съёмное жилье

    // Ставим флаг, что ипотека только что взята
    // Это нужно, чтобы не списать первый платёж в этом же месяце
    p.mortgage_newly_opened = true;

    return true;
}

// Ежемесячная оплата ипотеки
void mortgage_pay(Person& p)
{
    if (!p.has_mortgage) {
        return;
    }
    if (!p.alive || p.bankrupt) {
        return;
    }

    // Если ипотека взята в этом же месяце, первый платёж пропускаем
    // Платить начнем со следующего месяца
    if (p.mortgage_newly_opened) {
        p.mortgage_newly_opened = false;
        return;
    }

    // Считаем, какая часть платежа уходит на проценты
    const double r_month = monthly_rate_from_year_percent(MORTGAGE_RATE_YEAR);
    double interest_raw = static_cast<double>(p.mortgage_debt) * r_month;
    RUB interest = static_cast<RUB>(std::llround(interest_raw));

    // Тело кредита гасится на разницу между платежом и процентами
    RUB body_part = p.mortgage_payment - interest;

    // Защита от отрицательного тела (если проценты вдруг больше платежа)
    if (body_part < 0) {
        body_part = 0;
    }
    if (body_part > p.mortgage_debt) {
        body_part = p.mortgage_debt;
    }

    // Фактический платёж. В последний месяц он может быть меньше
    // обычного, потому что тело кредита уже кончилось
    RUB actual_payment = interest + body_part;

    // Списываем деньги и обновляем долг
    p.mortgage_debt               -= body_part;
    p.total_mortgage_interest     += interest;
    p.mortgage_interest_this_year += interest;
    
    p.cash          -= actual_payment;
    p.total_expense += actual_payment;
    p.mortgage_months_left--;

    // Если долг закрыт — ипотека закончена
    if (p.mortgage_debt <= 0) {
        p.has_mortgage  = false;
        p.mortgage_debt = 0;
        return;
    }

    // Если срок вышел, а долг остался — реструктуризация
    // Банк не прощает долг, а продлевает срок (на 5 лет)
    // За это человеку сильно снижают кредитный рейтинг
    if (p.mortgage_months_left <= 0) {
        p.mortgage_months_left = MORTGAGE_RESTRUCTURE_MONTHS;
        
        p.mortgage_payment = mortgage_annuity(p.mortgage_debt,
                                              MORTGAGE_RATE_YEAR,
                                              p.mortgage_months_left);
                                              
        person_change_credit_score(p, -50);
    }
}

// Досрочное погашение ипотеки
// Работает так: если налички больше, чем 3 месячных расхода (буфер),
// то 30% от излишка отправляем на досрочное погашение долга
void mortgage_try_early_repay(Person& p, int year, int month)
{
    (void)year;
    (void)month;

    if (!p.has_mortgage) {
        return;
    }
    if (!p.alive || p.bankrupt) {
        return;
    }

    // Считаем подушку безопасности (3 месяца жизни)
    RUB buffer = person_monthly_expenses(p) * MORTGAGE_BUFFER_MONTHS;
    
    // Если налички меньше буфера - не трогаем ипотеку
    if (p.cash <= buffer) {
        return;
    }

    // Излишек
    RUB extra = p.cash - buffer;
    
    // Отправляем 30% излишка на досрочное погашение
    double repay_raw = static_cast<double>(extra) * 0.30;
    RUB to_repay = static_cast<RUB>(repay_raw);
    
    // Не можем заплатить больше, чем осталось долга
    if (to_repay > p.mortgage_debt) {
        to_repay = p.mortgage_debt;
    }

    p.mortgage_debt -= to_repay;
    p.cash          -= to_repay;

    // Если закрыли долг полностью
    if (p.mortgage_debt <= 0) {
        p.has_mortgage  = false;
        p.mortgage_debt = 0;
    }
}
