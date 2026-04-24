#include <iostream>
#include <clocale>
#ifdef _WIN32
#include <windows.h>
void enableANSI() {
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    if (GetConsoleMode(hOut, &mode)) {
        mode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
        SetConsoleMode(hOut, mode);
    }
}
#endif
#include "Game.hpp"

int main() {

    std::setlocale(LC_ALL, "");
    #ifdef _WIN32
    enableANSI();
    #endif
    bs::Game game(20);
    game.run();
    return 0;
}
