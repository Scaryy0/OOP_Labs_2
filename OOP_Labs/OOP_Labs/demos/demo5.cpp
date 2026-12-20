#include "labs.h"
#include "lab5.h"
#include "common.h"
#include <iostream>
using namespace std;

namespace lab5
{
    void run()
    {
        common::clearScreen();
        cout << "=== Лабораторная работа №5: Перегрузка операторов и функций ===\n\n";

        DateLab5 d1((month)9, 15, 2004);
        DateLab5 d2((month)7, 10, 1981);
        DateLab5 d3((month)9, 15, 2004);

        cout << "Перегрузка функции Print\n";
        cout << "d1.Print('.'): "; d1.Print('.');
        cout << "d1.Print()   : "; d1.Print();
        cout << "d2.Print('/'): "; d2.Print('/');
        cout << "d2.Print()   : "; d2.Print();

        cout << "\nМетод 13: SetDATE\n";
        DateLab5 t((month)1, 1, 2024);
        cout << "t = "; t.Print('.');
        if (t.SetDATE(29, (month)2, 2024)) {
            cout << "t после SetDATE(29.02.2024): "; t.Print('.');
        }
        else cout << "Ошибка установки\n";

        if (t.SetDATE(31, (month)2, 2024)) {
            cout << "t после SetDATE(31.02.2024): "; t.Print('.');
        }
        else cout << "Установка 31.02.2024 отклонена\n";

        cout << "\nПерегрузка операторов == и <\n";
        cout << "d1 == d2 : " << (d1 == d2) << "\n";
        cout << "d1 == d3 : " << (d1 == d3) << "\n";
        cout << "d1 <  d2 : " << (d1 < d2) << "\n";
        cout << "d2 <  d1 : " << (d2 < d1) << "\n";
    }
}
