#ifndef _CRT_SECURE_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS
#endif
#include "lab2.h"
#include <utility>

namespace lab2
{
    Software::Software(const char* n, const char* v, const char* ver, unsigned sz)
    {
        name = (char*)calloc(strlen(n) + 1, sizeof(char));       strcpy(name, n);
        vendor = (char*)calloc(strlen(v) + 1, sizeof(char));     strcpy(vendor, v);
        version = (char*)calloc(strlen(ver) + 1, sizeof(char));  strcpy(version, ver);
        size = sz;
    }

    Software::~Software()
    {
        free(name);
        free(vendor);
        free(version);
    }

    void Software::SetName(const char* n) {
        free(name);
        name = (char*)calloc(strlen(n) + 1, sizeof(char)); strcpy(name, n);
    }

    void Software::SetVendor(const char* v) {
        free(vendor);
        vendor = (char*)calloc(strlen(v) + 1, sizeof(char)); strcpy(vendor, v);
    }

    void Software::SetVersion(const char* ver) {
        free(version);
        version = (char*)calloc(strlen(ver) + 1, sizeof(char)); strcpy(version, ver);
    }

    void Software::SetSize(unsigned sz) { size = sz; }

    void Software::Print() const {
        std::cout << "  Название:      " << name << "\n";
        std::cout << "  Производитель: " << vendor << "\n";
        std::cout << "  Версия:        " << version << "\n";
        std::cout << "  Размер:        " << size << " МБ\n";
    }


    void Software::SortByName(Software** arr, int n) {
        for (int i = 0; i < n - 1; i++) {
            for (int j = 0; j < n - 1 - i; j++) {
                if (std::strcmp(arr[j]->GetName(), arr[j + 1]->GetName()) > 0) {
                    std::swap(arr[j], arr[j + 1]);
                }
            }
        }
    }

    void Software::SortBySize(Software** arr, int n) {
        for (int i = 0; i < n - 1; i++) {
            for (int j = 0; j < n - 1 - i; j++) {
                if (arr[j]->GetSize() > arr[j + 1]->GetSize()) {
                    std::swap(arr[j], arr[j + 1]);
                }
            }
        }
    }
}
