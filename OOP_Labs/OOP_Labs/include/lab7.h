#ifndef LAB7_H
#define LAB7_H

#include <iostream>

namespace lab7
{
    enum month { jan = 1, feb, mar, apr, may, jun, jul, aug, sep, okt, nov, dek };

    class DateLab7
    {
    public:
        DateLab7(month mm, unsigned dd, unsigned yy);
        void Print(char smb);
        unsigned Valid();
        unsigned SetDATE(unsigned d, month m, unsigned y);

        friend std::ostream& operator<<(std::ostream& os, const DateLab7& date);
        friend std::istream& operator>>(std::istream& is, DateLab7& date);

    private:
        unsigned dd;
        month mm;
        unsigned yy;
    };

    std::ostream& operator<<(std::ostream& os, const DateLab7& date);
    std::istream& operator>>(std::istream& is, DateLab7& date);
}

#endif // LAB7_H
