// ============================================================
// Реализация кредитной логики. Включает в себя оценку заемщика
// (процент и лимит), обработку ухода в минус и досрочное погашение
// ============================================================

#include "borrow.h"

// ============================================================
// Внутренние хелперы (определение ставки и лимита)
// ============================================================

namespace {

// Возвращает годовую ставку по потребительскому кредиту
// в зависимости от кредитного рейтинга
int score_to_consumer_rate(int score)
{
    if (score >= 750) return 22; // Отличный рейтинг — самая низкая ставка
    if (score >= 650) return 26;
    if (score >= 550) return 30;
    return 35;                   // Плохой рейтинг — грабительская ставка
}

// Возвращает максимальную сумму потребительского кредита
// в зависимости от кредитного рейтинга
RUB score_to_consumer_limit(int score)
{
    if (score >= 750) return 500000;
    if (score >= 650) return 300000;
    if (score >= 550) return 200000;
    return 100000;
}

// Объявление человека банкротом
//
// банк закрывает все счета (кредиты и вклады),
// человек теряет квартиру, машину и все накопления
// После этого он живёт в режиме жёсткой экономии
void person_bankrupt(Person& p)
{
    p.bankrupt = true;
    person_change_credit_score(p, -200); // Рейтинг рушится

    // Закрываем все банковские кредиты (долги прощаются, но счета сгорают)
    for (int i = 0; i < p.loan_count; ++i) {
        if (p.loan_accs[i] >= 0) {
            bank_close_account(*p.bank, p.loan_accs[i]);
        }
    }

    // Закрываем все микрозаймы
    if (p.mfo) {
        for (int i = 0; i < p.mfo_count; ++i) {
            if (p.mfo_accs[i] >= 0) {
                bank_close_account(*p.mfo, p.mfo_accs[i]);
            }
        }
    }

    // Закрываем вклад (деньги уходят на погашение долгов)
    if (p.deposit_acc >= 0) {
        bank_close_account(*p.bank, p.deposit_acc);
    }

    // Обнуляем всё имущество и деньги
    p.cash                  = 0;
    p.mortgage_debt         = 0;
    p.mortgage_payment      = 0;
    p.mortgage_months_left  = 0;
    p.has_mortgage          = false;
    p.has_apartment         = false; // Квартира уходит за долги

    // Включаем режим экономии
    person_bankrupt_austerity(p);
}

} // namespace

// ============================================================
// Обработка дефицита бюджета
// ============================================================

// Вызывается, если после всех расходов наличка ушла в минус
// 
// Логика: 
// 1. Пробуем снять деньги с вклада (person_ensure_cash)
// 2. Если не помогло - идем в банк за кредитом
// 3. Если банк отказал - идем в МФО
// 4. Если и там отказали - объявляем банкротство
void borrow_handle_deficit(Person& p, int year, int month)
{
    if (!p.alive || p.bankrupt) {
        return;
    }
    if (p.cash >= 0) {
        return; // Всё хорошо, дефицита нет
    }

    // Шаг 1: Пытаемся закрыть минус за счет вклада + 50к подушка
    person_ensure_cash(p, 50000);
    if (p.cash >= 0) {
        return;
    }

    // Если дошли сюда, значит вклада не хватило
    // Сумма, которая нужна, чтобы выйти в ноль + небольшой запас
    RUB need = -p.cash + 5000;

    // Шаг 2: Пытаемся взять кредит в банке
    if (p.credit_score >= 500 && p.loan_count < MAX_CREDITS) {
        RUB limit = score_to_consumer_limit(p.credit_score);
        int rate  = score_to_consumer_rate(p.credit_score);

        // Открываем кредитный счет
        int acc = bank_open_account(*p.bank, AccountKind::Loan,
                                    rate, limit, year, month);
        if (acc >= 0) {
            // Берем либо столько, сколько нужно, либо сколько дает лимит
            RUB take = (need < limit) ? need : limit;
            
            // Пробуем снять деньги
            if (bank_withdraw(*p.bank, acc, take)) {
                p.cash += take;
                p.loan_accs[p.loan_count] = acc;
                p.loan_count++;
                
                p.credits_taken++;
                p.total_borrowed += take;
                person_change_credit_score(p, -5); // Рейтинг падает
            } else {
                // Если снять не удалось - закрываем пустой счет
                bank_close_account(*p.bank, acc);
            }
        }
    }
    
    if (p.cash >= 0) {
        return; // Кредит спас ситуацию
    }

    // Шаг 3: Пытаемся взять микрозайм в МФО
    if (p.mfo && p.mfo_count < MAX_CREDITS) {
        RUB need_mfo = -p.cash + 5000;

        int acc = bank_open_account(*p.mfo, AccountKind::Loan,
                                    MFO_RATE_YEAR, MFO_LIMIT, year, month);
        if (acc >= 0) {
            RUB take = (need_mfo < MFO_LIMIT) ? need_mfo : MFO_LIMIT;
            
            if (bank_withdraw(*p.mfo, acc, take)) {
                p.cash += take;
                p.mfo_accs[p.mfo_count] = acc;
                p.mfo_count++;
                
                p.micro_taken++;
                p.total_borrowed += take;
                person_change_credit_score(p, -20);
            } else {
                bank_close_account(*p.mfo, acc);
            }
        }
    }

    if (p.cash >= 0) {
        return;
    }

    // Шаг 4: Если ни банк, ни МФО не помогли — банкротство
    person_bankrupt(p);
}

// ============================================================
// Досрочное погашение
// ============================================================

// Если у человека скопились свободные деньги (сверх подушки безопасности),
// он пытается досрочно закрыть долги
void borrow_try_early_repay(Person& p, int year, int month)
{
    (void)year;
    (void)month;

    if (!p.alive || p.bankrupt) {
        return;
    }

    // Считаем подушку безопасности: 3 месяца обычных расходов
    RUB buffer = person_monthly_expenses(p) * 3;
    if (p.cash <= buffer) {
        return; // Свободных денег нет
    }

    // Свободные деньги
    RUB extra = p.cash - buffer;

    // Сначала гасим МФО, там ставка 240% годовых, потом банк
    
    // Шаг 1: Гасим микрозаймы
    if (p.mfo) {
        for (int i = 0; i < p.mfo_count; ++i) {
            if (p.mfo_accs[i] < 0) {
                continue;
            }

            Account* a = bank_get(*p.mfo, p.mfo_accs[i]);
            if (a == nullptr || !a->active || a->balance == 0) {
                continue;
            }

            // Платим либо весь остаток долга, либо сколько есть свободных денег
            RUB pay = (extra < a->balance) ? extra : a->balance;
            
            if (!bank_deposit(*p.mfo, p.mfo_accs[i], pay)) {
                continue;
            }

            p.cash -= pay;
            extra  -= pay;

            // Если долг полностью закрыт — повышаем рейтинг
            if (a->balance == 0) {
                person_change_credit_score(p, +20);
            }

            if (extra <= 0) {
                return; // Деньги закончились
            }
        }
    }

    // Шаг 2: Гасим потребительские кредиты в банке
    for (int i = 0; i < p.loan_count; ++i) {
        if (p.loan_accs[i] < 0) {
            continue;
        }

        Account* a = bank_get(*p.bank, p.loan_accs[i]);
        if (a == nullptr || !a->active || a->balance == 0) {
            continue;
        }

        RUB pay = (extra < a->balance) ? extra : a->balance;
        
        if (!bank_deposit(*p.bank, p.loan_accs[i], pay)) {
            continue;
        }

        p.cash -= pay;
        extra  -= pay;

        if (a->balance == 0) {
            person_change_credit_score(p, +20);
        }

        if (extra <= 0) {
            return;
        }
    }
}
