#pragma once

#ifdef _WIN32
    #include <windows.h>
    #include <conio.h>
#else
    #include <termios.h>
    #include <unistd.h>
    #include <sys/ioctl.h>
    #include <fcntl.h>
#endif

#include <iostream>
#include <cstdlib>

class GameEngine {
private:
    static int OFFSET_X;
    static int OFFSET_Y;
    static int terminalWidth;
    static int terminalHeight;

#ifdef __unix__
    static struct termios oldTermios, newTermios;
#endif

    static void detectTerminalSize();

public:
    static void gotoxy(int x, int y);
    static void setColor(int color);
    static void hideCursor();
    static int getOffsetX();
    static int getOffsetY();
    static void clearScreen();
    static void initializeConsole();
    static void restoreConsole();
    static int kbhit();
    static int getch();
    static int getTerminalWidth();
    static int getTerminalHeight();
    static void calculateOffsets();
};