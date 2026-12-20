#include "lab6.h"
#include <cstdlib>
#include <cerrno>
#include <climits>
#include <cctype>
#include <algorithm>
#include <functional>

using namespace std;

namespace lab6
{
    static bool isIntegerLiteral(const string& s)
    {
        size_t i = 0, n = s.size();
        if (i < n && (s[i] == '+' || s[i] == '-'))
            i++;
        size_t digits = 0;
        while (i < n && isdigit((unsigned char)s[i]))
        {
            i++;
            digits++;
        }
        return digits > 0 && i == n;
    }

    static bool isRealLiteral(const string& s)
    {
        size_t i = 0, n = s.size();
        if (i < n && (s[i] == '+' || s[i] == '-'))
            i++;

        size_t digitsBefore = 0, digitsAfter = 0;
        bool hasPoint = false, hasExp = false;

        while (i < n && isdigit((unsigned char)s[i]))
        {
            i++;
            digitsBefore++;
        }
        if (i < n && s[i] == '.')
        {
            hasPoint = true;
            i++;
            while (i < n && isdigit((unsigned char)s[i]))
            {
                i++;
                digitsAfter++;
            }
        }
        if (digitsBefore + digitsAfter == 0)
            return false;

        if (i < n && (s[i] == 'e' || s[i] == 'E'))
        {
            hasExp = true;
            i++;
            if (i < n && (s[i] == '+' || s[i] == '-'))
                i++;
            size_t expDigits = 0;
            while (i < n && isdigit((unsigned char)s[i]))
            {
                i++;
                expDigits++;
            }
            if (expDigits == 0)
                return false;
        }
        return i == n && (hasPoint || hasExp);
    }

    bool TypeInfo<int>::parse(const string& s, int& out)
    {
        if (!isIntegerLiteral(s))
            return false;

        errno = 0;
        char* end = 0;
        long v = strtol(s.c_str(), &end, 10);
        if (errno == ERANGE || *end != '\0' || v < INT_MIN || v > INT_MAX)
            return false;

        out = (int)v;
        return true;
    }

    bool TypeInfo<double>::parse(const string& s, double& out)
    {
        if (!isRealLiteral(s))
            return false;

        errno = 0;
        char* end = 0;
        double v = strtod(s.c_str(), &end);
        if (errno == ERANGE || *end != '\0')
            return false;

        out = v;
        return true;
    }

    bool TypeInfo<float>::parse(const string& s, float& out)
    {
        if (s.size() < 2)
            return false;

        char last = s[s.size() - 1];
        if (last != 'f' && last != 'F')
            return false;

        string body = s.substr(0, s.size() - 1);
        if (!isRealLiteral(body))
            return false;

        errno = 0;
        char* end = 0;
        float v = strtof(body.c_str(), &end);
        if (errno == ERANGE || *end != '\0')
            return false;

        out = v;
        return true;
    }


    template <class T>
    Array<T>::Array(int n)
    {
        size = (n > 0) ? n : 0;
        data = (size > 0) ? new T[size] : 0;
        for (int i = 0; i < size; i++)
            data[i] = T();
    }

    template <class T>
    Array<T>::Array(const T* src, int n)
    {
        size = (n > 0) ? n : 0;
        data = (size > 0) ? new T[size] : 0;
        for (int i = 0; i < size; i++)
            data[i] = src[i];
    }

    template <class T>
    Array<T>::Array(const Array& other)
    {
        size = other.size;
        data = (size > 0) ? new T[size] : 0;
        for (int i = 0; i < size; i++)
            data[i] = other.data[i];
    }

    template <class T>
    Array<T>::~Array()
    {
        delete[] data;
    }

    template <class T>
    Array<T>& Array<T>::operator=(const Array& other)
    {
        if (this != &other)
        {
            delete[] data;
            size = other.size;
            data = (size > 0) ? new T[size] : 0;
            for (int i = 0; i < size; i++)
                data[i] = other.data[i];
        }
        return *this;
    }


    template <class T>
    T& Array<T>::operator[](int i)
    {
        if (i < 0 || i >= size)
        {
            my_print("Ошибка: индекс %d вне диапазона [0, %d]\n", i, size - 1);
            exit(1);
        }
        return data[i];
    }

    template <class T>
    const T& Array<T>::operator[](int i) const
    {
        if (i < 0 || i >= size)
        {
            my_print("Ошибка: индекс %d вне диапазона [0, %d]\n", i, size - 1);
            exit(1);
        }
        return data[i];
    }


    template <class T>
    bool Array<T>::input(istream& in)
    {
        for (int i = 0; i < size; i++)
        {
            string token;
            if (!(in >> token))
            {
                my_print("Ошибка: введено элементов: %d, а нужно %d.\n", i, size);
                return false;
            }

            if (!TypeInfo<T>::parse(token, data[i]))
            {
                my_print("Ошибка: элемент №%d \"%s\" не соответствует типу %s. "
                    "Пример: %s\n",
                    i + 1, token, TypeInfo<T>::name(), TypeInfo<T>::example());
                return false;
            }
        }
        return true;
    }

    template <class T>
    void Array<T>::print(ostream& out) const
    {
        for (int i = 0; i < size; i++)
            out << data[i] << ' ';
        out << endl;
    }


    template <class T>
    int Array<T>::processRuns(int& desc, int& asc)
    {
        desc = 0;
        asc = 0;
        int runs = 0;
        int i = 0;

        while (i < size)
        {
            int j = i;
            while (j + 1 < size && data[j] < data[j + 1])
                j++;

            int len = j - i + 1;
            if (len >= 2)
            {
                runs++;

                bool positive = data[i] > 0;
                bool negative = data[j] < 0;
                bool even = (len % 2 == 0);

                if (even && positive)
                {
                    sort(data + i, data + j + 1, greater<T>());
                    desc++;
                }
                else if (!even && negative)
                {
                    sort(data + i, data + j + 1, less<T>());
                    asc++;
                }
            }

            i = j + 1;
        }
        return runs;
    }


    template class Array<int>;
    template class Array<double>;
    template class Array<float>;
}
