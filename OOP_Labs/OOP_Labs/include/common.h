#pragma once
// Общие вспомогательные функции для консоли (одинаковые для всех лабораторных).
#include <iostream>
#include <limits>

namespace common
{
    // Включает вывод/ввод в UTF-8 (чтобы русский текст отображался корректно).
    void setupConsole();

    // Очищает экран консоли.
    void clearScreen();

    // Читает одну клавишу без ожидания Enter. Enter возвращается как 13.
    int getKey();

    // Ждёт нажатия любой клавиши.
    void waitForKey(const char* message = "Нажмите любую клавишу для продолжения...");

    // Сбрасывает флаги ошибок cin и пропускает остаток текущей строки.
    void discardLine();

    // Выводит приглашение и читает значение. При ошибке ввода возвращает false.
    template <class T>
    bool readValue(const char* prompt, T& out)
    {
        std::cout << prompt;
        if (std::cin >> out)
            return true;
        discardLine();
        return false;
    }
}
