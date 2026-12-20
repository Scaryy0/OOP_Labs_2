#include "labs.h"
#include "lab3.h"
#include "common.h"
#include <iostream>

namespace lab3
{
    void run()
    {
        common::clearScreen();
        std::cout << "=== Лабораторная работа №3: Динамическое создание объектов (new и delete) ===\n\n";

        int m, n;

        if (!common::readValue("Введите размер M (большая последовательность): ", m) ||
            !common::readValue("Введите размер N (маленькая последовательность, N <= M): ", n)) {
            std::cout << "Ошибка: размеры должны быть целыми числами!\n";
            return;
        }

        if (m <= 0 || n <= 0) {
            std::cout << "Ошибка: размеры должны быть положительными!\n";
            return;
        }

        if (n > m) {
            std::cout << "Ошибка: размер N не может быть больше M!\n";
            return;
        }

        DynamicSequences* seqObj = new DynamicSequences(m, n);

        seqObj->InputData();

        seqObj->FindSubsequence();

        delete seqObj;
    }
}
