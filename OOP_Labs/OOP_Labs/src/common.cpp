#include "common.h"

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <conio.h>
#include <cstdlib>
#endif

namespace common
{
    void setupConsole()
    {
#ifdef _WIN32
        SetConsoleCP(CP_UTF8);
        SetConsoleOutputCP(CP_UTF8);
#endif
    }

    void clearScreen()
    {
#ifdef _WIN32
        std::system("cls");
#else
        std::cout << "\x1b[2J\x1b[H" << std::flush;
#endif
    }

    int getKey()
    {
#ifdef _WIN32
        return _getch();
#else
        int c = std::cin.get();
        return (c == '\n') ? 13 : c;
#endif
    }

    void waitForKey(const char* message)
    {
        std::cout << message << std::flush;
        getKey();
        std::cout << std::endl;
    }

    void discardLine()
    {
        std::cin.clear();
        std::cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
    }
}
