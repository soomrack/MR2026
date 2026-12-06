// Alice.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
#define NOMINMAX

#include <iostream>
#include <string>
#include <limits>
#include <iomanip>
#include <windows.h>
using namespace std;


// Структура для хранения информации о человеке
struct Person
{
    string name;
    int age;

    double main_salary;
    double second_salary;

    double savings;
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
    cout << "Информация о работе" << endl;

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
    cout << "Информация о накоплениях" << endl;

    person.savings = read_double(
        "Сколько денег имеется на счету: ",
        0, 100000000
    );

    return person;
}


// Вывод информации о человеке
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

    cout << "Начальные накопления: "
        << person.savings << endl;

    cout << "------------------------------------" << endl;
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

    cout << "1. Доходы человека." << endl;
    cout << "2. Ежемесячные расходы." << endl;
    cout << "3. Инфляция." << endl;
    cout << "4. Накопления." << endl;
    cout << "5. Ипотека." << endl;
    cout << "6. Несколько кредитов." << endl;
    cout << "7. Автомобиль." << endl;
    cout << "8. Домашние животные." << endl;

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
    int simulation_months;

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

    simulation_months = simulation_years * 12;

    cout << endl;
    cout << "Продолжительность моделирования: "
        << simulation_months << " месяцев." << endl;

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

    cout << endl;
    cout << "Начальные данные успешно сохранены!" << endl;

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
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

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
