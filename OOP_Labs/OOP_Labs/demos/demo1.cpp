#include "labs.h"
#include "lab1.h"
#include "common.h"
#include <iostream>
using namespace std;

namespace lab1
{
    void run()
    {
        common::clearScreen();

        char ch;
        int dd, mm, yy;
        char smb;

        cout << "=== Лабораторная работа №1: Классы, конструкторы, деструкторы ===" << endl;
        cout << "Данная программа предназначена для проведения операций над датами." << endl;
        cout << "Для выбора действия используйте следующие клавиши:" << endl;
        cout << "  Инициализация (ММ.ДД.ГГ): '1';" << endl;
        cout << "  Вывод с разделителем: '2';" << endl;
        cout << "  Проверка корректности: '3';" << endl;
        cout << "  Изменить дату: '4';" << endl;
        cout << "  Для выхода в меню нажмите Enter." << endl;
        cout << endl;

        CDate d1;

        do {
            do {
                cout << "Выберите действие: ";
                ch = (char)common::getKey();
                if (ch != 13) cout << ch;
                cout << endl;
            } while ((ch != '1') && (ch != '2') && (ch != '3') && (ch != '4') && (ch != 13));

            switch (ch) {
            case '1': {
                if (!common::readValue("Введите месяц (1-12): ", mm) ||
                    !common::readValue("Введите день (1-31): ", dd) ||
                    !common::readValue("Введите год: ", yy)) {
                    cout << "Ошибка: нужно вводить целые числа!" << endl;
                    break;
                }
                d1 = CDate((month)mm, (unsigned)dd, (unsigned)yy);
                cout << "Дата установлена: ";
                d1.Print('.');
            } break;

            case '2': {
                if (!common::readValue("Введите символ-разделитель: ", smb)) {
                    cout << "Ошибка ввода!" << endl;
                    break;
                }
                d1.Print(smb);
            } break;

            case '3': {
                if (d1.Valid()) {
                    cout << "Дата корректна." << endl;
                }
                else {
                    cout << "Дата НЕКОРРЕКТНА!" << endl;
                }
            } break;

            case '4': {
                if (!common::readValue("Введите новый день: ", dd) ||
                    !common::readValue("Введите новый месяц (1-12): ", mm) ||
                    !common::readValue("Введите новый год: ", yy)) {
                    cout << "Ошибка: нужно вводить целые числа!" << endl;
                    break;
                }
                if (d1.SetDATE((unsigned)dd, (month)mm, (unsigned)yy)) {
                    cout << "Дата успешно изменена: ";
                    d1.Print('.');
                }
                else {
                    cout << "Ошибка: некорректная дата! Изменения отменены." << endl;
                }
            } break;

            case 13: {
                cout << "Возврат в главное меню." << endl;
            } break;

            default:
                cout << "Введено неверное значение!" << endl;
            }
        } while (ch != 13);
    }
}
