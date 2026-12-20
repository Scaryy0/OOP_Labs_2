#pragma once
#include <iostream>
#include <cstring>
#include <cstdlib>

namespace lab2
{
    class Software
    {
    public:
        Software(const char* n, const char* v, const char* ver, unsigned sz);
        ~Software();

        // Объект владеет динамической памятью, поэтому копирование запрещено
        Software(const Software&) = delete;
        Software& operator=(const Software&) = delete;

        void SetName(const char* n);
        void SetVendor(const char* v);
        void SetVersion(const char* ver);
        void SetSize(unsigned sz);

        void Print() const;

        const char* GetName() const { return name; }
        unsigned    GetSize() const { return size; }

        // Сортировки как статические методы класса (работают с массивом указателей)
        static void SortByName(Software** arr, int n);
        static void SortBySize(Software** arr, int n);

    private:
        char* name;
        char* vendor;
        char* version;
        unsigned size;
    };
}
