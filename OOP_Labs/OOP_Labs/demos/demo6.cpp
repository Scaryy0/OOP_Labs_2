#include "labs.h"
#include "lab6.h"
#include "common.h"
#include <iostream>

using namespace std;

namespace lab6
{
    template <class T>
    static bool runForType(int n)
    {
        Array<T> arr(n);
        my_print("число = %d\n", 10);
        my_print("Введите %d элементов типа %s через пробел (например: %s): ",
            n, TypeInfo<T>::name(), TypeInfo<T>::example());

        if (!arr.input())
            return false;

        my_print("\nИсходный массив:\n");
        arr.print();

        int desc, asc;
        arr.processRuns(desc, asc);
        my_print("Результат:\n");
        arr.print();
        return true;
    }

    void run()
    {
        common::clearScreen();
        my_print("=== Лабораторная работа №6: Шаблоны классов и функций ===\n\n");

        my_print("Тип элементов (1 - int, 2 - double, 3 - float): ");
        int type;
        if (!(cin >> type) || type < 1 || type > 3)
        {
            my_print("Ошибка: нужно ввести 1, 2 или 3.\n");
            common::discardLine();
            return;
        }

        my_print(" N: ");
        int n;
        if (!(cin >> n) || n <= 0)
        {
            my_print("Ошибка: N должно быть целым положительным числом.\n");
            common::discardLine();
            return;
        }

        bool ok;
        if (type == 1)
            ok = runForType<int>(n);
        else if (type == 2)
            ok = runForType<double>(n);
        else
            ok = runForType<float>(n);

        if (!ok)
            common::discardLine();
    }
}
