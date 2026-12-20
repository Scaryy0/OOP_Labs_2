

#include "labs.h"
#include "common.h"

#include <iostream>
#include <string>

using namespace std;

namespace
{
    struct Lab
    {
        const char* title;
        void (*run)();
    };

    const Lab LABS[] = {
        { "Классы, конструкторы, деструкторы",                   lab1::run },
        { "Использование указателей в C++",                      lab2::run },
        { "Динамическое создание экземпляров классов (new/delete)", lab3::run },
        { "Наследование. Виртуальные функции",                   lab4::run },
        { "Перегрузка операторов. Перегрузка функций",           lab5::run },
        { "Шаблоны классов и функций",                           lab6::run },
        { "Потоковый ввод/вывод ",                    lab7::run },
    };

    const int LAB_COUNT = (int)(sizeof(LABS) / sizeof(LABS[0]));

    void printMenu()
    {

        for (int i = 0; i < LAB_COUNT; ++i)
            cout << "  " << (i + 1) << " - Лабораторная №" << (i + 1) << ": " << LABS[i].title << "\n";
        cout << "  0 - Выход\n";
 
    }


    int readChoice()
    {
        cout << "Выберите лабораторную работу (0-" << LAB_COUNT << "): " << flush;

        string line;
        for (;;)
        {
            if (!getline(cin, line))
                return 0;                      

         
            size_t b = line.find_first_not_of(" \t\r\n");
            if (b == string::npos)
                continue;                     
            size_t e = line.find_last_not_of(" \t\r\n");
            line = line.substr(b, e - b + 1);

            if (line.size() == 1 && line[0] >= '0' && line[0] <= '0' + LAB_COUNT)
                return line[0] - '0';

            cout << "Неверный выбор! Введите число от 0 до " << LAB_COUNT << ": " << flush;
        }
    }
}

int main()
{
    common::setupConsole();

    for (;;)
    {
        common::clearScreen();
        printMenu();

        int choice = readChoice();
        if (choice == 0)
            break;

        LABS[choice - 1].run();

        cin.clear();    // на случай, если лабораторная завершилась с ошибкой ввода
        common::waitForKey("Лабораторная завершена. Нажмите любую клавишу для возврата в меню...");
    }

    cout << "До свидания!" << endl;
    return 0;
}
