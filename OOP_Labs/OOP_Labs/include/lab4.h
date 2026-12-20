#pragma once
#include <iostream>

namespace lab4
{
    enum month { jan = 1, feb, mar, apr, may, jun, jul, aug, sep, okt, nov, dek };

    // Базовый АБСТРАКТНЫЙ класс
    class Date {
    public:
        Date();
        Date(month mm, unsigned dd, unsigned yy);

        // Чисто виртуальная функция делает класс абстрактным!
        // У нее нет тела, наследники ОБЯЗАНЫ ее переопределить.
        virtual void Print() const = 0;

        virtual unsigned Valid();
        virtual unsigned SetDATE(unsigned dd, month mm, unsigned yy);

        virtual ~Date();

    protected:
        unsigned dd;
        month mm;
        unsigned yy;
    };


    class DateOnly : public Date {
    public:
        DateOnly();
        DateOnly(month mm, unsigned dd, unsigned yy);

        void Print() const override;
    };


    class DateTime : public Date {
    public:
        DateTime();
        DateTime(month mm, unsigned dd, unsigned yy, unsigned h, unsigned m, unsigned s);

        void Print() const override;
        unsigned SetTIME(unsigned h, unsigned m, unsigned s);

    protected:
        unsigned hours;
        unsigned minutes;
        unsigned seconds;
    };
}
