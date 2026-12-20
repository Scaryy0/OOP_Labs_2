#include "lab5.h"

namespace lab5
{
    DateLab5::DateLab5() : dd(1), mm(jan), yy(1), format('.') {}

    DateLab5::DateLab5(month mm, unsigned dd, unsigned yy) {
        this->mm = mm;
        this->dd = dd;
        this->yy = yy;
        this->format = '.';

        if (!Valid()) {
            this->dd = 1; this->mm = jan; this->yy = 1;
        }
    }

    void DateLab5::Print(char smb) {
        std::cout << dd << smb << (int)mm << smb << yy << std::endl;
    }

    void DateLab5::Print() {
        std::cout << dd << '.' << (int)mm << '.' << yy << std::endl;
    }

    unsigned DateLab5::daysInMonth(month m, unsigned y) {
        switch (m) {
        case feb: {
            bool leap = (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
            return leap ? 29 : 28;
        }
        case apr: case jun: case sep: case nov: return 30;
        default: return 31;
        }
    }

    unsigned DateLab5::Valid() {
        if ((int)mm < 1 || (int)mm > 12) return 0;
        if (dd < 1 || dd > daysInMonth(mm, yy)) return 0;
        if (yy == 0) return 0;
        return 1;
    }

    unsigned DateLab5::SetDATE(unsigned dd, month mm, unsigned yy) {
        unsigned old_dd = this->dd;
        month old_mm = this->mm;
        unsigned old_yy = this->yy;

        this->dd = dd; this->mm = mm; this->yy = yy;

        if (!Valid()) {
            this->dd = old_dd; this->mm = old_mm; this->yy = old_yy;
            return 0;
        }
        return 1;
    }

    bool DateLab5::operator==(const DateLab5& other) const {
        return dd == other.dd && mm == other.mm && yy == other.yy;
    }

    bool DateLab5::operator<(const DateLab5& other) const {
        if (yy != other.yy) return yy < other.yy;
        if (mm != other.mm) return (int)mm < (int)other.mm;
        return dd < other.dd;
    }
}
