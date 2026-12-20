#include "labs.h"
#include "lab2.h"
#include "common.h"
#include <iostream>

namespace lab2
{
    void run()
    {
        common::clearScreen();
        std::cout << "=== Лабораторная работа №2: Использование указателей в C++ ===\n\n";

        Software p1("Windows", "Microsoft", "10.0", 4500);
        Software p2("LibreOffice", "The Document Foundation", "7.6", 350);
        Software p3("GIMP", "GIMP Team", "2.10", 220);
        Software p4("Firefox", "Mozilla", "121.0", 180);

        const int N = 4;
        Software* products[N] = { &p1, &p2, &p3, &p4 };

        std::cout << " Исходный порядок \n";
        for (int i = 0; i < N; i++) {
            std::cout << "Продукт #" << i + 1 << ":\n";
            products[i]->Print();
        }

        // Вызов через указатель на SetName
        void (Software:: * setNamePtr)(const char*) = &Software::SetName;

        std::cout << "\n Изменение через указатель на SetName \n";
        (products[0]->*setNamePtr)("MS Windows");
        (products[1]->*setNamePtr)("LibreOffice Writer");
        (products[2]->*setNamePtr)("GIMP Final");
        (products[3]->*setNamePtr)("Firefox ESR");

        for (int i = 0; i < N; i++) {
            std::cout << "Продукт #" << i + 1 << ":\n";
            products[i]->Print();
        }

        // Вызов статических методов сортировки
        Software::SortByName(products, N);
        std::cout << "\n После сортировки по имени \n";
        for (int i = 0; i < N; i++) {
            std::cout << "Продукт #" << i + 1 << ":\n";
            products[i]->Print();
        }

        Software::SortBySize(products, N);
        std::cout << "\n После сортировки по размеру \n";
        for (int i = 0; i < N; i++) {
            std::cout << "Продукт #" << i + 1 << ":\n";
            products[i]->Print();
        }
    }
}
