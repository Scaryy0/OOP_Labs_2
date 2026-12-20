#pragma once
#include <iostream>

namespace lab1
{
    enum month { jan = 1, feb, mar, apr, may, jun, jul, aug, sep, okt, nov, dek };

    class CDate {
    public:
        CDate();                                              // 12. Инициализация 01.01.0001
        CDate(month mm, unsigned dd, unsigned yy);            // 2.  Инициализация ММ.ДД.ГГ
        void Print(char smb);                                 // 3.  Вывод ДД*ММ*ГГ
        unsigned Valid();                                     // 11. Проверка ММ.ДД.ГГ
        unsigned SetDATE(unsigned dd, month mm, unsigned yy); // 13. Изменить дату
        ~CDate();                                             // Деструктор

    private:
        unsigned dd;    // день
        month mm;       // месяц
        unsigned yy;    // год
        char format;    // символ-разделитель
    };
}
