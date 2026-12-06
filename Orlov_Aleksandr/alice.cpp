#define NOMINMAX

#include <iostream>
#include <string>
#include <limits>
#include <iomanip>
#include <windows.h>
#include <cstdlib>
#include <ctime>

using namespace std;


// Структура для хранения информации о человеке
struct Person
{
    string name;
    int age = 0;

    // Информация о работе
    double main_salary = 0;
    double second_salary = 0;

    // Накопления
    double savings = 0;

    // Ежемесячные расходы
    double food_expenses = 0;
    double utilities_expenses = 0;

    // Ежегодное повышение зарплаты
    double salary_raise = 0;

    // Индивидуальная инфляция
    double food_inflation = 0;
    double utilities_inflation = 0;

    // Годовая ставка по накоплениям
    double savings_interest_rate = 0;

    // Склонность к азартным играм
    bool gambling_addiction = false;
};


// Функция для ввода целого числа
int read_int(string message, int min_value, int max_value)
{
    int value;

    while (true)
    {
        cout << message;

        if (cin >> value)
        {
            if (value >= min_value && value <= max_value)
            {
                return value;
            }
            else
            {
                cout << "Ошибка! Введите число от "
                    << min_value << " до "
                    << max_value << endl;
            }
        }
        else
        {
            cout << "Ошибка! Нужно ввести целое число." << endl;

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
}


// Функция для ввода денежного значения
// Также проверяем, чтобы значение не было отрицательным
// и не превышало установленный предел

double read_double(string message, double min_value, double max_value)
{
    double value;

    while (true)
    {
        cout << message;

        if (cin >> value)
        {
            if (value >= min_value && value <= max_value)
            {
                return value;
            }
            else
            {
                cout << "Ошибка! Введите значение от "
                    << min_value << " до "
                    << max_value << endl;
            }
        }
        else
        {
            cout << "Ошибка! Нужно ввести число." << endl;

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
}


// Функция для ввода имени
string read_name(string message)
{
    string value;

    while (true)
    {
        cout << message;

        cin >> ws;
        getline(cin, value);

        if (value.length() > 0)
        {
            return value;
        }
        else
        {
            cout << "Имя не может быть пустым!" << endl;
        }
    }
}


// Создание нового человека
Person create_person(int number)
{
    Person person;

    cout << endl;
    cout << "====================================" << endl;
    cout << "         СОЗДАНИЕ ЧЕЛОВЕКА " << number << endl;
    cout << "====================================" << endl;

    person.name = read_name("Введите имя: ");

    person.age = read_int(
        "Введите возраст: ", 18, 100
    );

    cout << endl;
    cout << "====================================" << endl;
    cout << "          ИНФОРМАЦИЯ О РАБОТЕ" << endl;
    cout << "====================================" << endl;

    person.main_salary = read_double(
        "Зарплата на основной работе в месяц: ",
        0, 10000000
    );

    cout << endl;
    cout << "Если второй работы нет, введите 0." << endl;

    person.second_salary = read_double(
        "Зарплата на второй работе в месяц: ",
        0, 10000000
    );

    cout << endl;
    cout << "====================================" << endl;
    cout << "             НАКОПЛЕНИЯ" << endl;
    cout << "====================================" << endl;

    person.savings = read_double(
        "Сколько денег имеется на счету: ",
        0, 100000000
    );

    person.savings_interest_rate = read_double(
        "Годовая ставка по накоплениям в процентах: ",
        0, 100
    );

    cout << endl;
    cout << "====================================" << endl;
    cout << "          ЕЖЕМЕСЯЧНЫЕ РАСХОДЫ" << endl;
    cout << "====================================" << endl;

    person.food_expenses = read_double(
        "Расходы на продукты за месяц: ",
        0, 10000000
    );

    person.utilities_expenses = read_double(
        "Коммунальные расходы за месяц: ",
        0, 10000000
    );

    cout << endl;
    cout << "====================================" << endl;
    cout << "        ИЗМЕНЕНИЕ ЗАРПЛАТЫ" << endl;
    cout << "====================================" << endl;

    person.salary_raise = read_double(
        "Ежегодное повышение зарплаты в процентах: ",
        0, 100
    );

    cout << endl;
    cout << "====================================" << endl;
    cout << "              ИНФЛЯЦИЯ" << endl;
    cout << "====================================" << endl;

    person.food_inflation = read_double(
        "Ежегодная инфляция продуктов в процентах: ",
        0, 100
    );

    person.utilities_inflation = read_double(
        "Ежегодная инфляция коммунальных услуг в процентах: ",
        0, 100
    );

    cout << endl;
    cout << "====================================" << endl;
    cout << "       АЗАРТНЫЕ ИГРЫ" << endl;
    cout << "====================================" << endl;

    cout << "Учитывать у человека склонность к азартным играм?" << endl;
    cout << "0 - нет, 1 - да." << endl;

    int gambling_choice = read_int(
        "Ваш выбор: ", 0, 1
    );

    if (gambling_choice == 1)
    {
        person.gambling_addiction = true;

        cout << "Склонность к азартным играм включена." << endl;
        cout << "Каждый год будет проверяться вероятность" << endl;
        cout << "крупного игрового события." << endl;
    }
    else
    {
        person.gambling_addiction = false;

        cout << "Азартные игры в модели отключены." << endl;
    }

    return person;
}


// Расчет ежемесячного дохода от работы человека (основная + вторая работа)
// Проценты по накоплениям считаются отдельно

double calculate_monthly_income(Person person)
{
    double total_income = 0;

    total_income = person.main_salary + person.second_salary;

    return total_income;
}


// Расчет ежемесячных расходов человека
double calculate_monthly_expenses(Person person)
{
    double total_expenses = 0;

    total_expenses = person.food_expenses
        + person.utilities_expenses;

    return total_expenses;
}


// Расчет остатка денег за месяц
double calculate_monthly_balance(Person person)
{
    double income;
    double expenses;
    double balance;

    income = calculate_monthly_income(person);

    expenses = calculate_monthly_expenses(person);

    balance = income - expenses;

    return balance;
}


// Расчет процентов по накоплениям за один месяц
// Если денег на счету нет или баланс отрицательный,
// проценты не начисляются

double calculate_monthly_interest(Person person)
{
    double monthly_interest = 0;

    if (person.savings > 0)
    {
        monthly_interest = person.savings
            * (person.savings_interest_rate / 100)
            / 12;
    }

    return monthly_interest;
}


// Увеличение зарплаты и расходов с учетом инфляции
void apply_yearly_changes(Person& person)
{
    // Увеличиваем основную зарплату
    person.main_salary = person.main_salary
        * (1 + person.salary_raise / 100);

    // Увеличиваем зарплату со второй работы
    person.second_salary = person.second_salary
        * (1 + person.salary_raise / 100);

    // Увеличиваем расходы на продукты
    person.food_expenses = person.food_expenses
        * (1 + person.food_inflation / 100);

    // Увеличиваем коммунальные расходы
    person.utilities_expenses = person.utilities_expenses
        * (1 + person.utilities_inflation / 100);
}


// Случайное событие, связанное с азартными играми
// Функция возвращает финансовый результат события

double process_gambling_event(Person& person, int year)
{
    double gambling_result = 0;
    double lost_money = 0;
    double jackpot_amount = 0;

    int event_chance;
    int result_chance;

    // Если склонности к азартным играм нет,
    // случайное событие не проводится
    if (person.gambling_addiction == false)
    {
        return 0;
    }

    // Вероятность крупного игрового события - 15 процентов в год
    event_chance = rand() % 100 + 1;

    cout << endl;
    cout << "------------------------------------" << endl;
    cout << "Проверка азартного события: " << person.name << endl;
    cout << "Год моделирования: " << year << endl;

    if (event_chance <= 15)
    {
        cout << "Произошло крупное игровое событие!" << endl;

        // Определяем исход события
        // 80 процентов - проигрыш, 20 процентов - крупный выигрыш
        result_chance = rand() % 100 + 1;

        if (result_chance <= 80)
        {
            cout << "Результат: проигрыш." << endl;

            if (person.savings > 0)
            {
                lost_money = person.savings;

                person.savings = 0;

                gambling_result = -lost_money;

                cout << "Человек проиграл все накопления." << endl;
                cout << "Потеряно денег: " << fixed << setprecision(2)
                    << lost_money << endl;
            }
            else
            {
                cout << "Положительных накоплений уже нет." << endl;
                cout << "Текущий отрицательный баланс не изменился." << endl;
            }
        }
        else
        {
            cout << "Результат: крупный выигрыш!" << endl;

            // Крупный выигрыш равен пяти годовым доходам от работы
            jackpot_amount = calculate_monthly_income(person)
                * 12 * 5;

            person.savings = person.savings + jackpot_amount;

            gambling_result = jackpot_amount;

            cout << "Размер выигрыша: " << fixed << setprecision(2)
                << jackpot_amount << endl;
        }
    }
    else
    {
        cout << "Крупного игрового события в этом году не произошло." << endl;
    }

    cout << "------------------------------------" << endl;

    return gambling_result;
}


// Вывод начальной и текущей информации о человеке
void show_person(Person person)
{
    double total_salary;

    total_salary = person.main_salary + person.second_salary;

    cout << endl;
    cout << "------------------------------------" << endl;
    cout << "Информация о человеке" << endl;
    cout << "------------------------------------" << endl;

    cout << "Имя: " << person.name << endl;

    cout << "Возраст: " << person.age << endl;

    cout << fixed << setprecision(2);

    cout << "Основная зарплата: "
        << person.main_salary << endl;

    cout << "Вторая зарплата: "
        << person.second_salary << endl;

    cout << "Общий доход за месяц: "
        << total_salary << endl;

    cout << "Текущие накопления: "
        << person.savings << endl;

    cout << "Расходы на продукты: "
        << person.food_expenses << endl;

    cout << "Коммунальные расходы: "
        << person.utilities_expenses << endl;
    
    cout << "Ставка по накоплениям: "
        << person.savings_interest_rate << "% годовых" << endl;

    cout << "Ежегодное повышение зарплаты: "
        << person.salary_raise << "%" << endl;

    cout << "Инфляция продуктов: "
        << person.food_inflation << "%" << endl;

    cout << "Инфляция коммунальных услуг: "
        << person.utilities_inflation << "%" << endl;

    if (person.gambling_addiction == true)
    {
        cout << "Склонность к азартным играм: есть" << endl;
    }
    else
    {
        cout << "Склонность к азартным играм: нет" << endl;
    }

    cout << "------------------------------------" << endl;
}


// Годовой финансовый отчет
void show_year_report(
    Person person,
    int year,
    double yearly_income,
    double yearly_expenses,
    double yearly_interest,
    double gambling_result,
    double yearly_balance)
{
    cout << endl;

    cout << "====================================" << endl;
    cout << "         ФИНАНСОВЫЙ ОТЧЕТ" << endl;
    cout << "====================================" << endl;

    cout << "Человек: " << person.name << endl;

    cout << "Возраст: " << person.age << endl;

    cout << "Год моделирования: " << year << endl;

    cout << fixed << setprecision(2);

    cout << endl;

    cout << "Доход от работы за год: "
        << yearly_income << endl;

    cout << "Расходы за год: "
        << yearly_expenses << endl;

    cout << "Проценты по накоплениям за год: "
        << yearly_interest << endl;

    cout << "Результат азартных игр: "
        << gambling_result << endl;

    cout << "Общее изменение денег за год: "
        << yearly_balance << endl;

    cout << "Текущие накопления: "
        << person.savings << endl;

    cout << "------------------------------------" << endl;
}


// Проведение финансового моделирования
void run_simulation(Person people[], int people_count, int simulation_years)
{
    double yearly_income[2] = { 0, 0 };
    double yearly_expenses[2] = { 0, 0 };
    double yearly_interest[2] = { 0, 0 };
    double gambling_result[2] = { 0, 0 };
    double yearly_balance[2] = { 0, 0 };

    double monthly_income;
    double monthly_expenses;
    double monthly_balance;
    double monthly_interest;

    int total_months;

    total_months = simulation_years * 12;

    cout << endl;
    cout << "====================================" << endl;
    cout << "       НАЧАЛО МОДЕЛИРОВАНИЯ" << endl;
    cout << "====================================" << endl;

    cout << "Продолжительность: "
        << simulation_years << " лет." << endl;

    cout << "Количество месяцев: "
        << total_months << endl;

    // Основной цикл моделирования
    for (int year = 1; year <= simulation_years; year++)
    {
        // Обнуляем годовые показатели
        for (int i = 0; i < people_count; i++)
        {
            yearly_income[i] = 0;
            yearly_expenses[i] = 0;
            yearly_interest[i] = 0;
            gambling_result[i] = 0;
            yearly_balance[i] = 0;
        }

        // Каждый год состоит из 12 месяцев
        for (int month = 1; month <= 12; month++)
        {
            // Рассчитываем финансы каждого человека
            for (int i = 0; i < people_count; i++)
            {
                monthly_income =
                    calculate_monthly_income(people[i]);

                monthly_expenses =
                    calculate_monthly_expenses(people[i]);

                monthly_balance =
                    calculate_monthly_balance(people[i]);

                // Добавляем месячные показатели к годовому отчету
                yearly_income[i] =
                    yearly_income[i] + monthly_income;

                yearly_expenses[i] =
                    yearly_expenses[i] + monthly_expenses;

                // Сначала учитываем доходы и расходы месяца
                people[i].savings =
                    people[i].savings + monthly_balance;

                // Затем начисляем проценты на положительный остаток
                monthly_interest =
                    calculate_monthly_interest(people[i]);

                people[i].savings =
                    people[i].savings + monthly_interest;

                yearly_interest[i] =
                    yearly_interest[i] + monthly_interest;
            }
        }

        // После завершения года проверяем азартные события
        for (int i = 0; i < people_count; i++)
        {
            gambling_result[i] =
                process_gambling_event(people[i], year);

            // Рассчитываем общее изменение денег за год
            yearly_balance[i] = yearly_income[i]
                - yearly_expenses[i]
                + yearly_interest[i]
                + gambling_result[i];
        }

        // Выводим отчет после завершения года
        for (int i = 0; i < people_count; i++)
        {
            show_year_report(
                people[i],
                year,
                yearly_income[i],
                yearly_expenses[i],
                yearly_interest[i],
                gambling_result[i],
                yearly_balance[i]
            );
        }

        // Увеличиваем возраст каждого человека
        for (int i = 0; i < people_count; i++)
        {
            people[i].age = people[i].age + 1;
        }

        // Изменяем зарплату и расходы,
        // если впереди есть следующий год моделирования
        if (year < simulation_years)
        {
            for (int i = 0; i < people_count; i++)
            {
                apply_yearly_changes(people[i]);
            }
        }
    }

    cout << endl;
    cout << "====================================" << endl;
    cout << "       МОДЕЛИРОВАНИЕ ЗАВЕРШЕНО" << endl;
    cout << "====================================" << endl;

    // Выводим окончательное состояние людей
    for (int i = 0; i < people_count; i++)
    {
        show_person(people[i]);
    }
}


// Информация о программе
void show_about()
{
    cout << endl;
    cout << "====================================" << endl;
    cout << "             ALICE AND BOB" << endl;
    cout << "====================================" << endl;

    cout << "Программа предназначена для моделирования" << endl;
    cout << "жизни одного или двух человек." << endl;

    cout << endl;

    cout << "В процессе моделирования будут учитываться:" << endl;

    cout << "1. Зарплата с одной или двух работ." << endl;
    cout << "2. Расходы на продукты и коммунальные услуги." << endl;
    cout << "3. Индивидуальная инфляция." << endl;
    cout << "4. Накопления и банковские проценты." << endl;
    cout << "5. Случайные события, связанные с азартными играми." << endl;

    cout << endl;

    cout << "Цель программы - определить," << endl;
    cout << "насколько хорошее финансовое положение" << endl;
    cout << "сложится у человека за время его жизни." << endl;

    cout << "====================================" << endl;
}


// Начало моделирования
void start_simulation()
{
    Person people[2];

    int people_count;
    int simulation_years;

    cout << endl;
    cout << "====================================" << endl;
    cout << "          НОВОЕ МОДЕЛИРОВАНИЕ" << endl;
    cout << "====================================" << endl;

    people_count = read_int(
        "Сколько человек моделируем (1 или 2): ",
        1, 2
    );

    simulation_years = read_int(
        "Продолжительность моделирования в годах: ",
        10, 50
    );

    cout << endl;

    cout << "Продолжительность моделирования: "
        << simulation_years * 12
        << " месяцев." << endl;

    // Создаем людей
    for (int i = 0; i < people_count; i++)
    {
        people[i] = create_person(i + 1);
    }

    // Выводим информацию о созданных людях
    cout << endl;
    cout << "====================================" << endl;
    cout << "        НАЧАЛЬНЫЕ ДАННЫЕ" << endl;
    cout << "====================================" << endl;

    for (int i = 0; i < people_count; i++)
    {
        show_person(people[i]);
    }

    // Запускаем финансовое моделирование
    run_simulation(
        people,
        people_count,
        simulation_years
    );
}

// Главное меню программы
void show_main_menu()
{
    cout << endl;
    cout << "====================================" << endl;
    cout << "             ALICE AND BOB" << endl;
    cout << "====================================" << endl;

    cout << "1. Начать моделирование" << endl;
    cout << "2. О программе" << endl;
    cout << "0. Выход" << endl;

    cout << "====================================" << endl;
}


// Главная функция программы
int main()
{
    // Настройка кодировки консоли
    SetConsoleCP(CP_UTF8);

    SetConsoleOutputCP(CP_UTF8);

    // Инициализация генератора случайных чисел
    srand(static_cast<unsigned int>(time(0)));

    int choice;

    cout << "Добро пожаловать в программу!" << endl;

    while (true)
    {
        show_main_menu();

        choice = read_int(
            "Выберите пункт меню: ",
            0, 2
        );

        switch (choice)
        {
        case 1:
        {
            start_simulation();

            break;
        }

        case 2:
        {
            show_about();

            break;
        }

        case 0:
        {
            cout << endl;

            cout << "Работа программы завершена." << endl;

            return 0;
        }
        }
    }

    return 0;
}
