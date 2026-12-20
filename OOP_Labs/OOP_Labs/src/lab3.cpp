#include "lab3.h"

namespace lab3
{
    DynamicSequences::DynamicSequences(int sizeM, int sizeN)
    {
        m = sizeM;
        n = sizeN;
        // Выделение динамической памяти
        seqM = new char[m];
        seqN = new char[n];
    }

    DynamicSequences::~DynamicSequences()
    {
        delete[] seqM;
        delete[] seqN;
    }

    void DynamicSequences::InputData()
    {
        std::cout << "Введите " << m << " символов для последовательности M (через пробел):\n";
        for (int i = 0; i < m; ++i) {
            std::cin >> *(seqM + i);
        }

        std::cout << "Введите " << n << " символов для последовательности N (через пробел):\n";
        for (int i = 0; i < n; ++i) {
            std::cin >> *(seqN + i);
        }
    }

    void DynamicSequences::FindSubsequence()
    {
        int count = 0;

        std::cout << "\nИндексы всех вхождений: ";

        for (int i = 0; i <= m - n; ++i)
        {
            bool match = true;

            for (int j = 0; j < n; ++j)
            {
                if (*(seqM + i + j) != *(seqN + j))
                {
                    match = false;
                    break;
                }
            }

            if (match)
            {
                count++;
                std::cout << i << " ";
            }
        }

        std::cout << "\n";

        if (count > 0) {
            std::cout << "Всего вхождений: " << count << "\n";
        }
        else {
            std::cout << "Последовательность N не входит в M.\n";
        }
    }
}
