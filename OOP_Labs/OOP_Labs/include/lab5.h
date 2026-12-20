#pragma once
#include <iostream>

namespace lab5
{
    enum month { jan = 1, feb, mar, apr, may, jun, jul, aug, sep, okt, nov, dek };

    class DateLab5 {
    public:
        DateLab5();
        DateLab5(month mm, unsigned dd, unsigned yy);

        void Print(char smb);
        void Print();

        unsigned Valid();
        unsigned SetDATE(unsigned dd, month mm, unsigned yy);

        bool operator==(const DateLab5& other) const;
        bool operator< (const DateLab5& other) const;

    private:
        unsigned dd;
        month mm;
        unsigned yy;
        char format;

        static unsigned daysInMonth(month m, unsigned y);
    };
}
