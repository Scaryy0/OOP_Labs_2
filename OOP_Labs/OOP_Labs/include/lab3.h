#pragma once
#include <iostream>

namespace lab3
{
    class DynamicSequences
    {
    public:
        DynamicSequences(int sizeM, int sizeN);
        ~DynamicSequences();

        // Объект владеет динамической памятью, поэтому копирование запрещено
        DynamicSequences(const DynamicSequences&) = delete;
        DynamicSequences& operator=(const DynamicSequences&) = delete;

        void InputData();
        void FindSubsequence();

    private:
        int m;
        int n;
        char* seqM;
        char* seqN;
    };
}
