#include "lab7.h"
#include <iomanip>

using namespace std;

namespace lab7
{
    namespace
    {
        bool IsLeap(unsigned y)
        {
            return (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
        }

        unsigned DaysInMonth(unsigned m, unsigned y)
        {
            static const unsigned days[12] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
            return (m == 2 && IsLeap(y)) ? 29 : days[m - 1];
        }

        void PutDate(ostream& os, unsigned d, unsigned m, unsigned y, char sep)
        {
            ios::fmtflags oldFlags = os.flags();
            char oldFill = os.fill('0');

            os.setf(ios::dec, ios::basefield);
            os.setf(ios::right, ios::adjustfield);

            os << setw(2) << d << sep << setw(2) << m << sep << setw(4) << y;

            os.fill(oldFill);
            os.flags(oldFlags);
        }

        bool IsSeparator(char c)
        {
            return c == '.' || c == '/' || c == '-';
        }
    }


    DateLab7::DateLab7(month m, unsigned d, unsigned y) : dd(d), mm(m), yy(y)
    {
    }

    void DateLab7::Print(char smb)
    {
        PutDate(cout, dd, mm, yy, smb);
    }

    unsigned DateLab7::Valid()
    {
        int m = mm;
        if (yy < 1)
            return 0;
        if (m < jan || m > dek)
            return 0;
        if (dd < 1 || dd > DaysInMonth(m, yy))
            return 0;
        return 1;
    }

    unsigned DateLab7::SetDATE(unsigned d, month m, unsigned y)
    {
        DateLab7 old = *this;
        dd = d;
        mm = m;
        yy = y;
        if (Valid())
            return 1;
        *this = old;
        return 0;
    }


    ostream& operator<<(ostream& os, const DateLab7& date)
    {
        PutDate(os, date.dd, date.mm, date.yy, '.');
        return os;
    }


    istream& operator>>(istream& is, DateLab7& date)
    {
        unsigned d, m, y;
        char s1, s2;

        ios::fmtflags oldFlags = is.flags();
        is.setf(ios::dec, ios::basefield);

        if (is >> d >> s1 >> m >> s2 >> y)
        {
            if (!IsSeparator(s1) || !IsSeparator(s2) || m < jan || m > dek
                || !date.SetDATE(d, static_cast<month>(m), y))
            {
                is.setstate(ios::failbit);
            }
        }

        is.flags(oldFlags);
        return is;
    }
}
