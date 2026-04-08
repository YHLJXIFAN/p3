#include "Input.h"
#include <windows.h>
#include <conio.h>

void Input::init() {
    HANDLE h = GetStdHandle(STD_INPUT_HANDLE);
    DWORD mode;
    GetConsoleMode(h, &mode);
    mode &= ~(ENABLE_ECHO_INPUT | ENABLE_LINE_INPUT);
    SetConsoleMode(h, mode);
}

int Input::getDir() {
    if (!_kbhit()) return -1;
    int c = _getch();
    if (c == 0xE0 || c == 0) {
        c = _getch();
        switch (c) {
            case 72: return 0; // up
            case 77: return 1; // right
            case 80: return 2; // down
            case 75: return 3; // left
        }
        return -1; // 忽略其他扩展键
    }
    if (c == 27) exit(0);
    return c; // 返回字符码
}