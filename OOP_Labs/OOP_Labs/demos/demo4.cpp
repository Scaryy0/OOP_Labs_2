#include "labs.h"
#include "lab4.h"
#include "common.h"
#include <iostream>

namespace lab4
{
    void run()
    {
        common::clearScreen();
        std::cout << "=== Лабораторная работа №4: Наследование. Виртуальные функции ===\n" << std::endl;

        std::cout << "=== 1. Создание объектов ===" << std::endl;

        DateOnly dateOnly(mar, 15, 2026);
        DateTime dateTime(okt, 25, 2026, 14, 30, 0);

        std::cout << "Базовая дата: " << std::endl;
        dateOnly.Print();
        std::cout << std::endl;

        std::cout << "\nДата со временем: " << std::endl;
        dateTime.Print();
        std::cout << std::endl;


        std::cout << "\n=== 2. Демонстрация полиморфизма ===" << std::endl;

        Date* ptr = nullptr;

        ptr = &dateOnly;
        std::cout << "Указатель на DateOnly -> ";
        ptr->Print();
        std::cout << std::endl;

        ptr = &dateTime;
        std::cout << "Указатель на DateTime -> ";
        ptr->Print();
        std::cout << std::endl;


        std::cout << "\n=== 3. Использование dynamic_cast ===" << std::endl;

        DateTime* dtPtr = dynamic_cast<DateTime*>(ptr);

        if (dtPtr) {
            std::cout << "dynamic_cast успешен! Объект является DateTime." << std::endl;
            std::cout << "Изменяем время через приведенный указатель..." << std::endl;
            dtPtr->SetTIME(23, 59, 59);
            dtPtr->Print();
            std::cout << std::endl;
        }
        else {
            std::cout << "dynamic_cast вернул nullptr. Объект не является DateTime." << std::endl;
        }

        ptr = &dateOnly;
        dtPtr = dynamic_cast<DateTime*>(ptr);

        if (dtPtr == nullptr) {
            std::cout << "\nПопытка приведения DateOnly к DateTime: dynamic_cast вернул nullptr." << std::endl;
        }
    }
}
