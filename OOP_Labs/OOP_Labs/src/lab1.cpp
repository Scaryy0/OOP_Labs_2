#include "lab1.h"
#include <iostream>
using namespace std;

namespace lab1
{
    // 12. Конструктор по умолчанию: 01.01.0001
    CDate::CDate() {
        dd = 1;
        mm = jan;
        yy = 1;
        format = '.';
    }

    // 2. Конструктор с параметрами: ММ.ДД.ГГ
    CDate::CDate(month mm, unsigned dd, unsigned yy) {
        this->mm = mm;
        this->dd = dd;
        this->yy = yy;
        this->format = '.';
    }

    // 3. Вывод даты в формате ДД*ММ*ГГ
    void CDate::Print(char smb) {
        cout << dd << smb << (int)mm << smb << yy << endl;
    }

    // 11. Проверка значений ММ.ДД.ГГ (1 - корректно, 0 - ошибка)
    // Учитывает високосный год для февраля
    unsigned CDate::Valid() {
        // Проверка месяца
        if ((int)mm < 1 || (int)mm > 12) {
            return 0;
        }

        // Определяем количество дней в месяце
        unsigned daysInMonth = 31;
        if (mm == feb) {
            // Проверка на високосный год
            bool leap = (yy % 4 == 0 && yy % 100 != 0) || (yy % 400 == 0);
            daysInMonth = leap ? 29 : 28;
        }
        else if (mm == apr || mm == jun || mm == sep || mm == nov) {
            daysInMonth = 30;
        }

        // Проверка дня
        if (dd < 1 || dd > daysInMonth) {
            return 0;
        }

        return 1;
    }

    // 13. Изменить дату (формат ДД.ММ.ГГ)
    unsigned CDate::SetDATE(unsigned dd, month mm, unsigned yy) {
        // Сохраняем старые значения на случай отката
        unsigned old_dd = this->dd;
        month old_mm = this->mm;
        unsigned old_yy = this->yy;

        // Пробуем установить новые значения
        this->dd = dd;
        this->mm = mm;
        this->yy = yy;

        if (Valid() == 0) {
            this->dd = old_dd;
            this->mm = old_mm;
            this->yy = old_yy;
            return 0;
        }

        return 1;
    }

    // Деструктор
    CDate::~CDate() {
    }
}
