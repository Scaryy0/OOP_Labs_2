#include "labs.h"
#include "lab7.h"
#include "common.h"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <limits>

using namespace std;

namespace lab7
{
    static void PrintVariant9(ostream& os, int i, char c1, float f1, char c2, float f2)
    {
        const int WIDTH = 9;
        const int PREC[3] = { 1, 0, 4 };

        ios::fmtflags oldFlags = os.flags();
        char oldFill = os.fill();
        streamsize oldPrec = os.precision();

        os.setf(ios::dec, ios::basefield);
        os.setf(ios::right, ios::adjustfield);
        os.setf(ios::fixed, ios::floatfield);
        os.fill('*');

        os << c2 << '\n';

        for (int k = 0; k < 3; ++k)
            os << setw(WIDTH) << setprecision(PREC[k]) << f1 << '\n';

        for (int k = 0; k < 3; ++k)
            os << setw(WIDTH) << setprecision(PREC[k]) << f2 << '\n';

        os << c1 << '\n';
        os << setw(WIDTH) << i << '\n';

        os.fill(oldFill);
        os.precision(oldPrec);
        os.flags(oldFlags);
    }

    void run()
    {
        common::clearScreen();
        cout << "=== Лабораторная работа №7: Потоковый ввод/вывод (вариант 9) ===\n\n";

        ofstream fout("lab7_out.txt");
        if (!fout)
        {
            cerr << "Ошибка: не удалось открыть файл lab7_out.txt\n";
            return;
        }

        DateLab7 d1(mar, 10, 2026);
        DateLab7 bad(feb, 30, 2026);

        cout << "d1 = " << d1 << '\n';
        d1.Print('*');
        cout << '\n';
        cout << "d1.Valid()  = " << d1.Valid() << '\n';
        cout << "bad = " << bad << ", bad.Valid() = " << bad.Valid() << '\n';

        cout << "d1.SetDATE(31, apr, 2026) = " << d1.SetDATE(31, apr, 2026)
            << "  (дата не изменена: " << d1 << ")\n";
        cout << "d1.SetDATE(1, jan, 2027)  = " << d1.SetDATE(1, jan, 2027)
            << "  (новая дата: " << d1 << ")\n";

        DateLab7 d2(jan, 1, 1);
        cout << "\nВведите дату в формате ДД.ММ.ГГГГ: ";
        if (cin >> d2)
        {
            cout << "Вы ввели: " << d2 << '\n';
        }
        else
        {
            cerr << "Ошибка ввода: неверный формат или несуществующая дата\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        fout << "d1 = " << d1 << '\n';
        fout << "d2 = " << d2 << '\n';

        cout << "Введите через пробел (int char float char float):\n";

        int i;
        char c1, c2;
        float f1, f2;

        cin >> i >> c1 >> f1 >> c2 >> f2;
        if (!cin)
        {
            cerr << "Ошибка ввода данных\n";
            common::discardLine();
            return;
        }

        cout << "\n Вывод на экран (c2 f1 f2 c1 i) \n";
        PrintVariant9(cout, i, c1, f1, c2, f2);

        fout << " Вывод в файл (c2 f1 f2 c1 i) \n";
        PrintVariant9(fout, i, c1, f1, c2, f2);

        fout.close();
        cout << "\nРезультат также записан в файл lab7_out.txt\n";
    }
}
