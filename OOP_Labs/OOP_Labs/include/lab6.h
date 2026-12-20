#ifndef LAB6_H
#define LAB6_H

#include <iostream>
#include <iomanip>
#include <string>

namespace lab6
{
    // Печать со спецификаторами вида %d, %s (тип определяется шаблоном), %% -> %
    inline void my_print(const char* fmt)
    {
        while (*fmt)
        {
            if (fmt[0] == '%' && fmt[1] == '%')
            {
                std::cout << '%';
                fmt += 2;
            }
            else
            {
                std::cout << *fmt++;
            }
        }
    }

    template <class T, class... Rest>
    void my_print(const char* fmt, const T& value, const Rest&... rest)
    {
        while (*fmt)
        {
            if (*fmt != '%')
            {
                std::cout << *fmt++;
                continue;
            }
            if (fmt[1] == '%')
            {
                std::cout << '%';
                fmt += 2;
                continue;
            }

            fmt++;
            if (*fmt) fmt++;

            std::cout << value;
            my_print(fmt, rest...);
            return;
        }
    }


    template <class T>
    struct TypeInfo;

    template <>
    struct TypeInfo<int>
    {
        static const char* name() { return "int"; }
        static const char* example() { return "1 3 5"; }
        static bool parse(const std::string& s, int& out);
    };

    template <>
    struct TypeInfo<double>
    {
        static const char* name() { return "double"; }
        static const char* example() { return "1.0 3.0 5.0"; }
        static bool parse(const std::string& s, double& out);
    };

    template <>
    struct TypeInfo<float>
    {
        static const char* name() { return "float"; }
        static const char* example() { return "1.0f 3.0f 5.0f"; }
        static bool parse(const std::string& s, float& out);
    };

    template <class T>
    class Array
    {
    private:
        T* data;
        int size;

    public:
        explicit Array(int n = 0);
        Array(const T* src, int n);
        Array(const Array& other);
        ~Array();

        Array& operator=(const Array& other);

        T& operator[](int i);
        const T& operator[](int i) const;
        int      getSize() const { return size; }

        bool input(std::istream& in = std::cin);
        void print(std::ostream& out = std::cout) const;

        int processRuns(int& desc, int& asc);
    };

    typedef Array<int>    IntArray;
    typedef Array<double> DoubleArray;
    typedef Array<float>  FloatArray;
}

#endif // LAB6_H
