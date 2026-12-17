// Лабораторная: моделирование жизни Alice и Bob.
// Alice копит на первый взнос и берёт ипотеку,
// Bob копит на вкладе и покупает квартиру за наличные.
// Сравниваем, у кого через 30 лет больше капитал.
//
// Сборка:  g++ -std=c++17 -Wall -Wextra main.cpp -o life_sim.exe
// Запуск:   life_sim.exe            100 прогонов A/B теста
//           life_sim.exe -1 -s 42   один прогон с помесячной трассировкой
//           life_sim.exe -v -s 42   100 прогонов + подробный лог
//           life_sim.exe -s 123     своё зерно случайности

#include <cstdio>   // printf
#include <cstdlib>  // atoi, rand, srand
#include <cstdarg>  // va_list для лога
#include <cstring>  // strcpy, strcmp
#include <ctime>    // time, clock
#include <cmath>    // pow, ceil, llround


// Глобальный флаг подробного лога (1 = печатать события)

int g_verbose = 0;


// Деньги: вся программа считает в целых рублях (long long),
// чтобы не накапливались ошибки округления

// Округлить дробное число до рублей, не дав переполнить long long
long long money_round(double v) {
    if (v >= 9.2e18)  return 9223372036854775807LL;
    if (v <= -9.2e18) return -9223372036854775807LL - 1;
    return (long long)llround(v);
}

// Годовой процент -> месячный множитель: (1 + r)^12 = 1 + R
double month_rate(double year_percent) {
    if (year_percent <= -100.0) return 0.0; // ниже -100% корня нет
    double r = year_percent / 100.0;
    return pow(1.0 + r, 1.0 / 12.0) - 1.0;
}

// Аннуитетный платёж: body * r * (1+r)^n / ((1+r)^n - 1)
// при нулевой ставке тело просто делится на месяцы
long long annuity(long long body, double year_percent, int months) {
    if (body <= 0 || months <= 0) return 0;

    double r = month_rate(year_percent);
    if (r <= 0.0) {
        return money_round(ceil((double)body / months));
    }

    double pw = pow(1.0 + r, (double)months);
    if (pw <= 1.0) return body; // защита от переполнения pow

    double coef = (r * pw) / (pw - 1.0);
    return money_round(ceil((double)body * coef)); // округление вверх: последний платёж закроет остаток
}

// Проценты за один месяц на сумму
long long accrue(long long amount, double mrate) {
    if (amount == 0 || mrate == 0.0) return 0;
    return money_round((double)amount * mrate);
}

// Инфляция: сколько понадобится денег через months месяцев
long long inflate(long long amount, double year_percent, int months) {
    if (amount == 0 || months <= 0) return amount;
    double f = pow(1.0 + month_rate(year_percent), (double)months);
    return money_round((double)amount * f);
}

// Форматирование суммы: 1234567 -> "1 234 567"; вернуть готовую строку
char* fmt_sum(long long v, char* out) {
    int neg = (v < 0);
    unsigned long long x;
    if (neg) {
        x = (unsigned long long)(-(v + 1)) + 1; // -(LLONG_MIN) не переполнится
    } else {
        x = (unsigned long long)v;
    }

    char digits[32];
    sprintf(digits, "%llu", x);

    int pos = 0;
    if (neg) out[pos++] = '-';

    int len = (int)strlen(digits);
    int tail = len % 3; // сколько цифр до первого пробела
    for (int i = 0; i < len; ++i) {
        if (i > 0 && (i - tail) % 3 == 0) out[pos++] = ' ';
        out[pos++] = digits[i];
    }
    out[pos] = 0;
    return out;
}


// Случайные числа. srand вызывается один раз на прогон,
// поэтому прогон с тем же seed повторяется точно так же.

// Событие с вероятностью p произошло?
int chance(double p) {
    if (p <= 0.0) return 0;
    if (p >= 1.0) return 1;
    return ((double)rand() / RAND_MAX) < p;
}

// Случайное целое от lo до hi включительно
int rnd(int lo, int hi) {
    return lo + (int)((double)rand() / (RAND_MAX + 1.0) * (hi - lo + 1));
}

// Случайная сумма от lo до hi включительно
long long rnd_ll(long long lo, long long hi) {
    return lo + (long long)((double)rand() / (RAND_MAX + 1.0) * (double)(hi - lo + 1));
}


// Лог событий: [2026-09] Alice сообщение
// Печатается только когда включён g_verbose

void log_event(const char* name, int year, int month, const char* fmt, ...) {
    if (!g_verbose) return;
    printf("[%04d-%02d] %-5s ", year, month, name);

    va_list args;
    va_start(args, fmt);
    vprintf(fmt, args);
    va_end(args);

    printf("\n");
}


// Экономика РФ на 2026 год: все настраиваемые числа в одном месте

const long long MROT = 27093;                 // МРОТ с 01.01.2026
const long long MIN_RENT = 20000;             // скромная аренда после банкротства
const long long AUST_FOOD = 15000;            // жёсткая экономия: еда
const long long AUST_UTIL = 5000;             // жёсткая экономия: ЖКХ

const double INFL_FOOD = 7.0;                 // еда, % в год
const double INFL_UTIL = 9.6;                 // ЖКХ, % в год (июльская индексация)
const double INFL_RENT = 6.0;                 // аренда, % в год (пересмотр договора)
const double INFL_HOUSE = 6.5;                // бытовая химия, % в год
const double INFL_CLOTH = 6.0;                // одежда, % в год
const double INFL_PET = 7.5;                  // питомец, % в год
const double INFL_CAR = 8.0;                  // машина, % в год
const int UTIL_MONTH = 7;                     // ЖКХ дорожает в июле
const int RENT_MONTH = 9;                     // аренда пересматривается в сентябре

const long long BENEFIT_MIN = 1863;           // мин. пособие по безработице
const long long BENEFIT_MAX1 = 15886;         // макс. пособие, месяцы 1..3
const long long BENEFIT_MAX2 = 6209;          // макс. пособие, месяцы 4..6
const double BENEFIT_SHARE1 = 0.75;           // 75% зарплаты в месяцы 1..3
const double BENEFIT_SHARE2 = 0.60;           // 60% зарплаты в месяцы 4..6
const int BENEFIT_T1 = 3;                     // длительность первой ступени

const int SICK_MIN_EXP = 6;                   // стаж до 6 мес. -> больничный не выше МРОТ
const int SICK_FULL_EXP = 96;                 // стаж 8+ лет -> 100%
const int SICK_MID_EXP = 60;                  // стаж 5..8 лет -> 80%
const long long SICK_MAX = 207462;            // потолок больничного в месяц


// Параметры симуляции

const int SIM_YEARS = 30;                     // длительность прогона
const int SIM_MONTHS = SIM_YEARS * 12;        // 360 месяцев
const int RUNS = 100;                         // прогонов в A/B тесте
const int START_YEAR = 2026;                  // стартовый год
const int START_MONTH = 9;                    // стартовый месяц (сентябрь)
const double DEPOSIT_RATE = 9.6;              // ставка по вкладу, % годовых
const long long CASH_KEEP = 50000;            // наличные "под рукой", излишек -> на вклад


// Банк: счета трёх типов
//   ACC_DEBIT   - обычный счёт для зарплаты и трат
//   ACC_DEPOSIT - вклад с ежемесячными процентами
//   ACC_LOAN    - кредит, balance означает текущий долг

const int ACC_DEBIT = 0;
const int ACC_DEPOSIT = 1;
const int ACC_LOAN = 2;

const int LOAN_TERM = 36;                     // срок потребкредита, месяцев
const int LOAN_EXTEND = 60;                   // продление при истёкшем сроке с долгом
const double MFO_CAP = 3.0;                   // МФО: долг не больше 3x тела
const int MAX_CREDITS = 3;                    // максимум активных кредитов каждого вида
const int MAX_ACCOUNTS = 400;                 // максимум счетов в одном банке

struct Account {
    int type;                                 // ACC_DEBIT / ACC_DEPOSIT / ACC_LOAN
    char owner[16];                           // владелец
    long long balance;                        // свои деньги или текущий долг
    long long principal;                      // тело кредита (сколько всего взято)
    long long limit;                          // лимит кредита
    long long payment;                        // ежемесячный аннуитетный платёж
    int term_left;                            // осталось месяцев платить
    double rate;                              // годовая ставка, %
    long long accrued;                        // проценты, начисленные в этом месяце
    int active;                               // 1 = счёт открыт
    int opened_year;                          // год открытия
    int opened_month;                         // месяц открытия
};

struct Bank {
    char name[32];                            // название банка
    Account accs[MAX_ACCOUNTS];               // все счета (закрытые тоже)
    int count;                                // сколько счетов открыто за всё время
    long long interest_earned;                // проценты, заработанные на кредитах
    long long interest_paid;                  // проценты, выплаченные по вкладам
    int is_mfo;                               // 1 = МФО (потолок долга x3)
};

// Обнулить банк и задать имя
void bank_init(Bank& b, const char* name, int is_mfo) {
    strcpy(b.name, name);
    b.count = 0;
    b.interest_earned = 0;
    b.interest_paid = 0;
    b.is_mfo = is_mfo;
}

// Открыть счёт, вернуть его номер или -1 при ошибке
int open_account(Bank& b, int type, const char* owner, double rate, long long limit, int year, int month) {
    if (b.count >= MAX_ACCOUNTS) return -1;
    if (rate <= -100.0) return -1;
    if (type == ACC_LOAN && limit <= 0) return -1;

    int i = b.count;
    b.accs[i].type = type;
    strcpy(b.accs[i].owner, owner);
    b.accs[i].balance = 0;
    b.accs[i].principal = 0;
    b.accs[i].limit = (type == ACC_LOAN) ? limit : 0;
    b.accs[i].payment = 0;
    b.accs[i].term_left = (type == ACC_LOAN) ? LOAN_TERM : 0;
    b.accs[i].rate = rate;
    b.accs[i].accrued = 0;
    b.accs[i].active = 1;
    b.accs[i].opened_year = year;
    b.accs[i].opened_month = month;
    b.count++;

    #ifdef DEBUG
    printf("Account #%d opened for %s in %s\n", i, owner, b.name);
    #endif
    return i;
}

// Счёт по номеру или NULL, если номер неверный
Account* get_account(Bank& b, int i) {
    if (i < 0 || i >= b.count) return 0;
    return &b.accs[i];
}

// Можно ли снять сумму: на счёте хватает денег, на кредите хватает лимита
int can_withdraw(Account& a, long long amount) {
    if (amount <= 0) return 0;
    if (a.type == ACC_LOAN) {
        return amount <= a.limit - a.principal;
    }
    return a.balance >= amount;
}

// Можно ли положить: кредит нельзя переплатить больше долга
int can_deposit(Account& a, long long amount) {
    if (amount <= 0) return 0;
    if (a.type == ACC_LOAN) {
        return amount <= a.balance;
    }
    return 1;
}

// Положить деньги на счёт или погасить часть долга
int bank_deposit(Bank& b, int idx, long long amount) {
    Account* a = get_account(b, idx);
    if (a == 0 || !a->active) return 0;
    if (!can_deposit(*a, amount)) return 0;

    if (a->type == ACC_LOAN) {
        a->balance -= amount; // погашение долга
    } else {
        a->balance += amount;
    }
    return 1;
}

// Снять деньги со счёта или взять ещё на кредит
int bank_withdraw(Bank& b, int idx, long long amount) {
    Account* a = get_account(b, idx);
    if (a == 0 || !a->active) return 0;
    if (!can_withdraw(*a, amount)) return 0;

    if (a->type == ACC_LOAN) {
        if (a->term_left <= 0) a->term_left = LOAN_TERM;
        a->principal += amount;
        a->balance += amount;
        a->payment = annuity(a->balance, a->rate, a->term_left); // пересчёт платежа
    } else {
        a->balance -= amount;
    }
    return 1;
}

// Перевод между счетами: сначала обе проверки, потом изменения
int bank_transfer(Bank& b, int from, int to, long long amount) {
    if (amount <= 0 || from == to) return 0;
    Account* src = get_account(b, from);
    Account* dst = get_account(b, to);
    if (src == 0 || dst == 0) return 0;
    if (!src->active || !dst->active) return 0;
    if (!can_withdraw(*src, amount)) return 0;
    if (!can_deposit(*dst, amount)) return 0;

    if (src->type == ACC_LOAN) {
        src->principal += amount;
        src->balance += amount;
        src->payment = annuity(src->balance, src->rate, src->term_left);
    } else {
        src->balance -= amount;
    }

    if (dst->type == ACC_LOAN) {
        dst->balance -= amount;
    } else {
        dst->balance += amount;
    }
    return 1;
}

// Закрыть счёт и обнулить его поля
void close_account(Bank& b, int idx) {
    Account* a = get_account(b, idx);
    if (a == 0) return;
    a->balance = 0;
    a->principal = 0;
    a->limit = 0;
    a->payment = 0;
    a->term_left = 0;
    a->active = 0;
}

// Добавить штраф к долгу по кредиту (с уважением потолка МФО)
int add_penalty(Bank& b, int idx, long long amount) {
    Account* a = get_account(b, idx);
    if (a == 0 || !a->active) return 0;
    if (a->type != ACC_LOAN || amount <= 0) return 0;

    long long penalty = amount;
    if (b.is_mfo && a->principal > 0) {
        long long cap = money_round((double)a->principal * MFO_CAP);
        long long room = cap - a->balance;
        if (room <= 0) return 0;
        if (penalty > room) penalty = room;
    }

    a->balance += penalty;
    b.interest_earned += penalty;
    return 1;
}

// Проценты по вкладу: прибавляются к балансу
void accrue_deposit(Account& a, Bank& b, double mrate) {
    long long interest = accrue(a.balance, mrate);
    if (interest <= 0) return;
    a.balance += interest;
    a.accrued = interest;
    b.interest_paid += interest;
}

// Проценты по кредиту: растут долг; истёкший срок с долгом -> продление
void accrue_loan(Account& a, Bank& b, double mrate) {
    long long interest = accrue(a.balance, mrate);

    if (b.is_mfo && a.principal > 0) { // потолок МФО
        long long cap = money_round((double)a.principal * MFO_CAP);
        long long room = cap - a.balance;
        if (room <= 0) interest = 0;
        else if (interest > room) interest = room;
    }

    a.balance += interest;
    a.accrued = interest;
    b.interest_earned += interest;

    if (a.term_left > 0) a.term_left--;

    if (a.term_left <= 0 && a.balance > a.payment * 2) {
        a.term_left = LOAN_EXTEND;
        a.payment = annuity(a.balance, a.rate, a.term_left);
    }
}

// Ежемесячное начисление процентов по всем открытым счетам
// вызывается ДО того, как люди платят по кредитам
void bank_month(Bank& b) {
    for (int i = 0; i < b.count; ++i) {
        Account& a = b.accs[i];
        a.accrued = 0;
        if (!a.active || a.balance == 0) continue;

        double mrate = month_rate(a.rate);
        if (a.type == ACC_DEPOSIT) {
            accrue_deposit(a, b, mrate);
        } else if (a.type == ACC_LOAN) {
            accrue_loan(a, b, mrate);
        }
    }
}

// Баланс счёта (для неверного номера - 0)
long long account_balance(Bank& b, int idx) {
    Account* a = get_account(b, idx);
    if (a == 0) return 0;
    return a->balance;
}

// Долг по кредиту (0 для прочих счетов)
long long account_debt(Bank& b, int idx) {
    Account* a = get_account(b, idx);
    if (a == 0 || !a->active || a->type != ACC_LOAN) return 0;
    return a->balance;
}

// Сколько у человека непогашенных кредитов в этом банке
int count_loans(Bank& b, const char* owner) {
    int n = 0;
    for (int i = 0; i < b.count; ++i) {
        Account& a = b.accs[i];
        if (a.active && a.type == ACC_LOAN && a.balance > 0 && strcmp(a.owner, owner) == 0) {
            n++;
        }
    }
    return n;
}

// Название типа счёта для печати
const char* account_type_name(int type) {
    if (type == ACC_DEBIT)   return "Дебет";
    if (type == ACC_DEPOSIT) return "Вклад";
    return "Кредит";
}

// Печать одного счёта
void print_account(Account& a, int idx) {
    char buf[32], p[32], l[32], pay[32];
    printf("  #%-2d %-7s %-5s баланс=%12s  ставка=%6.2f%%  активен=%s",
           idx, account_type_name(a.type), a.owner,
           fmt_sum(a.balance, buf), a.rate, a.active ? "да" : "нет");
    if (a.type == ACC_LOAN) {
        printf(" | тело=%s лимит=%s платёж=%s срок=%d мес",
               fmt_sum(a.principal, p), fmt_sum(a.limit, l), fmt_sum(a.payment, pay), a.term_left);
    }
    printf("\n");
}

// Печать отчёта банка
void print_bank(Bank& b) {
    char e[32], p[32];
    printf("\n=== Банк \"%s\"%s ===\n", b.name, b.is_mfo ? " (МФО, потолок долга x3)" : "");
    printf("Всего счетов: %d\n", b.count);
    for (int i = 0; i < b.count; ++i) {
        print_account(b.accs[i], i);
    }
    printf("Проценты по кредитам (доход банка):   %s руб\n", fmt_sum(b.interest_earned, e));
    printf("Проценты по вкладам (расход банка):    %s руб\n", fmt_sum(b.interest_paid, p));
}


// Машина: топливо, страховка в январе, поломки, такси,
// штрафы ГИБДД, ДТП, износ стоимости

const int CAR_OLD_AGE = 180;                  // 15 лет: сломалась и есть деньги -> новая
const int CAR_MIN_AGE = 96;                   // 8 лет: оценить, не дешевле ли продать
const double CAR_WEARY = 0.10;                // -10% стоимости за каждый год
const double CAR_MIN_VALUE = 0.20;            // рабочая стоит минимум 20% от новой
const double CAR_SCRAP = 0.10;                // сломанная - 10% (цена запчастей)
const double CAR_BAD_REPAIR = 0.70;           // ремонт дороже 70% стоимости -> продать
const double FINE_CHANCE = 0.03;              // шанс штрафа в месяц
const long long FINE_MIN = 500;
const long long FINE_MAX = 3000;
const double CRASH_CHANCE = 0.005;            // шанс ДТП в месяц
const long long CRASH_PAY = 20000;            // франшиза по КАСКО
const int INSURE_MONTH = 1;                   // ОСАГО/КАСКО платятся в январе

struct Car {
    int has;                                  // 1 = машина есть
    int age;                                  // возраст в месяцах
    long long fuel;                           // топливо в месяц
    long long taxi;                           // такси, пока машина сломана
    long long insure;                         // страховка в год
    long long rep_min;                        // минимальный счёт за ремонт
    long long rep_max;                        // максимальный счёт за ремонт
    long long new_price;                      // цена новой машины
    long long repair_bill;                    // текущий счёт за ремонт
    int broken;                               // 1 = сломана
    int repairs;                              // сколько раз чинили
    long long spent;                          // всего потрачено на машину
    double infl;                              // инфляция расходов, % в год
    double break_chance;                      // шанс поломки в месяц
};

// Цена такой же машины, но рабочей (без учёта поломки)
long long car_healthy_price(Car& c) {
    double years = (double)c.age / 12.0;
    double k = 1.0 - years * CAR_WEARY;
    if (k < CAR_MIN_VALUE) k = CAR_MIN_VALUE;
    return money_round((double)c.new_price * k);
}

// Текущая рыночная цена машины
long long car_value(Car& c) {
    if (!c.has) return 0;
    if (c.broken) return money_round((double)c.new_price * CAR_SCRAP);
    return car_healthy_price(c);
}

// Инициализация: машина 1..5 лет
void car_init(Car& c) {
    c.has = 1;
    c.age = rnd(12, 60);
    c.fuel = 10000;
    c.taxi = 15000;
    c.insure = 20000;
    c.rep_min = 24000;
    c.rep_max = 90000;
    c.new_price = 1800000;
    c.repair_bill = 0;
    c.broken = 0;
    c.repairs = 0;
    c.spent = 0;
    c.infl = INFL_CAR;
    c.break_chance = 0.04;
}


// Питомец: кот или собака, корм, ветеринар, старость

const int CAT_LIFE = 180;                     // кот живёт ~15 лет
const int DOG_LIFE = 144;                     // собака живёт ~12 лет
const long long CAT_COST = 3000;              // кот в месяц
const long long DOG_COST = 5000;              // собака в месяц
const long long VET_YEAR = 5000;              // прививка раз в год
const double PET_ILL = 0.01;                  // болезнь питомца в месяц
const long long PET_VET_MIN = 10000;
const long long PET_VET_MAX = 40000;
const int PET_WAIT_MIN = 2;                   // через сколько месяцев заводят нового
const int PET_WAIT_MAX = 5;

struct Pet {
    int has;                                  // 1 = питомец есть
    int is_dog;                               // 0 = кот, 1 = собака
    int age;                                  // возраст в месяцах
    int life;                                 // продолжительность жизни
    long long cost;                           // корм в месяц
    long long vet;                            // ветеринар в год
    int alone;                                // месяцев без питомца
    int wait;                                 // сколько ждать нового
    int total;                                // всего питомцев за жизнь
    long long spent;                          // всего потрачено
};

void pet_init(Pet& t) {
    t.has = 1;
    t.is_dog = 0;
    t.age = 36;
    t.life = CAT_LIFE;
    t.cost = CAT_COST;
    t.vet = VET_YEAR;
    t.alone = 0;
    t.wait = 0;
    t.total = 1;
    t.spent = 0;
}

const char* pet_name(Pet& t) {
    return t.is_dog ? "Собака" : "Кот";
}


// Человек: все его деньги, работа, здоровье, жильё и долги

struct Person {
    char name[16];
    Bank* bank;                               // основной банк
    Bank* mfo;                                // МФО
    int debit_acc;                            // номер дебетового счёта
    int deposit_acc;                          // номер вклада

    long long cash;                           // наличные
    long long total_income;                   // все доходы за жизнь
    long long total_expense;                  // все расходы за жизнь

    long long salary;                         // оклад основной работы (до НДФЛ)
    long long salary2;                        // оклад второй работы
    int has_second_job;                       // есть постоянная вторая работа
    double salary_index;                      // индексация оклада, % в декабре
    int work_rating;                          // рейтинг на работе 0..100
    int work_exp;                             // стаж в месяцах
    int probation;                            // испытательный срок, месяцев
    int jobs_lost;                            // сколько раз увольняли
    int wants_mortgage;                       // стратегия жилья: 1 = ипотека, 0 = копить

    int has_side_job;                         // временная подработка
    int side_left;                            // осталось месяцев подработки
    int deficit_months;                       // месяцев подряд в минусе
    long long side_income;                    // доход с подработки
    int side_total;                           // всего подработок

    int unemployed;                           // месяцев без работы
    int unemployed_total;                     // длительность текущей безработицы
    int sick;                                 // месяцев на больничном
    int depressed;                            // депрессия
    int depressed_months;                     // месяцев в текущей депрессии
    long long therapy_spent;                  // потрачено на терапию

    long long year_income;                    // доход с января (для НДФЛ)
    long long ndfl_year;                      // НДФЛ уплачен с прошлого апреля
    long long ndfl_total;                     // НДФЛ за всю жизнь
    long long med_year;                       // траты на лечение за год (вычет)
    long long med_total;                      // все траты на лечение

    long long inc_salary;                     // статистика: зарплата получена
    long long inc_bonus;                      // премии
    long long inc_deposit;                    // проценты по вкладу
    long long inc_refund;                     // налоговые вычеты
    long long inc_other;                      // пособия, кэшбэк, подарки, наследство

    long long food;                           // еда в месяц
    long long utilities;                      // ЖКХ в месяц
    long long rent;                           // аренда в месяц
    long long household;                      // бытовая химия в месяц
    long long clothing;                       // одежда в месяц

    Car car;                                  // машина
    Pet pet;                                  // питомец

    int health;                               // здоровье 0..health_max
    int health_max;                           // максимум здоровья
    int chronic;                              // хроническая болезнь
    long long chronic_cost;                   // лекарства в месяц
    int colds;                                // сколько раз простыл
    int flus;                                 // сколько раз грипп
    int injuries;                             // травмы
    int hospitals;                            // госпитализации

    int loans[MAX_CREDITS];                   // номера кредитов в банке (-1 свободен)
    int mfos[MAX_CREDITS];                    // номера займов в МФО (-1 свободен)
    int credit_score;                         // кредитный рейтинг 300..850
    int credits_taken;                        // сколько кредитов взято
    int micro_taken;                          // сколько микрозаймов взято
    int refinanced;                           // сколько рефинансирований
    long long borrowed;                       // всего занято денег
    long long loan_interest;                  // проценты, уплаченные по кредитам

    int overdue_months;                       // месяцев подряд с просрочкой
    long long overdue;                        // неоплаченные платежи
    int late_count;                           // сколько платежей пропущено
    int last_od_y;                            // год последней просрочки
    int last_od_m;                            // месяц последней просрочки
    long long penalties;                      // штрафы, добавленные в долг

    int has_apt;                              // квартира есть
    long long apt_price;                      // цена покупки
    int has_mortgage;                         // ипотека активна
    long long mort_debt;                      // остаток долга по ипотеке
    long long mort_payment;                   // ежемесячный платёж
    int mort_left;                            // осталось месяцев
    int mort_new;                             // взят в этом месяце (платёж пропускаем)
    long long mort_interest_total;            // все проценты по ипотеке
    long long mort_interest_year;             // проценты за год (вычет)
    long long mort_refund_total;              // возвращено налогом за проценты

    int alive;                                // жив
    int happiness;                            // счастье 0..100
    int bankrupt;                             // банкротство завершено
    int bankrupting;                          // идёт судебная процедура
    int bankrupt_left;                        // осталось месяцев процедуры
    int credit_ban;                           // месяцев запрета на кредиты
    long long lawyer_spent;                   // потрачено на юристов

    int cur_year;                             // текущий год
    int cur_month;                            // текущий месяц
};

// Рыночная цена квартиры (растёт на 6% в год от 8 млн в сентябре 2026)
long long apt_price(Person& p, int year, int month) {
    (void)p;
    int months = (year - 2026) * 12 + (month - 9);
    if (months <= 0) return 8000000;
    return inflate(8000000, 6.0, months);
}

// Начальные значения человека
void person_init(Person& p, const char* name, Bank& bank) {
    strcpy(p.name, name);
    p.bank = &bank;
    p.mfo = 0;
    p.debit_acc = -1;
    p.deposit_acc = -1;

    p.cash = 200000;
    p.total_income = 0;
    p.total_expense = 0;

    p.salary = 120000;
    p.salary2 = 0;
    p.has_second_job = 0;
    p.salary_index = 4.5;
    p.work_rating = 70;
    p.work_exp = 24;
    p.probation = 0;
    p.jobs_lost = 0;
    p.wants_mortgage = 0;

    p.has_side_job = 0;
    p.side_left = 0;
    p.deficit_months = 0;
    p.side_income = 30000;
    p.side_total = 0;

    p.unemployed = 0;
    p.unemployed_total = 0;
    p.sick = 0;
    p.depressed = 0;
    p.depressed_months = 0;
    p.therapy_spent = 0;

    p.year_income = 0;
    p.ndfl_year = 0;
    p.ndfl_total = 0;
    p.med_year = 0;
    p.med_total = 0;

    p.inc_salary = 0;
    p.inc_bonus = 0;
    p.inc_deposit = 0;
    p.inc_refund = 0;
    p.inc_other = 0;

    p.food = 25000;
    p.utilities = 8000;
    p.rent = 0;
    p.household = 3000;
    p.clothing = 4000;

    car_init(p.car);
    pet_init(p.pet);

    p.health = 90;
    p.health_max = 100;
    p.chronic = 0;
    p.chronic_cost = 3000;
    p.colds = 0;
    p.flus = 0;
    p.injuries = 0;
    p.hospitals = 0;

    for (int i = 0; i < MAX_CREDITS; ++i) {
        p.loans[i] = -1;
        p.mfos[i] = -1;
    }
    p.credit_score = 700;
    p.credits_taken = 0;
    p.micro_taken = 0;
    p.refinanced = 0;
    p.borrowed = 0;
    p.loan_interest = 0;

    p.overdue_months = 0;
    p.overdue = 0;
    p.late_count = 0;
    p.last_od_y = 0;
    p.last_od_m = 0;
    p.penalties = 0;

    p.has_apt = 0;
    p.apt_price = 8000000;
    p.has_mortgage = 0;
    p.mort_debt = 0;
    p.mort_payment = 0;
    p.mort_left = 0;
    p.mort_new = 0;
    p.mort_interest_total = 0;
    p.mort_interest_year = 0;
    p.mort_refund_total = 0;

    p.alive = 1;
    p.happiness = 80;
    p.bankrupt = 0;
    p.bankrupting = 0;
    p.bankrupt_left = 0;
    p.credit_ban = 0;
    p.lawyer_spent = 0;

    p.cur_year = START_YEAR;
    p.cur_month = START_MONTH;
}

void attach_accounts(Person& p, int debit, int deposit) {
    p.debit_acc = debit;
    p.deposit_acc = deposit;
}

void attach_mfo(Person& p, Bank& mfo) {
    p.mfo = &mfo;
}

// Изменить счастье, не выходя за пределы 0..100
void add_happy(Person& p, int delta) {
    p.happiness += delta;
    if (p.happiness < 0) p.happiness = 0;
    if (p.happiness > 100) p.happiness = 100;
}

// Изменить здоровье; 0 = смерть
void add_health(Person& p, int delta) {
    if (!p.alive) return;
    p.health += delta;
    if (p.health > p.health_max) p.health = p.health_max;
    if (p.health <= 0) {
        p.health = 0;
        p.alive = 0;
    }
}

// Добрать наличные до target за счёт вклада
void ensure_cash(Person& p, long long target) {
    if (p.cash >= target || p.deposit_acc < 0) return;
    long long need = target - p.cash;
    long long have = account_balance(*p.bank, p.deposit_acc);
    long long take = need < have ? need : have;
    if (take <= 0) return;
    if (bank_withdraw(*p.bank, p.deposit_acc, take)) {
        p.cash += take;
    }
}

// Переложить излишек наличных на вклад
void to_deposit(Person& p, long long amount) {
    if (p.deposit_acc < 0 || amount <= 0) return;
    long long move = amount < p.cash ? amount : p.cash;
    if (move <= 0) return;
    if (bank_deposit(*p.bank, p.deposit_acc, move)) {
        p.cash -= move;
    }
}

// Чистый доход в месяц после НДФЛ (для проверок банка)
long long p_net_income(Person& p) {
    if (!p.alive || p.unemployed > 0 || p.sick > 0) return 0;
    long long gross = p.salary;
    if (p.has_second_job) gross += p.salary2;
    if (p.has_side_job) gross += p.side_income;
    return gross - money_round((double)gross * 0.13);
}

// Все долги: кредиты + МФО + ипотека
long long p_debt(Person& p) {
    long long d = 0;
    for (int i = 0; i < MAX_CREDITS; ++i) {
        if (p.loans[i] >= 0) d += account_debt(*p.bank, p.loans[i]);
        if (p.mfos[i] >= 0 && p.mfo) d += account_debt(*p.mfo, p.mfos[i]);
    }
    d += p.mort_debt;
    return d;
}

// Сумма платежей по кредитам этого месяца (взятие в этом месяце не считаем)
long long p_payments(Person& p) {
    long long s = 0;
    for (int i = 0; i < MAX_CREDITS; ++i) {
        if (p.loans[i] >= 0) {
            Account* a = get_account(*p.bank, p.loans[i]);
            if (a && a->active && a->balance > 0
                && !(a->opened_year == p.cur_year && a->opened_month == p.cur_month)) {
                s += a->payment < a->balance ? a->payment : a->balance;
            }
        }
        if (p.mfos[i] >= 0 && p.mfo) {
            Account* a = get_account(*p.mfo, p.mfos[i]);
            if (a && a->active && a->balance > 0
                && !(a->opened_year == p.cur_year && a->opened_month == p.cur_month)) {
                s += a->payment < a->balance ? a->payment : a->balance;
            }
        }
    }
    return s;
}

// Обычные ежемесячные расходы (для подушки безопасности)
long long p_expenses(Person& p) {
    long long s = p.food + p.utilities + p.rent + p.household + p.clothing + p_payments(p);
    if (p.car.has) s += p.car.broken ? p.car.taxi : p.car.fuel;
    if (p.pet.has) s += p.pet.cost;
    if (p.chronic) s += p.chronic_cost;
    if (p.has_mortgage) s += p.mort_payment;
    return s;
}

// Ликвидный капитал: наличные + вклад + машина - долги
long long p_liquid(Person& p) {
    long long v = p.cash;
    if (p.deposit_acc >= 0) v += account_balance(*p.bank, p.deposit_acc);
    if (p.debit_acc >= 0) v += account_balance(*p.bank, p.debit_acc);
    v += car_value(p.car);
    v -= p_debt(p);
    v -= p.mort_debt;
    return v;
}

// Чистый капитал: ликвидный + рыночная цена квартиры
long long p_net_worth(Person& p) {
    long long v = p_liquid(p);
    if (p.has_apt) v += apt_price(p, p.cur_year, p.cur_month);
    return v;
}

// Полный отчёт по человеку
void print_person(Person& p) {
    char b1[32], b2[32], b3[32], b4[32];
    long long deposit = (p.deposit_acc >= 0) ? account_balance(*p.bank, p.deposit_acc) : 0;

    printf("\n=== %s (%s) ===\n", p.name, p.alive ? "жив" : "УМЕР");
    printf("Наличные:               %12s руб\n", fmt_sum(p.cash, b1));
    printf("Вклад:                  %12s руб\n", fmt_sum(deposit, b2));
    printf("Доход в месяц (на руки):%12s руб\n", fmt_sum(p_net_income(p), b1));
    printf("Рейтинг на работе:      %12d / 100 (стаж %d мес, увольнений: %d)\n",
           p.work_rating, p.work_exp, p.jobs_lost);
    printf("Траты в месяц:          %12s руб\n", fmt_sum(p_expenses(p), b1));
    printf("  еда %s, ЖКХ %s, аренда %s, быт/одежда %s\n",
           fmt_sum(p.food, b1), fmt_sum(p.utilities, b2),
           fmt_sum(p.rent, b3), fmt_sum(p.household + p.clothing, b4));

    if (p.car.has) {
        printf("Машина:                 %s, возраст %d мес, стоимость %s руб (потрачено %s)\n",
               p.car.broken ? "сломана" : "рабочая", p.car.age,
               fmt_sum(car_value(p.car), b1), fmt_sum(p.car.spent, b2));
    } else {
        printf("Машина:                 нет\n");
    }

    if (p.pet.has) {
        printf("Питомец:                %s, %d мес (всего %d, трат %s руб)\n",
               pet_name(p.pet), p.pet.age, p.pet.total, fmt_sum(p.pet.spent, b1));
    } else {
        printf("Питомец:                нет (всего было %d)\n", p.pet.total);
    }

    printf("Здоровье: %d / %d, счастье: %d%s\n",
           p.health, p.health_max, p.happiness, p.depressed ? " (депрессия)" : "");
    printf("Кредитный рейтинг:      %12d\n", p.credit_score);

    long long debts = p_debt(p) - p.mort_debt;
    printf("Долг по кредитам/МФО:   %12s руб (кредитов: %d, микрозаймов: %d)\n",
           fmt_sum(debts, b1), count_loans(*p.bank, p.name), p.mfo ? count_loans(*p.mfo, p.name) : 0);

    if (p.has_mortgage) {
        printf("Ипотека:                %12s руб (платёж %s, осталось %d мес)\n",
               fmt_sum(p.mort_debt, b1), fmt_sum(p.mort_payment, b2), p.mort_left);
    }
    printf("Квартира:               %s\n", p.has_apt ? "да" : "нет");
    printf("Просрочка:              %d мес на сумму %s руб (пропусков: %d)\n",
           p.overdue_months, fmt_sum(p.overdue, b1), p.late_count);
    printf("Рефинансирований:       %d\n", p.refinanced);
    printf("Банкрот: %s", p.bankrupt ? "да" : "нет");
    if (p.bankrupting) printf(" (идёт процедура, осталось %d мес)", p.bankrupt_left);
    else if (p.credit_ban > 0) printf(" (мораторий на кредиты: %d мес)", p.credit_ban);
    printf("\n");

    printf("\n--- Итоги за всё время ---\n");
    printf("Зарплата и подработки:  %12s руб\n", fmt_sum(p.inc_salary, b1));
    printf("Премии (после НДФЛ):    %12s руб\n", fmt_sum(p.inc_bonus, b1));
    printf("Проценты по вкладам:    %12s руб\n", fmt_sum(p.inc_deposit, b1));
    printf("Налоговые вычеты:       %12s руб\n", fmt_sum(p.inc_refund, b1));
    printf("Пособия/кэшбэк/прочее:  %12s руб\n", fmt_sum(p.inc_other, b1));
    printf("Уплачено НДФЛ:          %12s руб\n", fmt_sum(p.ndfl_total, b1));
    printf("Медицина/терапия:       %12s руб\n", fmt_sum(p.med_total + p.therapy_spent, b1));
    printf("Всего доходов:          %12s руб\n", fmt_sum(p.total_income, b1));
    printf("Всего расходов:         %12s руб\n", fmt_sum(p.total_expense, b1));
    printf("Чистый капитал:         %12s руб (ликвидный %s)\n",
           fmt_sum(p_net_worth(p), b1), fmt_sum(p_liquid(p), b2));
}


// Расходы на машину и питомца (по одному месяцу)

void car_pay(Person& p, long long amount) {
    if (amount <= 0) return;
    p.cash -= amount;
    p.total_expense += amount;
    p.car.spent += amount;
}

void car_month(Person& p, int year, int month) {
    Car& c = p.car;
    if (!c.has) return;
    char b1[32], b2[32];

    c.age++;
    // все цены растут каждый месяц
    c.fuel = inflate(c.fuel, c.infl, 1);
    c.taxi = inflate(c.taxi, c.infl, 1);
    c.insure = inflate(c.insure, c.infl, 1);
    c.rep_min = inflate(c.rep_min, c.infl, 1);
    c.rep_max = inflate(c.rep_max, c.infl, 1);
    c.new_price = inflate(c.new_price, c.infl, 1);

    if (month == INSURE_MONTH) {
        car_pay(p, c.insure);
        log_event(p.name, year, month, "ОСАГО/КАСКО: -%s руб", fmt_sum(c.insure, b1));
    }

    if (c.broken) {
        car_pay(p, c.taxi); // пока сломана - ездим на такси
        if (p.cash < c.repair_bill) ensure_cash(p, c.repair_bill); // ремонт можно оплатить с вклада

        if (p.cash >= c.repair_bill) {
            long long bill = c.repair_bill;
            car_pay(p, bill);
            c.broken = 0;
            c.repair_bill = 0;
            c.repairs++;
            log_event(p.name, year, month, "ремонт машины: -%s руб", fmt_sum(bill, b1));
        } else if (c.age >= CAR_OLD_AGE && p.cash >= c.new_price) {
            long long price = c.new_price;
            car_pay(p, price);
            c.age = 0;
            c.broken = 0;
            c.repair_bill = 0;
            log_event(p.name, year, month, "покупка новой машины: -%s руб", fmt_sum(price, b1));
        } else if (c.age >= CAR_MIN_AGE
                   && c.repair_bill > money_round((double)car_healthy_price(c) * CAR_BAD_REPAIR)) {
            // ремонт нерентабелен: проще продать на запчасти
            long long salvage = car_value(c);
            p.cash += salvage;
            c.has = 0;
            c.broken = 0;
            c.repair_bill = 0;
            log_event(p.name, year, month, "ремонт нерентабелен: продана на запчасти за +%s руб", fmt_sum(salvage, b1));
        }
        return;
    }

    car_pay(p, c.fuel);

    if (chance(FINE_CHANCE)) {
        long long fine = rnd_ll(FINE_MIN, FINE_MAX);
        car_pay(p, fine);
        log_event(p.name, year, month, "штраф ГИБДД: -%s руб", fmt_sum(fine, b1));
    }

    if (chance(CRASH_CHANCE)) {
        car_pay(p, CRASH_PAY);
        c.broken = 1;
        c.repair_bill = rnd_ll(c.rep_min, c.rep_max);
        log_event(p.name, year, month, "ДТП: франшиза -%s, счёт за ремонт %s",
                  fmt_sum(CRASH_PAY, b1), fmt_sum(c.repair_bill, b2));
    } else if (chance(c.break_chance)) {
        c.broken = 1;
        c.repair_bill = rnd_ll(c.rep_min, c.rep_max);
        log_event(p.name, year, month, "поломка машины: предстоит ремонт за %s", fmt_sum(c.repair_bill, b1));
    }
}

void pet_pay(Person& p, long long amount) {
    if (amount <= 0) return;
    p.cash -= amount;
    p.total_expense += amount;
    p.pet.spent += amount;
}

void pet_month(Person& p, int year, int month) {
    Pet& t = p.pet;
    char b1[32];

    if (!t.has) {
        t.alone++;
        if (t.wait == 0) t.wait = rnd(PET_WAIT_MIN, PET_WAIT_MAX);
        if (t.alone >= t.wait && !p.bankrupt) {
            // заводим нового: кот или собака
            t.has = 1;
            t.is_dog = chance(0.5);
            t.age = 0;
            t.life = t.is_dog ? DOG_LIFE : CAT_LIFE;
            t.cost = t.is_dog ? DOG_COST : CAT_COST;
            t.alone = 0;
            t.wait = 0;
            t.total++;
            add_happy(p, 15);
            log_event(p.name, year, month, "в доме появился новый питомец: %s", pet_name(t));
        }
        return;
    }

    t.cost = inflate(t.cost, INFL_PET, 1);
    t.vet = inflate(t.vet, INFL_PET, 1);
    pet_pay(p, t.cost);
    t.age++;

    if (month == 6) { // летняя вакцинация
        pet_pay(p, t.vet);
        log_event(p.name, year, month, "ветеринар (вакцинация %s): -%s", pet_name(t), fmt_sum(t.vet, b1));
    }

    if (chance(PET_ILL)) {
        long long bill = rnd_ll(PET_VET_MIN, PET_VET_MAX);
        pet_pay(p, bill);
        add_happy(p, -5);
        log_event(p.name, year, month, "болезнь питомца, ветеринар: -%s руб", fmt_sum(bill, b1));
    }

    if (t.age >= t.life) {
        t.has = 0;
        t.alone = 0;
        t.wait = 0;
        add_happy(p, -30);
        log_event(p.name, year, month, "%s умер от старости (-30 счастья)", pet_name(t));
    }
}

// После банкротства корм дешевле
void pet_austerity(Pet& t) {
    if (t.cost > 1500) t.cost = 1500;
}


// Налоги: прогрессивный НДФЛ и вычеты в апреле

// НДФЛ с годового дохода: 13% / 15% / 18% / 20% / 22%
long long ndfl_on_year(long long annual) {
    if (annual <= 0) return 0;

    const long long step[4] = {2400000, 5000000, 20000000, 50000000};
    const double rate[5] = {0.13, 0.15, 0.18, 0.20, 0.22};

    double tax = 0.0;
    long long prev = 0;
    for (int i = 0; i < 4 && annual > prev; ++i) {
        long long part = annual < step[i] ? annual : step[i];
        part -= prev;
        tax += (double)part * rate[i];
        prev = step[i];
    }
    if (annual > prev) {
        tax += (double)(annual - prev) * rate[4];
    }
    return money_round(tax);
}

// Удержать НДФЛ с выплаты: разница налога до и после начисления
long long withhold_ndfl(Person& p, long long gross) {
    if (gross <= 0) return 0;
    long long before = ndfl_on_year(p.year_income);
    p.year_income += gross;
    long long after = ndfl_on_year(p.year_income);
    long long ndfl = after - before;
    p.ndfl_year += ndfl;
    p.ndfl_total += ndfl;
    return ndfl;
}

// Вычет: 13% с лечения (до 19 500/год) + 13% с процентов по ипотеке (до 390 000 за жизнь),
// но не больше, чем НДФЛ реально уплачен
long long calc_refund(Person& p) {
    long long med = money_round((double)p.med_year * 0.13);
    if (med > 19500) med = 19500;

    long long mort = 0;
    long long room = 390000 - p.mort_refund_total;
    if (room > 0) {
        mort = money_round((double)p.mort_interest_year * 0.13);
        if (mort > room) mort = room;
    }

    long long total = med + mort;
    return total < p.ndfl_year ? total : p.ndfl_year;
}

// Апрельский возврат налога и обнуление годовых счётчиков
long long do_refund(Person& p, int month) {
    if (!p.alive || p.bankrupt || month != 4) return 0;

    long long refund = calc_refund(p);
    if (refund > 0) {
        long long room = 390000 - p.mort_refund_total;
        long long mort_eligible = room > 0 ? money_round((double)p.mort_interest_year * 0.13) : 0;
        if (mort_eligible > room) mort_eligible = room;

        p.cash += refund;
        p.total_income += refund;
        p.inc_refund += refund;
        p.mort_refund_total += refund < mort_eligible ? refund : mort_eligible;

        char b1[32];
        log_event(p.name, p.cur_year, month, "налоговый вычет: +%s руб", fmt_sum(refund, b1));
    }

    p.ndfl_year = 0;
    p.med_year = 0;
    p.mort_interest_year = 0;
    return refund;
}


// Доходы и работа

const int INDEX_MONTH = 12;                   // индексация и повышение в декабре
const double INDEX_PCT = 4.5;                 // индексация оклада, % в год
const double PROMO_CHANCE = 0.20;             // шанс повышения в декабре
const double PROMO_MULT = 1.10;               // +10% к окладу
const int PROMO_MIN_RATING = 75;              // минимальный рейтинг для повышения

const int RATING_START = 70;                  // стартовый рейтинг на работе
const int RATING_DEPRESS = -6;                // рейтинг в месяц при депрессии
const int RATING_SAD = -3;                    // рейтинг в месяц при счастье < 30
const int RATING_HAPPY = 2;                   // рейтинг в месяц при счастье > 70
const int RATING_OK = 1;                      // восстановление рейтинга

const double FIRE_TOP = 0.001;                // увольнение при рейтинге >= 80
const double FIRE_OK = 0.005;                 // увольнение при рейтинге 50..79
const double FIRE_LOW = 0.03;                 // увольнение при рейтинге 30..49
const double FIRE_BAD = 0.10;                 // увольнение при рейтинге < 30
const double FIRE_PROBATION = 0.05;           // увольнение на испытательном сроке

const double HIRE_CHANCE = 0.25;              // шанс найти работу за месяц
const double HIRE_PAY = 0.90;                 // новая зарплата = 90% от старой
const int HIRE_RATING = 60;                   // стартовый рейтинг на новой работе

const int SIDE_NEED = 2;                      // месяцев в минусе до подработки
const int SIDE_LEN = 6;                       // длительность подработки

const long long BONUS_MAX = 50000;            // максимум премии при рейтинге 100
const double CASHBACK = 0.01;                 // кэшбэк с еды
const long long GIFT_MIN = 5000;
const long long GIFT_MAX = 30000;
const long long INHERIT_MIN = 300000;
const long long INHERIT_MAX = 1500000;

// Больничный: стаж 8+ лет -> 100%, 5..8 лет -> 80%, меньше -> 60%
double sick_share(Person& p) {
    if (p.work_exp >= SICK_FULL_EXP) return 1.00;
    if (p.work_exp >= SICK_MID_EXP) return 0.80;
    return 0.60;
}

// Пособие по безработице: месяцы 1..3 до 15 886, месяцы 4..6 до 6 209, минимум 1 863
long long unemp_benefit(Person& p) {
    int elapsed = p.unemployed_total > p.unemployed ? p.unemployed_total - p.unemployed : 0;
    int first_tier = elapsed < BENEFIT_T1;

    double share = first_tier ? BENEFIT_SHARE1 : BENEFIT_SHARE2;
    long long cap = first_tier ? BENEFIT_MAX1 : BENEFIT_MAX2;
    long long raw = money_round((double)p.salary * share);
    if (raw < BENEFIT_MIN) raw = BENEFIT_MIN;
    if (raw > cap) raw = cap;
    return raw;
}

void update_rating(Person& p); // объявление: описание ниже по файлу

// Ежемесячная зарплата, пособия и удержания
long long pay_salary(Person& p) {
    if (!p.alive) return 0;
    char b1[32];

    if (p.cur_month == 1) p.year_income = 0; // новый год -> новый расчёт НДФЛ

    if (p.unemployed > 0) { // пособие не облагается НДФЛ
        long long benefit = unemp_benefit(p);
        p.unemployed--;
        p.cash += benefit;
        p.total_income += benefit;
        p.inc_other += benefit;
        return benefit;
    }

    if (p.cur_month == INDEX_MONTH && p.probation == 0) {
        double mult = 1.0 + p.salary_index / 100.0;
        p.salary = money_round((double)p.salary * mult);
        if (p.has_second_job) p.salary2 = money_round((double)p.salary2 * mult);
        log_event(p.name, p.cur_year, p.cur_month, "индексация оклада: %s руб", fmt_sum(p.salary, b1));
    }

    int was_sick = (p.sick > 0);
    long long gross = 0;
    if (was_sick) {
        p.sick--;
        gross = money_round((double)p.salary * sick_share(p));
        if (gross > SICK_MAX) gross = SICK_MAX;
        if (p.work_exp < SICK_MIN_EXP && gross > MROT) gross = MROT;
    } else {
        gross = p.salary;
        if (p.has_second_job) gross += p.salary2;
        p.work_exp++;
        if (p.probation > 0) p.probation--;
        update_rating(p);
    }

    if (p.has_side_job) gross += p.side_income;

    long long ndfl = withhold_ndfl(p, gross);
    long long net = gross - ndfl;
    if (p.bankrupting) {
        net -= money_round((double)net * 0.50); // половина дохода - кредиторам в суде
    }

    p.cash += net;
    p.total_income += net;
    p.inc_salary += net;
    return net;
}

// Включить или выключить постоянную вторую работу
void set_second_job(Person& p, int on, long long pay) {
    p.has_second_job = on;
    p.salary2 = on ? pay : 0;
}

// Рейтинг на работе реагирует на депрессию и настроение
void update_rating(Person& p) {
    if (!p.alive || p.unemployed > 0 || p.sick > 0) return;

    int delta = RATING_OK;
    if (p.depressed) delta = RATING_DEPRESS;
    else if (p.happiness < 30) delta = RATING_SAD;
    else if (p.happiness > 70) delta = RATING_HAPPY;

    p.work_rating += delta;
    if (p.work_rating < 0) p.work_rating = 0;
    if (p.work_rating > 100) p.work_rating = 100;
}

// Риск увольнения в этом месяце (на больничном уволить нельзя)
double dismiss_risk(Person& p) {
    if (!p.alive || p.unemployed > 0 || p.sick > 0) return 0.0;
    if (p.probation > 0) return FIRE_PROBATION;
    if (p.work_rating >= 80) return FIRE_TOP;
    if (p.work_rating >= 50) return FIRE_OK;
    if (p.work_rating >= 30) return FIRE_LOW;
    return FIRE_BAD;
}

int try_dismiss(Person& p, int year, int month) {
    if (!chance(dismiss_risk(p))) return 0;

    p.unemployed_total = rnd(3, 6);
    p.unemployed = p.unemployed_total;
    p.probation = 0;
    p.has_side_job = 0;
    p.jobs_lost++;
    add_happy(p, -10);
    log_event(p.name, year, month, "УВОЛЬНЕНИЕ (рейтинг %d): поиск работы %d мес", p.work_rating, p.unemployed);
    return 1;
}

// Поиск работы: 25% в месяц, зарплата 90% от прежней (не ниже МРОТ), испытательный срок 3 мес
int try_new_job(Person& p, int year, int month) {
    if (!p.alive || p.unemployed == 0) return 0;
    if (!chance(HIRE_CHANCE)) return 0;

    p.unemployed = 0;
    p.unemployed_total = 0;
    long long sal = money_round((double)p.salary * HIRE_PAY);
    p.salary = sal > MROT ? sal : MROT;
    p.work_rating = HIRE_RATING;
    p.probation = 3;
    add_happy(p, 5);
    char b1[32];
    log_event(p.name, year, month, "новая работа: оклад %s руб (испытательный срок 3 мес)", fmt_sum(p.salary, b1));
    return 1;
}

// Декабрьское повышение: рейтинг >= 75, не на испытательном сроке, шанс 20%
int try_promotion(Person& p, int year, int month) {
    if (!p.alive || p.bankrupt || month != INDEX_MONTH) return 0;
    if (p.unemployed > 0 || p.sick > 0 || p.probation > 0) return 0;
    if (p.work_rating < PROMO_MIN_RATING) return 0;
    if (!chance(PROMO_CHANCE)) return 0;

    p.salary = money_round((double)p.salary * PROMO_MULT);
    add_happy(p, 5);
    char b1[32];
    log_event(p.name, year, month, "повышение зарплаты: %s руб", fmt_sum(p.salary, b1));
    return 1;
}

// Премия: зависит от рейтинга; депрессия и плохое настроение её отменяют
long long try_bonus(Person& p, int year, int month) {
    if (!p.alive || p.bankrupt || p.unemployed > 0 || p.sick > 0) return 0;
    if (p.probation > 0 || p.depressed || p.happiness <= 30) return 0;

    double prob = 0.0;
    if (p.work_rating >= 85) prob = 0.15;
    else if (p.work_rating >= 70) prob = 0.08;
    else if (p.work_rating >= 50) prob = 0.04;
    if (!chance(prob)) return 0;

    long long gross = money_round((double)BONUS_MAX * p.work_rating / 100.0);
    long long net = gross - withhold_ndfl(p, gross);
    p.cash += net;
    p.total_income += net;
    p.inc_bonus += net;
    add_happy(p, 2);
    char b1[32];
    log_event(p.name, year, month, "премия: +%s руб (после НДФЛ)", fmt_sum(net, b1));
    return net;
}

// Банк уже начислил проценты на вклад - занесём их в статистику доходов
void track_deposit(Person& p) {
    if (p.deposit_acc < 0) return;
    Account* a = get_account(*p.bank, p.deposit_acc);
    if (a == 0 || !a->active || a->accrued <= 0) return;

    p.inc_deposit += a->accrued;
    p.total_income += a->accrued;
}

// Кэшбэк 1% с потраченной на еду суммы
long long do_cashback(Person& p) {
    if (!p.alive || p.bankrupt || p.food <= 0) return 0;
    long long back = money_round((double)p.food * CASHBACK);
    if (back <= 0) return 0;
    p.cash += back;
    p.total_income += back;
    p.inc_other += back;
    return back;
}

long long do_gift(Person& p, int year, int month) {
    if (!p.alive) return 0;
    long long amount = rnd_ll(GIFT_MIN, GIFT_MAX);
    p.cash += amount;
    p.total_income += amount;
    p.inc_other += amount;
    add_happy(p, 5);
    char b1[32];
    log_event(p.name, year, month, "денежный подарок: +%s руб", fmt_sum(amount, b1));
    return amount;
}

long long do_inheritance(Person& p, int year, int month) {
    if (!p.alive) return 0;
    long long amount = rnd_ll(INHERIT_MIN, INHERIT_MAX);
    p.cash += amount;
    p.total_income += amount;
    p.inc_other += amount;
    add_happy(p, -5);
    char b1[32];
    log_event(p.name, year, month, "наследство: +%s руб", fmt_sum(amount, b1));
    return amount;
}

// Подработка после двух месяцев подряд в минусе
void update_side_job(Person& p) {
    if (!p.alive || p.bankrupt) return;

    if (p.cash < 0) p.deficit_months++;
    else p.deficit_months = 0;

    if (p.has_side_job) {
        p.side_left--;
        if (p.side_left <= 0) {
            p.has_side_job = 0;
            p.side_left = 0;
            log_event(p.name, p.cur_year, p.cur_month, "временная подработка закончилась");
        }
    }

    if (!p.has_side_job && p.deficit_months >= SIDE_NEED) {
        p.has_side_job = 1;
        p.side_left = SIDE_LEN;
        p.side_total++;
        add_happy(p, -3);
        char b1[32];
        log_event(p.name, p.cur_year, p.cur_month, "начата подработка +%s/мес на 6 мес", fmt_sum(p.side_income, b1));
    }
}


// Кредиты: рейтинг, потребкредиты, МФО, ипотека, просрочки,
// коллекторы, рефинансирование, судебное банкротство

const int SCORE_MIN = 300;                    // минимальный кредитный рейтинг
const int SCORE_MAX = 850;                    // максимальный кредитный рейтинг

const double DOWN_PCT = 25.0;                 // первый взнос по ипотеке, %
const double MORT_RATE = 11.0;                // ставка по ипотеке, % годовых
const int MORT_YEARS = 20;                    // срок ипотеки
const int MORT_EXTEND = 60;                   // продление ипотеки при истёкшем сроке
const int MORT_BUFFER = 3;                    // подушка (месяцев расходов) до досрочного погашения
const int PDN_PCT = 50;                       // платежи не больше 50% чистого дохода
const double MORT_EARLY = 0.30;               // доля излишка на досрочное погашение ипотеки

const double MFO_RATE = 240.0;                // ставка МФО, % годовых
const long long MFO_LIMIT = 100000;           // максимум одного микрозайма
const int EARLY_BUFFER = 3;                   // подушка до досрочного погашения кредитов

const int REFI_SCORE = 680;                   // минимальный рейтинг для рефинансирования
const long long REFI_DEBT = 50000;            // минимальный долг для рефинансирования

const long long PENALTY_FLAT = 500;           // фиксированный штраф за просрочку
const double PENALTY_RATE = 0.02;             // плюс 2% от неоплаченного платежа
const int CALL_MONTH = 2;                     // коллекторы звонят со 2-го месяца
const int SEIZE_MONTH = 4;                    // со вклада списывают долг с 4-го месяца
const int CALL_HIT = -4;                      // удар по счастью от звонков

const int BANKR_MONTHS = 6;                   // длительность суда по банкротству
const long long LAWYER = 10000;               // гонорар юриста в месяц
const int BAN_MONTHS = 60;                    // запрет на кредиты после банкротства

// Ставка потребкредита по рейтингу
int consumer_rate(int score) {
    if (score >= 750) return 22;
    if (score >= 650) return 26;
    if (score >= 550) return 30;
    return 35;
}

// Лимит потребкредита по рейтингу
long long consumer_limit(int score) {
    if (score >= 750) return 500000;
    if (score >= 650) return 300000;
    if (score >= 550) return 200000;
    return 100000;
}

// Изменить рейтинг в пределах 300..850
void change_score(Person& p, int delta) {
    p.credit_score += delta;
    if (p.credit_score < SCORE_MIN) p.credit_score = SCORE_MIN;
    if (p.credit_score > SCORE_MAX) p.credit_score = SCORE_MAX;
}

// Найти свободный слот кредита (0..2); заодно чистит слоты погашенных кредитов
int free_slot(Person& p, int mfo) {
    Bank* bank = mfo ? p.mfo : p.bank;
    int* accs = mfo ? p.mfos : p.loans;
    if (bank == 0) return -1;

    for (int i = 0; i < MAX_CREDITS; ++i) {
        if (accs[i] >= 0) {
            Account* a = get_account(*bank, accs[i]);
            if (a == 0 || !a->active || a->balance <= 0) {
                if (a != 0 && a->active) close_account(*bank, accs[i]);
                accs[i] = -1;
            }
        }
        if (accs[i] < 0) return i;
    }
    return -1;
}

// Сумма платежей по всем активным кредитам (для проверки ПДН)
long long active_payments(Person& p) {
    long long s = 0;
    for (int i = 0; i < MAX_CREDITS; ++i) {
        if (p.loans[i] >= 0) {
            Account* a = get_account(*p.bank, p.loans[i]);
            if (a && a->active && a->balance > 0) {
                s += a->payment < a->balance ? a->payment : a->balance;
            }
        }
        if (p.mfo && p.mfos[i] >= 0) {
            Account* a = get_account(*p.mfo, p.mfos[i]);
            if (a && a->active && a->balance > 0) {
                s += a->payment < a->balance ? a->payment : a->balance;
            }
        }
    }
    return s;
}

// Засчитать просрочку не более одного раза в календарный месяц
void note_overdue(Person& p) {
    if (p.last_od_y != p.cur_year || p.last_od_m != p.cur_month) {
        p.overdue_months++;
        p.last_od_y = p.cur_year;
        p.last_od_m = p.cur_month;
    }
}

// Зафиксировать пропущенный платёж: штраф в долг, неоплату - в overdue
void missed_payment(Person& p, Bank& bank, int acc, long long missed, const char* label) {
    char b1[32], b2[32];
    long long penalty = PENALTY_FLAT + money_round((double)missed * PENALTY_RATE);
    add_penalty(bank, acc, penalty);

    p.overdue += missed + penalty;
    p.penalties += penalty;
    p.late_count++;
    note_overdue(p);
    change_score(p, bank.is_mfo ? -25 : -15);

    log_event(p.name, p.cur_year, p.cur_month, "просрочка (%s): недоплата %s, штраф %s",
              label, fmt_sum(missed, b1), fmt_sum(penalty, b2));
}

// Оплатить один кредитный слот: платим сколько можем, остаток - просрочка
void pay_loan_slot(Person& p, Bank* bank, int* accs, int slot, int& any_missed) {
    if (bank == 0 || accs[slot] < 0) return;

    int acc = accs[slot];
    Account* a = get_account(*bank, acc);
    if (a == 0 || !a->active || a->balance <= 0) {
        if (a != 0 && a->active) close_account(*bank, acc);
        accs[slot] = -1;
        return;
    }

    // кредит, взятый в этом месяце, платить не нужно
    if (a->opened_year == p.cur_year && a->opened_month == p.cur_month) return;

    long long due = a->payment < a->balance ? a->payment : a->balance;
    long long paid = due;
    if (p.cash < paid) paid = p.cash > 0 ? p.cash : 0;
    long long interest_part = paid < a->accrued ? paid : a->accrued;

    if (paid > 0 && bank_deposit(*bank, acc, paid)) {
        p.cash -= paid;
        p.total_expense += paid;
        p.loan_interest += interest_part;
    }

    if (paid < due) {
        any_missed = 1;
        missed_payment(p, *bank, acc, due - paid, bank->is_mfo ? "МФО" : "кредит");
    }

    if (account_debt(*bank, acc) <= 0) {
        close_account(*bank, acc);
        accs[slot] = -1;
        change_score(p, 20);
        log_event(p.name, p.cur_year, p.cur_month, "%s полностью погашен",
                  bank->is_mfo ? "микрозайм" : "кредит");
    }
}

// Платежи по всем кредитам банка и МФО
void pay_loans(Person& p) {
    if (!p.alive || p.bankrupt || p.bankrupting) return;

    int any_missed = 0;
    for (int i = 0; i < MAX_CREDITS; ++i) pay_loan_slot(p, p.bank, p.loans, i, any_missed);
    for (int i = 0; i < MAX_CREDITS; ++i) pay_loan_slot(p, p.mfo, p.mfos, i, any_missed);

    int mort_missed = (p.last_od_y == p.cur_year && p.last_od_m == p.cur_month);
    if (!any_missed && !mort_missed && p.overdue == 0) change_score(p, 1);
}

// Взять потребкредит в банке (1 = успех)
int take_consumer_loan(Person& p, long long amount, int year, int month) {
    char b1[32];
    if (!p.alive || p.bankrupt || p.bankrupting) return 0;
    if (p.credit_ban > 0 || amount <= 0) return 0;
    if (p.credit_score < 500) {
        log_event(p.name, year, month, "банк отказал в кредите: низкий рейтинг");
        return 0;
    }

    int slot = free_slot(p, 0);
    if (slot < 0) {
        log_event(p.name, year, month, "банк отказал в кредите: уже есть 3 активных кредита");
        return 0;
    }

    int score = p.credit_score;
    double rate = (double)consumer_rate(score);
    long long limit = consumer_limit(score);
    long long take = amount < limit ? amount : limit;
    long long payment = annuity(take, rate, LOAN_TERM);
    long long income = p_net_income(p);

    // ПДН: все платежи вместе не больше 50% чистого дохода
    if (income <= 0 || active_payments(p) + payment > income * PDN_PCT / 100) {
        log_event(p.name, year, month, "банк отказал в кредите: высокая долговая нагрузка (ПДН > 50%%)");
        return 0;
    }

    int acc = open_account(*p.bank, ACC_LOAN, p.name, rate, limit, year, month);
    if (acc < 0 || !bank_withdraw(*p.bank, acc, take)) {
        if (acc >= 0) close_account(*p.bank, acc);
        return 0;
    }

    p.loans[slot] = acc;
    p.cash += take;
    p.credits_taken++;
    p.borrowed += take;
    change_score(p, -5);
    log_event(p.name, year, month, "взят кредит %s под %d%% (рейтинг %d)",
              fmt_sum(take, b1), (int)rate, score);
    return 1;
}

// Взять микрозайм в МФО (1 = успех)
int take_mfo_loan(Person& p, long long amount, int year, int month) {
    char b1[32];
    if (!p.alive || p.bankrupt || p.bankrupting) return 0;
    if (p.credit_ban > 0 || p.mfo == 0 || amount <= 0) return 0;

    int slot = free_slot(p, 1);
    if (slot < 0) return 0;

    long long take = amount < MFO_LIMIT ? amount : MFO_LIMIT;
    int acc = open_account(*p.mfo, ACC_LOAN, p.name, MFO_RATE, MFO_LIMIT, year, month);
    if (acc < 0 || !bank_withdraw(*p.mfo, acc, take)) {
        if (acc >= 0) close_account(*p.mfo, acc);
        return 0;
    }

    p.mfos[slot] = acc;
    p.cash += take;
    p.micro_taken++;
    p.borrowed += take;
    change_score(p, -20);
    log_event(p.name, year, month, "взят микрозайм %s под 240%%", fmt_sum(take, b1));
    return 1;
}

void start_bankruptcy(Person& p, int year, int month); // объявление: описание ниже
void early_mortgage(Person& p);                        // объявление: описание ниже

// Отрицательные наличные: вклад -> кредит -> МФО -> суд
void handle_deficit(Person& p, int year, int month) {
    if (!p.alive || p.bankrupt || p.bankrupting || p.cash >= 0) return;

    ensure_cash(p, 50000);
    if (p.cash >= 0) return;

    take_consumer_loan(p, -p.cash + 5000, year, month);
    if (p.cash >= 0) return;

    take_mfo_loan(p, -p.cash + 5000, year, month);
    if (p.cash >= 0) return;

    start_bankruptcy(p, year, month);
}

// Найти самый дорогой долг: вернуть 1 = слот в банке, 2 = слот в МФО, 0 = долгов нет
int find_expensive(Person& p, int& slot) {
    double best = -1.0;
    int where = 0;
    slot = -1;

    for (int i = 0; i < MAX_CREDITS; ++i) {
        if (p.loans[i] >= 0) {
            Account* a = get_account(*p.bank, p.loans[i]);
            if (a && a->active && a->balance > 0 && a->rate > best) {
                best = a->rate; slot = i; where = 1;
            }
        }
        if (p.mfo && p.mfos[i] >= 0) {
            Account* a = get_account(*p.mfo, p.mfos[i]);
            if (a && a->active && a->balance > 0 && a->rate > best) {
                best = a->rate; slot = i; where = 2;
            }
        }
    }
    return where;
}

// Погасить кредит в слоте в пределах суммы, закрыть при нуле; вернуть сколько уплачено
long long repay_slot(Person& p, int where, int slot, long long budget) {
    Bank* bank = (where == 2) ? p.mfo : p.bank;
    int* accs = (where == 2) ? p.mfos : p.loans;
    if (bank == 0 || slot < 0) return 0;

    int acc = accs[slot];
    long long debt = account_debt(*bank, acc);
    if (debt <= 0) {
        accs[slot] = -1;
        return 0;
    }

    long long pay = budget < debt ? budget : debt;
    if (pay <= 0 || !bank_deposit(*bank, acc, pay)) return 0;

    if (account_debt(*bank, acc) <= 0) {
        close_account(*bank, acc);
        accs[slot] = -1;
    }
    return pay;
}

// Направить сумму на самые дорогие долги (МФО первым)
void forced_repay(Person& p, long long amount) {
    long long left = amount;
    while (left > 0) {
        int slot = -1;
        int where = find_expensive(p, slot);
        if (where != 0) {
            long long paid = repay_slot(p, where, slot, left);
            if (paid > 0) {
                left -= paid;
                continue;
            }
        }
        if (p.has_mortgage && p.mort_debt > 0) { // остаток - в ипотеку
            long long pay = left < p.mort_debt ? left : p.mort_debt;
            p.mort_debt -= pay;
            left -= pay;
        }
        break;
    }
}

// Досрочное погашение: держим подушку 3 месяца, гасим МФО -> кредиты -> ипотека
void early_repay(Person& p) {
    if (!p.alive || p.bankrupt || p.bankrupting) return;
    if (p.overdue > 0 || p.cash <= 0) return;
    char b1[32];

    long long buffer = p_expenses(p) * EARLY_BUFFER;
    if (p.cash <= buffer) return;

    long long extra = p.cash - buffer;
    while (extra > 0) {
        int slot = -1;
        int where = find_expensive(p, slot);
        if (where == 0) break;

        long long paid = repay_slot(p, where, slot, extra);
        if (paid <= 0) break;

        extra -= paid;
        p.cash -= paid;
        p.total_expense += paid;
        log_event(p.name, p.cur_year, p.cur_month, "досрочное погашение долга на %s", fmt_sum(paid, b1));
    }

    early_mortgage(p);
}

// Рефинансирование: объединить дорогие кредиты в один под меньший процент
int try_refinance(Person& p, int year, int month) {
    char b1[32];
    if (!p.alive || p.bankrupt || p.bankrupting) return 0;
    if (p.credit_ban > 0 || p.overdue_months > 0) return 0;
    if (p.credit_score < REFI_SCORE) return 0;

    int score = p.credit_score;
    double new_rate = (double)consumer_rate(score);
    int free_before = free_slot(p, 0);
    long long total_debt = 0;

    // собираем долги дороже новой ставки
    for (int i = 0; i < MAX_CREDITS; ++i) {
        if (p.mfo && p.mfos[i] >= 0) {
            Account* a = get_account(*p.mfo, p.mfos[i]);
            if (a && a->active && a->balance > 0 && a->rate > new_rate) total_debt += a->balance;
        }
        if (p.loans[i] >= 0) {
            Account* a = get_account(*p.bank, p.loans[i]);
            if (a && a->active && a->balance > 0 && a->rate > new_rate) total_debt += a->balance;
        }
    }
    if (total_debt < REFI_DEBT) return 0;

    long long payment = annuity(total_debt, new_rate, LOAN_TERM);
    if (p_net_income(p) * PDN_PCT / 100 < payment) {
        log_event(p.name, year, month, "рефинансирование отклонено: новый платёж выше 50%% дохода");
        return 0;
    }

    // сначала открываем и наполняем новый кредит - старые не трогаем, если банк откажет
    int new_acc = open_account(*p.bank, ACC_LOAN, p.name, new_rate, total_debt, year, month);
    if (new_acc < 0 || !bank_withdraw(*p.bank, new_acc, total_debt)) {
        if (new_acc >= 0) close_account(*p.bank, new_acc);
        return 0;
    }

    // закрываем дорогие кредиты
    int reuse = free_before;
    for (int i = 0; i < MAX_CREDITS; ++i) {
        if (p.mfo && p.mfos[i] >= 0) {
            Account* a = get_account(*p.mfo, p.mfos[i]);
            if (a && a->active && a->rate > new_rate) repay_slot(p, 2, i, a->balance);
        }
        if (p.loans[i] >= 0 && p.loans[i] != new_acc) {
            Account* a = get_account(*p.bank, p.loans[i]);
            if (a && a->active && a->rate > new_rate) {
                repay_slot(p, 1, i, a->balance);
                if (reuse < 0) reuse = i;
            }
        }
    }

    p.loans[reuse] = new_acc;
    p.refinanced++;
    change_score(p, -5);
    log_event(p.name, year, month, "рефинансирование: долг %s объединён под %d%% (рейтинг %d)",
              fmt_sum(total_debt, b1), (int)new_rate, score);
    return 1;
}

// Просрочка: свободные деньги -> в долг; коллекторы; списание со вклада
void collection(Person& p, int year, int month) {
    char b1[32];
    if (!p.alive || p.bankrupt || p.bankrupting) return;

    if (p.overdue > 0 && p.cash > 0) {
        long long pay = p.cash < p.overdue ? p.cash : p.overdue;
        forced_repay(p, pay);
        p.cash -= pay;
        p.overdue -= pay;
    }

    if (p.overdue <= 0 && p.overdue_months > 0) {
        p.overdue = 0;
        p.overdue_months = 0;
        change_score(p, 10);
        log_event(p.name, year, month, "просроченная задолженность полностью погашена");
        return;
    }

    if (p.overdue_months >= CALL_MONTH) {
        add_happy(p, CALL_HIT);
        log_event(p.name, year, month, "звонки коллекторов: просрочка %d мес", p.overdue_months);
    }

    if (p.overdue_months >= SEIZE_MONTH && p.deposit_acc >= 0) {
        long long seized = p.overdue < account_balance(*p.bank, p.deposit_acc)
                         ? p.overdue : account_balance(*p.bank, p.deposit_acc);
        if (seized > 0 && bank_withdraw(*p.bank, p.deposit_acc, seized)) {
            forced_repay(p, seized);
            p.overdue -= seized;
            log_event(p.name, year, month, "взыскание: со вклада списано %s в счёт просрочки", fmt_sum(seized, b1));
            if (p.overdue <= 0) {
                p.overdue = 0;
                p.overdue_months = 0;
                change_score(p, 10);
            }
        }
    }
}

// Ипотека: взнос 25%, рейтинг >= 600, без просрочек, ПДН <= 50%
int take_mortgage(Person& p, long long price, int year, int month) {
    char b1[32], b2[32], b3[32];
    if (!p.alive || p.bankrupt || p.bankrupting) return 0;
    if (p.credit_ban > 0 || p.has_mortgage || p.has_apt || price <= 0) return 0;
    if (p.credit_score < 600 || p.overdue_months > 0) {
        log_event(p.name, year, month, "ипотека отклонена: низкий рейтинг или активная просрочка");
        return 0;
    }

    long long down = money_round((double)price * DOWN_PCT / 100.0);
    long long on_deposit = (p.deposit_acc >= 0) ? account_balance(*p.bank, p.deposit_acc) : 0;
    if (p.cash + on_deposit < down) {
        log_event(p.name, year, month, "ипотека отклонена: не хватает на первоначальный взнос");
        return 0;
    }

    long long body = price - down;
    long long payment = annuity(body, MORT_RATE, MORT_YEARS * 12);
    long long income = p_net_income(p);
    if (income <= 0 || active_payments(p) + payment > income * PDN_PCT / 100) {
        log_event(p.name, year, month, "ипотека отклонена: платёж превышает 50%% дохода с учётом кредитов");
        return 0;
    }

    ensure_cash(p, down);
    if (p.cash < down) return 0;

    p.cash -= down;
    p.total_expense += down;
    p.mort_debt = body;
    p.mort_payment = payment;
    p.mort_left = MORT_YEARS * 12;
    p.has_mortgage = 1;
    p.has_apt = 1;
    p.apt_price = price;
    p.rent = 0;
    p.mort_new = 1;

    add_happy(p, 10);
    log_event(p.name, year, month, "оформлена ипотека: квартира %s, взнос %s, платёж %s",
              fmt_sum(price, b1), fmt_sum(down, b2), fmt_sum(payment, b3));
    return 1;
}

// Ежемесячный платёж по ипотеке
void pay_mortgage(Person& p) {
    if (!p.has_mortgage || !p.alive || p.bankrupt || p.bankrupting) return;
    char b1[32], b2[32];
    if (p.mort_new) { // первый платёж со следующего месяца
        p.mort_new = 0;
        return;
    }

    double mrate = month_rate(MORT_RATE);
    long long interest = accrue(p.mort_debt, mrate);
    long long body_part = p.mort_payment - interest;
    if (body_part < 0) body_part = 0;
    if (body_part > p.mort_debt) body_part = p.mort_debt;
    long long due = interest + body_part;

    long long paid = due;
    if (p.cash < paid) paid = p.cash > 0 ? p.cash : 0;
    long long paid_interest = paid < interest ? paid : interest;
    long long paid_body = paid - paid_interest;
    if (paid_body > p.mort_debt) paid_body = p.mort_debt;

    p.mort_debt -= paid_body;
    p.cash -= paid;
    p.total_expense += paid;
    p.mort_interest_total += paid_interest;
    p.mort_interest_year += paid_interest;

    if (paid < due) {
        long long missed = due - paid;
        long long penalty = PENALTY_FLAT + money_round((double)missed * PENALTY_RATE);
        p.mort_debt += penalty;
        p.penalties += penalty;
        p.overdue += missed + penalty;
        p.late_count++;
        note_overdue(p);
        change_score(p, -25);
        log_event(p.name, p.cur_year, p.cur_month, "просрочка по ипотеке: недоплата %s, штраф %s",
                  fmt_sum(missed, b1), fmt_sum(penalty, b2));
    }

    if (p.mort_debt <= 0) {
        p.has_mortgage = 0;
        p.mort_debt = 0;
        p.mort_left = 0;
        change_score(p, 30);
        add_happy(p, 20);
        log_event(p.name, p.cur_year, p.cur_month, "ИПОТЕКА ПОЛНОСТЬЮ ПОГАШЕНА");
        return;
    }

    p.mort_left--;
    if (p.mort_left <= 0) { // срок вышел, а долг остался -> продление на 5 лет
        p.mort_left = MORT_EXTEND;
        p.mort_payment = annuity(p.mort_debt, MORT_RATE, p.mort_left);
        change_score(p, -50);
        log_event(p.name, p.cur_year, p.cur_month, "реструктуризация ипотеки на 60 месяцев");
    }
}

// Досрочное погашение ипотеки: 30% излишка сверх подушки
void early_mortgage(Person& p) {
    if (!p.has_mortgage || p.bankrupt || p.bankrupting || p.overdue > 0) return;
    char b1[32];

    long long buffer = p_expenses(p) * MORT_BUFFER;
    if (p.cash <= buffer) return;

    long long extra = p.cash - buffer;
    long long pay = money_round((double)extra * MORT_EARLY);
    if (pay > p.mort_debt) pay = p.mort_debt;
    if (pay <= 0) return;

    p.mort_debt -= pay;
    p.cash -= pay;
    p.total_expense += pay;
    log_event(p.name, p.cur_year, p.cur_month, "досрочное погашение ипотеки на %s", fmt_sum(pay, b1));

    if (p.mort_debt <= 0) {
        p.has_mortgage = 0;
        p.mort_debt = 0;
        p.mort_left = 0;
        change_score(p, 30);
        add_happy(p, 20);
        log_event(p.name, p.cur_year, p.cur_month, "ИПОТЕКА ДОСРОЧНО ПОГАШЕНА");
    }
}

// Продать квартиру по рыночной цене и закрыть ипотеку
void sell_apartment(Person& p, int year, int month) {
    if (!p.has_apt) return;
    char b1[32];

    long long price = apt_price(p, year, month);
    p.cash += price;
    log_event(p.name, year, month, "продажа квартиры за %s", fmt_sum(price, b1));

    if (p.has_mortgage && p.mort_debt > 0) {
        long long repay = p.cash < p.mort_debt ? p.cash : p.mort_debt;
        p.cash -= repay;
        p.mort_debt -= repay;
    }

    p.has_apt = 0;
    p.has_mortgage = 0;
    p.mort_debt = 0;
    p.mort_payment = 0;
    p.mort_left = 0;
    if (p.rent <= 0) p.rent = MIN_RENT;
}

// Начать судебное банкротство
void start_bankruptcy(Person& p, int year, int month) {
    if (!p.alive || p.bankrupt || p.bankrupting) return;

    p.bankrupting = 1;
    p.bankrupt_left = BANKR_MONTHS;
    p.overdue_months = 0;
    p.overdue = 0;
    change_score(p, -100);
    add_happy(p, -20);
    log_event(p.name, year, month, "начата судебная процедура банкротства (6 месяцев)");
}

// Ещё один месяц суда: юрист, половина дохода кредиторам; в конце - списание долгов
void process_bankruptcy(Person& p, int year, int month) {
    if (!p.bankrupting) return;

    p.cash -= LAWYER;
    p.total_expense += LAWYER;
    p.lawyer_spent += LAWYER;
    add_happy(p, -3);
    p.bankrupt_left--;

    if (p.bankrupt_left > 0) return;

    // долги прощаются, имущество уходит
    for (int i = 0; i < MAX_CREDITS; ++i) {
        if (p.loans[i] >= 0) close_account(*p.bank, p.loans[i]);
        if (p.mfo && p.mfos[i] >= 0) close_account(*p.mfo, p.mfos[i]);
        p.loans[i] = -1;
        p.mfos[i] = -1;
    }
    if (p.deposit_acc >= 0) close_account(*p.bank, p.deposit_acc);

    p.cash = 0;
    p.has_mortgage = 0;
    p.mort_debt = 0;
    p.mort_payment = 0;
    p.mort_left = 0;
    p.has_apt = 0;

    p.bankrupt = 1;
    p.bankrupting = 0;
    p.credit_ban = BAN_MONTHS;
    p.credit_score = SCORE_MIN;

    // режим жёсткой экономии и скромное жильё
    if (p.food > AUST_FOOD) p.food = AUST_FOOD;
    if (p.utilities > AUST_UTIL) p.utilities = AUST_UTIL;
    p.rent = MIN_RENT;
    if (p.household > 2000) p.household = 2000;
    if (p.clothing > 2000) p.clothing = 2000;
    p.car.has = 0;
    pet_austerity(p.pet);

    log_event(p.name, year, month, "банкротство завершено: долги списаны, мораторий на кредиты 60 месяцев");
}

// Тикать таймер запрета на кредиты
void tick_timers(Person& p) {
    if (p.credit_ban > 0) p.credit_ban--;
}


// Случайные события жизни

const double COLD_P = 0.05;                   // простуда в месяц
const long long COLD_COST = 2000;
const double FLU_P = 0.02;                    // грипп в месяц
const long long FLU_COST = 5000;
const double POISON_P = 0.01;                 // пищевое отравление
const long long POISON_COST = 4000;
const double INJURY_P = 0.005;                // травма
const long long INJURY_COST = 35000;
const double HOSPITAL_P = 0.001;              // госпитализация
const long long HOSPITAL_COST = 90000;
const double CHRONIC_P = 0.003;               // хроническая болезнь (раз в жизни)
const long long CHRONIC_COST_M = 3000;
const int HEALTH_FLOOR = 40;                  // потолок здоровья не падает ниже 40

const int SAD_ENTER = 20;                     // депрессия ниже этого счастья
const int SAD_EXIT = 40;                      // выход из депрессии выше этого
const long long THERAPY = 12000;              // терапия в месяц
const int RECOVER = 2;                        // пассивное восстановление за месяц

const int REST_MONTH = 7;                     // отпуск в июле
const double REST_P = 0.40;
const long long REST_COST = 90000;
const double GIFT_P = 0.02;                   // подарок в месяц
const double INHERIT_P = 0.0015;              // наследство в месяц

const double TECH_P = 0.015;                  // поломка техники в месяц
const long long TECH_MIN = 8000;
const long long TECH_MAX = 45000;

const int TAX_MONTH_PROP = 11;                // налоги на имущество в ноябре
const long long APT_TAX = 5000;               // налог на квартиру
const long long CAR_TAX = 7500;               // транспортный налог

// Лечение: оплаченное лечение отнимает вдвое меньше здоровья;
// все траты на лечение идут в годовой вычет
void treat(Person& p, int year, int month, const char* name,
           long long cost, int health_loss, int sick_months) {
    char b1[32];
    int can_pay = (p.cash >= cost);
    int loss = can_pay ? health_loss / 2 : health_loss;

    p.cash -= cost;
    p.total_expense += cost;
    p.med_total += cost;
    p.med_year += cost;
    add_health(p, -loss);
    add_happy(p, -3);

    if (sick_months > 0) p.sick = sick_months;

    log_event(p.name, year, month, "%s (%s): -%s руб", name,
              can_pay ? "лечение" : "БЕЗ лечения", fmt_sum(cost, b1));
}

// Болезни: каждая крутится независимо; на больничном болеть нечем
void event_illness(Person& p, int year, int month) {
    if (!p.alive || p.sick > 0) return;

    if (chance(COLD_P)) {
        treat(p, year, month, "простуда", COLD_COST, 2, 0);
        p.colds++;
    }
    if (chance(FLU_P)) {
        treat(p, year, month, "грипп", FLU_COST, 4, 1);
        p.flus++;
    }
    if (chance(POISON_P)) {
        treat(p, year, month, "пищевое отравление", POISON_COST, 3, 0);
    }
    if (chance(INJURY_P)) {
        treat(p, year, month, "травма", INJURY_COST, 10, 1);
        p.injuries++;
    }
    if (!p.chronic && chance(CHRONIC_P)) {
        p.chronic = 1;
        p.chronic_cost = CHRONIC_COST_M;
        p.health_max -= 5;
        if (p.health_max < HEALTH_FLOOR) p.health_max = HEALTH_FLOOR;
        if (p.health > p.health_max) p.health = p.health_max;
        add_happy(p, -5);
        log_event(p.name, year, month, "хроническое заболевание (3000/мес на лекарства)");
    }
    if (chance(HOSPITAL_P)) {
        treat(p, year, month, "госпитализация", HOSPITAL_COST, 20, 2);
        p.hospitals++;
        p.health_max -= 10;
        if (p.health_max < HEALTH_FLOOR) p.health_max = HEALTH_FLOOR;
        if (p.health > p.health_max) p.health = p.health_max;
    }
}

// Депрессия: вход ниже 20 счастья, выход выше 40; терапия 12000/мес
void event_depression(Person& p, int year, int month) {
    if (!p.alive) return;

    if (!p.depressed && p.happiness < SAD_ENTER) {
        p.depressed = 1;
        p.depressed_months = 0;
        log_event(p.name, year, month, "ДЕПРЕССИЯ началась");
    }
    if (!p.depressed) return;

    p.depressed_months++;
    p.cash -= THERAPY;
    p.total_expense += THERAPY;
    p.therapy_spent += THERAPY;

    if (p.cash >= 0) add_happy(p, 5);  // терапия помогла
    else add_happy(p, -5);             // лечился в долг - стало хуже

    if (p.happiness > SAD_EXIT) {
        p.depressed = 0;
        log_event(p.name, year, month, "вышел из депрессии после терапии");
    }
}

// Поломка бытовой техники: холодильник, стиралка, телефон
void event_appliance(Person& p, int year, int month) {
    if (!p.alive || !chance(TECH_P)) return;
    char b1[32];

    long long cost = rnd_ll(TECH_MIN, TECH_MAX);
    p.cash -= cost;
    p.total_expense += cost;
    add_happy(p, -3);
    log_event(p.name, year, month, "поломка бытовой техники: -%s руб", fmt_sum(cost, b1));
}

// Налог на имущество и транспортный налог в ноябре
void event_prop_taxes(Person& p, int year, int month) {
    if (!p.alive || p.bankrupt || month != TAX_MONTH_PROP) return;
    char b1[32];

    long long total = 0;
    if (p.has_apt) total += APT_TAX;
    if (p.car.has) total += CAR_TAX;
    if (total <= 0) return;

    p.cash -= total;
    p.total_expense += total;
    log_event(p.name, year, month, "налог на имущество и транспорт: -%s руб", fmt_sum(total, b1));
}

// Отпуск в июле: платим из наличных или снимаем с вклада; не хватает - сидим дома
void event_vacation(Person& p, int year, int month) {
    if (!p.alive || p.bankrupt || month != REST_MONTH) return;
    if (!chance(REST_P)) return;
    char b1[32];

    if (p.cash < REST_COST) ensure_cash(p, REST_COST);
    if (p.cash < REST_COST) return;

    p.cash -= REST_COST;
    p.total_expense += REST_COST;
    add_happy(p, 10);
    log_event(p.name, year, month, "отпуск: -%s руб (+10 счастья)", fmt_sum(REST_COST, b1));
}

// Подарки и редкое наследство
void event_random_money(Person& p, int year, int month) {
    if (!p.alive) return;
    if (chance(GIFT_P)) do_gift(p, year, month);
    if (chance(INHERIT_P)) do_inheritance(p, year, month);
}

// Пассивный дрейф счастья: работа -1, своё жильё +3 / аренда -1, кредит -2, МФО -3
void event_mood(Person& p) {
    if (!p.alive || p.bankrupt) return;

    if (p.unemployed == 0) add_happy(p, -1);
    add_happy(p, p.has_apt ? 3 : -1);

    for (int i = 0; i < MAX_CREDITS; ++i) {
        if (p.loans[i] >= 0 && account_debt(*p.bank, p.loans[i]) > 0) {
            add_happy(p, -2);
            break;
        }
    }
    for (int i = 0; i < MAX_CREDITS; ++i) {
        if (p.mfo && p.mfos[i] >= 0 && account_debt(*p.mfo, p.mfos[i]) > 0) {
            add_happy(p, -3);
            break;
        }
    }
}

// Естественное восстановление здоровья и счастья
void event_recovery(Person& p) {
    if (!p.alive) return;
    if (p.health < p.health_max) add_health(p, RECOVER);
    if (p.happiness < 100) add_happy(p, RECOVER);
}


// Ежемесячные обязательные расходы - каждая категория
// считается отдельной функцией

// Еда: оплата + плавная инфляция каждый месяц
void spend_food(Person& p) {
    if (!p.alive) return;
    p.cash -= p.food;
    p.total_expense += p.food;
    p.food = inflate(p.food, INFL_FOOD, 1);
}

// ЖКХ: оплата + скачок цены раз в год в июле
void spend_utilities(Person& p) {
    if (!p.alive) return;
    p.cash -= p.utilities;
    p.total_expense += p.utilities;
    if (p.cur_month == UTIL_MONTH) p.utilities = inflate(p.utilities, INFL_UTIL, 12);
}

// Аренда: оплата + пересмотр договора раз в год в сентябре
void spend_rent(Person& p) {
    if (!p.alive) return;
    p.cash -= p.rent;
    p.total_expense += p.rent;
    if (p.cur_month == RENT_MONTH) p.rent = inflate(p.rent, INFL_RENT, 12);
}

// Бытовая химия: оплата + инфляция
void spend_household(Person& p) {
    if (!p.alive) return;
    p.cash -= p.household;
    p.total_expense += p.household;
    p.household = inflate(p.household, INFL_HOUSE, 1);
}

// Одежда: оплата + инфляция
void spend_clothing(Person& p) {
    if (!p.alive) return;
    p.cash -= p.clothing;
    p.total_expense += p.clothing;
    p.clothing = inflate(p.clothing, INFL_CLOTH, 1);
}

// Лекарства при хронической болезни
void chronic_pay(Person& p) {
    if (!p.alive || !p.chronic || p.bankrupting) return;
    p.cash -= p.chronic_cost;
    p.total_expense += p.chronic_cost;
    p.med_total += p.chronic_cost;
    p.med_year += p.chronic_cost;
}

// Излишек наличных сверх CASH_KEEP отправить на вклад
void keep_on_deposit(Person& p) {
    if (!p.alive) return;
    if (p.cash > CASH_KEEP && p.overdue == 0 && !p.bankrupting) {
        to_deposit(p, p.cash - CASH_KEEP);
    }
}


// Мир: два банка и два человека со стратегиями

struct World {
    Bank alpha;                               // основной банк
    Bank mfo;                                 // микрофинансовая организация
    Person alice;                             // стратегия: ипотека
    Person bob;                               // стратегия: накопления
};

// Один прогон: 30 лет жизни Алисы и Боба
struct RunResult {
    long long alice_net;                      // итоговый капитал Алисы
    long long bob_net;                        // итоговый капитал Боба
    long long alice_liquid;                   // ликвидный капитал Алисы
    long long bob_liquid;                     // ликвидный капитал Боба
    int alice_home_year;                      // год покупки квартиры Алисой (0 = не купила)
    int bob_home_year;                        // год покупки квартиры Бобом (0 = не купил)
    int alice_paid;                           // Алиса полностью погасила ипотеку
};

// Накопленная статистика по всем прогонам
struct Stats {
    double a_net, b_net;                      // суммы капиталов
    double a_liq, b_liq;                      // суммы ликвидных капиталов
    double a_inc, b_inc;                      // суммы доходов
    double a_exp, b_exp;                      // суммы расходов
    double a_mort_int;                        // проценты по ипотеке Алисы
    double a_med, b_med;                      // медицина и терапия
    double a_hap, b_hap;                      // итоговое счастье
    double a_hea, b_hea;                      // итоговое здоровье
    double a_score, b_score;                  // итоговый кредитный рейтинг
    double a_side, b_side;                    // количество подработок
    double a_home_y, b_home_y;                // суммы годов покупки жилья
    int a_homes, b_homes;                     // прогонов с квартирой
    int a_paid;                               // прогонов с погашенной ипотекой
    int a_wins, b_wins, draws;                // победы по капиталу
    int a_bankr, b_bankr;                     // банкротства
    int a_depr, b_depr;                       // депрессии на финише
    int a_died, b_died;                       // смерти
};

void stats_init(Stats& s) {
    s.a_net = s.b_net = 0;
    s.a_liq = s.b_liq = 0;
    s.a_inc = s.b_inc = 0;
    s.a_exp = s.b_exp = 0;
    s.a_mort_int = 0;
    s.a_med = s.b_med = 0;
    s.a_hap = s.b_hap = 0;
    s.a_hea = s.b_hea = 0;
    s.a_score = s.b_score = 0;
    s.a_side = s.b_side = 0;
    s.a_home_y = s.b_home_y = 0;
    s.a_homes = s.b_homes = 0;
    s.a_paid = 0;
    s.a_wins = s.b_wins = s.draws = 0;
    s.a_bankr = s.b_bankr = 0;
    s.a_depr = s.b_depr = 0;
    s.a_died = s.b_died = 0;
}

// Создать мир: банки, счета, одинаковые стартовые условия
void world_init(World& w) {
    bank_init(w.alpha, "AlphaBank", 0);
    bank_init(w.mfo, "MicroFinance", 1);

    person_init(w.alice, "Alice", w.alpha);
    person_init(w.bob, "Bob", w.alpha);

    attach_accounts(w.alice,
        open_account(w.alpha, ACC_DEBIT, "Alice", 0.0, 0, START_YEAR, START_MONTH),
        open_account(w.alpha, ACC_DEPOSIT, "Alice", DEPOSIT_RATE, 0, START_YEAR, START_MONTH));
    attach_mfo(w.alice, w.mfo);

    attach_accounts(w.bob,
        open_account(w.alpha, ACC_DEBIT, "Bob", 0.0, 0, START_YEAR, START_MONTH),
        open_account(w.alpha, ACC_DEPOSIT, "Bob", DEPOSIT_RATE, 0, START_YEAR, START_MONTH));
    attach_mfo(w.bob, w.mfo);

    w.alice.wants_mortgage = 1;               // Алиса берёт ипотеку при первой возможности
    w.bob.wants_mortgage = 0;                 // Боб копит и покупает за наличные

    w.alice.rent = 30000;
    w.bob.rent = 30000;
}


// Один месяц жизни человека. Всё идёт по порядку,
// как в реальной жизни: сначала зарплата, потом траты,
// потом события месяца, потом платежи по долгам.
void person_month(Person& p, int year, int month) {
    if (!p.alive) return;

    // доходы
    track_deposit(p);                         // проценты по вкладу -> в статистику
    pay_salary(p);                            // зарплата / пособия, удержание НДФЛ

    // обязательные расходы
    spend_food(p);                            // еда + инфляция 7% в месяц
    spend_utilities(p);                       // ЖКХ + скачок цены в июле
    spend_rent(p);                            // аренда + пересмотр договора в сентябре
    spend_household(p);                       // бытовая химия + инфляция
    spend_clothing(p);                        // одежда + инфляция
    car_month(p, year, month);                // топливо, страховка, поломки, штрафы, ДТП
    pet_month(p, year, month);                // корм, ветеринар, болезни, старость питомца
    chronic_pay(p);                           // лекарства при хронической болезни

    // жильё и кредиты
    pay_mortgage(p);                          // платёж по ипотеке (или просрочка)
    pay_loans(p);                             // платежи по кредитам и микрозаймам
    tick_timers(p);                           // тикает запрет на кредиты
    do_refund(p, month);                      // налоговый вычет в апреле

    // случайные события
    event_illness(p, year, month);            // простуда, грипп, отравление, травма, больница
    event_depression(p, year, month);         // депрессия и терапия 12000/мес
    event_appliance(p, year, month);          // поломка бытовой техники
    event_prop_taxes(p, year, month);         // налог на имущество и транспорт (ноябрь)
    event_vacation(p, year, month);           // отпуск в июле за 90000
    event_random_money(p, year, month);       // подарки и редкое наследство
    event_mood(p);                            // счастье тянут вниз работа, аренда, долги
    event_recovery(p);                        // +2 здоровья и счастья в месяц

    // выживание и долги
    update_side_job(p);                       // 2 месяца в минусе -> подработка на 6 месяцев
    process_bankruptcy(p, year, month);       // месяц суда: юрист, удержание половины дохода
    handle_deficit(p, year, month);           // минус: вклад -> кредит -> МФО -> банкротство
    collection(p, year, month);               // погашение просрочки, коллекторы, взыскание
    try_refinance(p, year, month);            // объединить дорогие кредиты под меньший %
    early_repay(p);                           // досрочно гасить дорогие долги с излишка

    // карьера
    try_promotion(p, year, month);            // повышение в декабре при рейтинге >= 75
    try_bonus(p, year, month);                // премия по рейтингу (не в депрессии)
    try_dismiss(p, year, month);              // риск увольнения по рейтингу
    try_new_job(p, year, month);              // поиск работы при безработице

    // финал месяца
    do_cashback(p);                           // 1% кэшбэка с еды
    keep_on_deposit(p);                       // излишек наличных -> на вклад под проценты
}

// Один месяц мира: банки начисляют проценты,
// Алиса подаёт заявку на ипотеку при накопленном взносе,
// оба проживают месяц, Боб покупает квартиру за наличные
void world_month(World& w, int year, int month) {
    w.alice.cur_year = year;
    w.alice.cur_month = month;
    w.bob.cur_year = year;
    w.bob.cur_month = month;

    bank_month(w.alpha);
    bank_month(w.mfo);

    // стратегия Алисы: ипотека, как только накоплен первый взнос
    if (w.alice.wants_mortgage && !w.alice.has_apt && w.alice.alive && !w.alice.bankrupt) {
        long long price = apt_price(w.alice, year, month);
        long long down = money_round((double)price * DOWN_PCT / 100.0);
        long long on_dep = account_balance(w.alpha, w.alice.deposit_acc);
        char b1[32];
        if (w.alice.cash + on_dep >= down) {
            log_event(w.alice.name, year, month, "набран первый взнос (%s), подаёт заявку на ипотеку", fmt_sum(down, b1));
            take_mortgage(w.alice, price, year, month); // внутри печатается одобрение или причина отказа
        }
    }

    person_month(w.alice, year, month);
    person_month(w.bob, year, month);

    // стратегия Боба: купить квартиру за наличные, когда накоплена полная сумма
    if (!w.bob.wants_mortgage && !w.bob.has_apt && w.bob.alive && !w.bob.bankrupt) {
        long long price = apt_price(w.bob, year, month);
        if (account_balance(w.alpha, w.bob.deposit_acc) >= price) {
            if (bank_withdraw(w.alpha, w.bob.deposit_acc, price)) {
                w.bob.has_apt = 1;
                w.bob.apt_price = price;
                w.bob.rent = 0;
                add_happy(w.bob, 15);
                char b1[32];
                log_event(w.bob.name, year, month, "купил квартиру за наличные: -%s руб", fmt_sum(price, b1));
            }
        }
    }
}

// Следующий месяц календаря
void next_month(int& year, int& month) {
    month++;
    if (month == 13) {
        year++;
        month = 1;
    }
}

// Помесячная сводка для режима -1
void trace_month(World& w, int year, int month) {
    char a1[32], a2[32], a3[32], b1[32], b2[32];
    printf("  [%04d-%02d] Alice: кэш %10s, вклад %10s, ипотека %10s | Bob: кэш %10s, вклад %10s\n",
           year, month,
           fmt_sum(w.alice.cash, a1), fmt_sum(account_balance(w.alpha, w.alice.deposit_acc), a2),
           fmt_sum(w.alice.mort_debt, a3),
           fmt_sum(w.bob.cash, b1), fmt_sum(account_balance(w.alpha, w.bob.deposit_acc), b2));

    if (month == 12) {
        printf("  === Конец %d года ===\n", year);
        printf("    Alice: здоровье %d, счастье %d, рейтинг работы %d, кредитный рейтинг %d, квартира: %s\n",
               w.alice.health, w.alice.happiness, w.alice.work_rating, w.alice.credit_score,
               w.alice.has_apt ? "да" : "нет");
        printf("    Bob:   здоровье %d, счастье %d, рейтинг работы %d, кредитный рейтинг %d, квартира: %s\n",
               w.bob.health, w.bob.happiness, w.bob.work_rating, w.bob.credit_score,
               w.bob.has_apt ? "да" : "нет");
    }
}

// Один полный прогон на 360 месяцев
RunResult run_one(unsigned seed, World& w, int trace) {
    srand(seed);
    g_verbose = trace;
    world_init(w);

    RunResult r;
    r.alice_net = r.bob_net = 0;
    r.alice_liquid = r.bob_liquid = 0;
    r.alice_home_year = r.bob_home_year = 0;
    r.alice_paid = 0;

    int year = START_YEAR;
    int month = START_MONTH;

    for (int step = 0; step < SIM_MONTHS; ++step) {
        int alice_had_apt = w.alice.has_apt;
        int bob_had_apt = w.bob.has_apt;

        world_month(w, year, month);

        if (!alice_had_apt && w.alice.has_apt) r.alice_home_year = year;
        if (!bob_had_apt && w.bob.has_apt) r.bob_home_year = year;

        if (trace) trace_month(w, year, month);
        next_month(year, month);
    }

    w.alice.cur_year = year;
    w.alice.cur_month = month;
    w.bob.cur_year = year;
    w.bob.cur_month = month;

    r.alice_net = p_net_worth(w.alice);
    r.bob_net = p_net_worth(w.bob);
    r.alice_liquid = p_liquid(w.alice);
    r.bob_liquid = p_liquid(w.bob);
    r.alice_paid = (w.alice.has_apt && !w.alice.has_mortgage && !w.alice.bankrupt);
    return r;
}

// Добавить один прогон в статистику
void accumulate(Stats& s, World& w, RunResult& r) {
    s.a_net += (double)r.alice_net;
    s.b_net += (double)r.bob_net;
    s.a_liq += (double)r.alice_liquid;
    s.b_liq += (double)r.bob_liquid;
    s.a_inc += (double)w.alice.total_income;
    s.b_inc += (double)w.bob.total_income;
    s.a_exp += (double)w.alice.total_expense;
    s.b_exp += (double)w.bob.total_expense;
    s.a_mort_int += (double)w.alice.mort_interest_total;
    s.a_med += (double)(w.alice.med_total + w.alice.therapy_spent);
    s.b_med += (double)(w.bob.med_total + w.bob.therapy_spent);
    s.a_hap += w.alice.happiness;
    s.b_hap += w.bob.happiness;
    s.a_hea += w.alice.health;
    s.b_hea += w.bob.health;
    s.a_score += w.alice.credit_score;
    s.b_score += w.bob.credit_score;
    s.a_side += w.alice.side_total;
    s.b_side += w.bob.side_total;

    if (w.alice.has_apt) {
        s.a_homes++;
        s.a_home_y += r.alice_home_year;
    }
    if (w.bob.has_apt) {
        s.b_homes++;
        s.b_home_y += r.bob_home_year;
    }
    if (r.alice_paid) s.a_paid++;

    if (r.alice_net > r.bob_net) s.a_wins++;
    else if (r.bob_net > r.alice_net) s.b_wins++;
    else s.draws++;

    if (w.alice.bankrupt) s.a_bankr++;
    if (w.bob.bankrupt) s.b_bankr++;
    if (w.alice.depressed) s.a_depr++;
    if (w.bob.depressed) s.b_depr++;
    if (!w.alice.alive) s.a_died++;
    if (!w.bob.alive) s.b_died++;
}

// Итоговая таблица и выводы
void print_stats(Stats& s, int runs) {
    double n = (double)runs;

    printf("\n==============================================================\n");
    printf("  ИТОГИ A/B ТЕСТА: %d прогонов по %d лет\n", runs, SIM_YEARS);
    printf("  Alice - ипотека | Bob - накопления на вкладе\n");
    printf("==============================================================\n");
    printf("  Показатель (среднее)          Alice           Bob\n");
    printf("  Чистый капитал:          %14.0f  %14.0f\n", s.a_net / n, s.b_net / n);
    printf("  Ликвидный капитал:       %14.0f  %14.0f\n", s.a_liq / n, s.b_liq / n);
    printf("  Недвижимость в капитале: %14.0f  %14.0f\n", (s.a_net - s.a_liq) / n, (s.b_net - s.b_liq) / n);
    printf("  Доходы за 30 лет:        %14.0f  %14.0f\n", s.a_inc / n, s.b_inc / n);
    printf("  Расходы за 30 лет:       %14.0f  %14.0f\n", s.a_exp / n, s.b_exp / n);
    printf("  Проценты по ипотеке:     %14.0f  %14.0f\n", s.a_mort_int / n, 0.0);
    printf("  Медицина и терапия:      %14.0f  %14.0f\n", s.a_med / n, s.b_med / n);
    printf("  Счастье в конце:         %14.1f  %14.1f\n", s.a_hap / n, s.b_hap / n);
    printf("  Здоровье в конце:        %14.1f  %14.1f\n", s.a_hea / n, s.b_hea / n);
    printf("  Кредитный рейтинг:       %14.1f  %14.1f\n", s.a_score / n, s.b_score / n);
    printf("  Подработок за жизнь:     %14.1f  %14.1f\n", s.a_side / n, s.b_side / n);
    printf("--------------------------------------------------------------\n");
    printf("  Купили квартиру:         %10d/%d     %10d/%d\n", s.a_homes, runs, s.b_homes, runs);
    if (s.a_homes > 0 && s.b_homes > 0) {
        printf("  Средний год покупки:     %14.1f  %14.1f\n", s.a_home_y / s.a_homes, s.b_home_y / s.b_homes);
    }
    printf("  Погасили ипотеку:        %10d/%d     %10d/%d\n", s.a_paid, runs, 0, runs);
    printf("  Побед по капиталу:       %10d        %10d (ничьих: %d)\n", s.a_wins, s.b_wins, s.draws);
    printf("  Банкротств:              %10d        %10d\n", s.a_bankr, s.b_bankr);
    printf("  Депрессий в конце:       %10d        %10d\n", s.a_depr, s.b_depr);
    printf("  Умерло:                  %10d        %10d\n", s.a_died, s.b_died);
    printf("==============================================================\n");

    double diff = s.b_net > 0.0 ? (s.a_net - s.b_net) / s.b_net * 100.0 : 0.0;
    printf("ВЫВОД 1 (что выгоднее): ");
    if (s.a_wins > s.b_wins && s.a_net > s.b_net) {
        printf("ипотека выгоднее накоплений: капитал Алисы в среднем на %.1f%% выше,\n", diff);
        printf("  она выигрывает %d из %d прогонов (экономия на аренде и рост цен на жильё\n", s.a_wins, runs);
        printf("  перекрывают переплату по процентам).\n");
    } else if (s.b_wins > s.a_wins && s.b_net > s.a_net) {
        printf("накопления выгоднее ипотеки: капитал Боба в среднем на %.1f%% выше,\n", -diff);
        printf("  он выигрывает %d из %d прогонов (проценты по вкладу и отсутствие переплаты банку\n", s.b_wins, runs);
        printf("  перевешивают ожидание, пока копится первая сумма).\n");
    } else {
        printf("стратегии близки по результату (победы %d:%d, ничьих %d).\n", s.a_wins, s.b_wins, s.draws);
    }

    printf("ВЫВОД 2 (качество жизни):\n");
    printf("  Alice: счастье %.1f/100, банкротств %d из %d -> ", s.a_hap / n, s.a_bankr, runs);
    if (s.a_hap / n >= 70.0 && s.a_bankr <= runs / 10) printf("хорошая и устойчивая модель жизни.\n");
    else if (s.a_hap / n >= 70.0) printf("в целом счастливая, но с заметным риском долговой ямы.\n");
    else printf("тяжёлая модель жизни.\n");
    printf("  Bob:   счастье %.1f/100, банкротств %d из %d -> ", s.b_hap / n, s.b_bankr, runs);
    if (s.b_hap / n >= 70.0 && s.b_bankr <= runs / 10) printf("хорошая и устойчивая модель жизни.\n");
    else if (s.b_hap / n >= 70.0) printf("в целом счастливая, но с заметным риском долговой ямы.\n");
    else printf("тяжёлая модель жизни.\n");
    printf("==============================================================\n");
}


// Режимы запуска

// Один прогон с полной помесячной трассировкой
void run_single(unsigned seed) {
    printf("Один прогон на %d месяцев, seed=%u (полный лог событий)\n", SIM_MONTHS, seed);

    World w;
    RunResult r = run_one(seed, w, 1);

    print_person(w.alice);
    print_person(w.bob);
    print_bank(w.alpha);
    print_bank(w.mfo);

    char b1[32], b2[32];
    printf("\nИТОГ ПРОГОНА: капитал Alice = %s руб, капитал Bob = %s руб -> ",
           fmt_sum(r.alice_net, b1), fmt_sum(r.bob_net, b2));
    if (r.alice_net > r.bob_net) printf("выиграла Alice (ипотека)\n");
    else if (r.bob_net > r.alice_net) printf("выиграл Bob (накопления)\n");
    else printf("ничья\n");
}

// A/B тест: 100 прогонов с живым прогрессом каждые 10
void run_benchmark(unsigned base_seed, int verbose) {
    printf("A/B тест: %d прогонов по %d лет (seed=%u)\n", RUNS, SIM_YEARS, base_seed);
    printf("Alice копит на первый взнос и берёт ипотеку, Bob копит на покупку за наличные.\n\n");

    g_verbose = 0;
    Stats st;
    stats_init(st);
    clock_t t0 = clock();

    for (int run = 1; run <= RUNS; ++run) {
        World w;
        RunResult r = run_one(base_seed + (unsigned)(run - 1), w, 0);
        accumulate(st, w, r);

        if (run == 1 || run % 10 == 0) {
            double sec = (double)(clock() - t0) / CLOCKS_PER_SEC;
            char a[32], b[32];
            printf("  Прогон %3d/%d | ср. капитал: Alice %14s | Bob %14s | победы %d:%d | банкротств %d:%d | %.2f сек\n",
                   run, RUNS,
                   fmt_sum((long long)(st.a_net / run), a),
                   fmt_sum((long long)(st.b_net / run), b),
                   st.a_wins, st.b_wins, st.a_bankr, st.b_bankr, sec);
        }
    }

    print_stats(st, RUNS);

    if (verbose) {
        printf("\n=== Подробный лог прогона seed=%u (флаг -v) ===\n", base_seed);
        World w;
        run_one(base_seed, w, 1);
    }
}


// Разбор аргументов командной строки: -v, -1, -s <число>

void parse_args(int argc, char** argv, int& single, int& verbose, unsigned& seed) {
    single = 0;
    verbose = 0;
    seed = (unsigned)time(0); // по умолчанию - текущее время

    for (int i = 1; i < argc; ++i) {
        if (strcmp(argv[i], "-v") == 0) {
            verbose = 1;
        } else if (strcmp(argv[i], "-1") == 0) {
            single = 1;
        } else if (strcmp(argv[i], "-s") == 0 && i + 1 < argc) {
            seed = (unsigned)atoi(argv[++i]);
        } else {
            printf("Неизвестный аргумент: %s (доступны: -v, -1, -s <seed>)\n", argv[i]);
        }
    }
}


// Точка входа

#ifdef _WIN32
#include <windows.h> // SetConsoleOutputCP - русские буквы в консоли Windows
#endif

int main(int argc, char** argv) {
#ifdef _WIN32
    SetConsoleOutputCP(65001); // UTF-8
#endif

    int single, verbose;
    unsigned seed;
    parse_args(argc, argv, single, verbose, seed);

    if (single) {
        run_single(seed);
    } else {
        run_benchmark(seed, verbose);
    }
    return 0;
}
