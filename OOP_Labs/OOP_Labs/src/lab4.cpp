#include "lab4.h"
using namespace std;

namespace lab4
{
    Date::Date() {
        dd = 1; mm = jan; yy = 1;
    }

    Date::Date(month mm, unsigned dd, unsigned yy) {
        this->mm = mm; this->dd = dd; this->yy = yy;
    }

    unsigned Date::Valid() {
        if ((int)mm < 1 || (int)mm > 12) return 0;

        unsigned daysInMonth = 31;
        if (mm == feb) {
            bool leap = (yy % 4 == 0 && yy % 100 != 0) || (yy % 400 == 0);
            daysInMonth = leap ? 29 : 28;
        }
        else if (mm == apr || mm == jun || mm == sep || mm == nov) {
            daysInMonth = 30;
        }

        if (dd < 1 || dd > daysInMonth) return 0;
        return 1;
    }

    unsigned Date::SetDATE(unsigned dd, month mm, unsigned yy) {
        unsigned old_dd = this->dd; month old_mm = this->mm; unsigned old_yy = this->yy;
        this->dd = dd; this->mm = mm; this->yy = yy;
        if (Valid() == 0) {
            this->dd = old_dd; this->mm = old_mm; this->yy = old_yy;
            return 0;
        }
        return 1;
    }

    Date::~Date() {}


    DateOnly::DateOnly() : Date() {}

    DateOnly::DateOnly(month mm, unsigned dd, unsigned yy) : Date(mm, dd, yy) {}

    void DateOnly::Print() const {
        cout << dd << "." << (int)mm << "." << yy;
    }


    DateTime::DateTime() : Date() {
        hours = 0; minutes = 0; seconds = 0;
    }

    DateTime::DateTime(month mm, unsigned dd, unsigned yy, unsigned h, unsigned m, unsigned s)
        : Date(mm, dd, yy) {
        hours = h; minutes = m; seconds = s;
    }

    void DateTime::Print() const {
        cout << dd << "." << (int)mm << "." << yy;
        cout << " Время: " << hours << ":" << minutes << ":" << seconds;
    }

    unsigned DateTime::SetTIME(unsigned h, unsigned m, unsigned s) {
        if (h > 23 || m > 59 || s > 59) {
            return 0;
        }
        hours = h; minutes = m; seconds = s;
        return 1;
    }
}
