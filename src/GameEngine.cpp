#include "GameEngine.hpp"

int GameEngine::OFFSET_X = 20;
int GameEngine::OFFSET_Y = 5;
int GameEngine::terminalWidth = 80;
int GameEngine::terminalHeight = 24;

#ifdef __unix__
struct termios GameEngine::oldTermios, GameEngine::newTermios;
#endif

void GameEngine::detectTerminalSize()
{
#ifdef _WIN32
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    HANDLE hStdout = GetStdHandle(STD_OUTPUT_HANDLE);
    if (GetConsoleScreenBufferInfo(hStdout, &csbi))
    {
        terminalWidth = csbi.srWindow.Right - csbi.srWindow.Left + 1;
        terminalHeight = csbi.srWindow.Bottom - csbi.srWindow.Top + 1;
    }
    else
    {
        terminalWidth = 80;
        terminalHeight = 24;
    }
#else
    struct winsize w;
    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &w) == 0)
    {
        terminalWidth = w.ws_col;
        terminalHeight = w.ws_row;
    }
    else
    {
        terminalWidth = 80;
        terminalHeight = 24;
    }
#endif
}

void GameEngine::calculateOffsets()
{
    detectTerminalSize();

    OFFSET_X = (terminalWidth - 33) / 2;
    if (OFFSET_X < 0)
        OFFSET_X = 0;

    OFFSET_Y = (terminalHeight - 17) / 2;
    if (OFFSET_Y < 3)
        OFFSET_Y = 3;
}

void GameEngine::gotoxy(int x, int y)
{
#ifdef _WIN32
    COORD coord;
    coord.X = x;
    coord.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
#else
    if (x >= 0 && y >= 0 && x < terminalWidth && y < terminalHeight)
    {
        std::cout << "\033[" << y + 1 << ";" << x + 1 << "H";
        std::cout.flush();
    }
#endif
}

void GameEngine::setColor(int color)
{
#ifdef _WIN32
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
#else
    int ansiColor = 0;
    switch (color)
    {
    case 12:
        ansiColor = 31;
        break;
    case 10:
        ansiColor = 32;
        break;
    case 14:
        ansiColor = 33;
        break;
    case 13:
        ansiColor = 35;
        break;
    case 11:
        ansiColor = 36;
        break;
    case 15:
        ansiColor = 37;
        break;
    case 8:
        ansiColor = 90;
        break;
    case 7:
        ansiColor = 0;
        break;
    default:
        ansiColor = 0;
        break;
    }

#ifdef _WIN32
    if (color & BACKGROUND_RED)
    {
        std::cout << "\033[41m";
    }
    else if (color & BACKGROUND_GREEN)
    {
        std::cout << "\033[42m";
    }
    else if (color & BACKGROUND_BLUE)
    {
        std::cout << "\033[44m";
    }
    else if (color & (BACKGROUND_RED | BACKGROUND_GREEN | BACKGROUND_BLUE | BACKGROUND_INTENSITY))
    {
        std::cout << "\033[47m";
    }
    else
#endif
        if (ansiColor > 0)
    {
        std::cout << "\033[" << ansiColor << "m";
    }
    else
    {
        std::cout << "\033[0m";
    }
#endif
}

void GameEngine::hideCursor()
{
#ifdef _WIN32
    HANDLE consoleHandle = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO info;
    info.dwSize = 100;
    info.bVisible = FALSE;
    SetConsoleCursorInfo(consoleHandle, &info);
#else
    std::cout << "\033[?25l";
    std::cout.flush();
#endif
}

void GameEngine::clearScreen()
{
#ifdef _WIN32
std::cout << "\033[2J\033[H";
#else
std::cout << "\033[2J\033[H";
#endif
}

void GameEngine::initializeConsole()
{
#ifdef __unix__
    tcgetattr(STDIN_FILENO, &oldTermios);
    newTermios = oldTermios;
    newTermios.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newTermios);
#endif
    calculateOffsets();
}

void GameEngine::restoreConsole()
{
#ifdef __unix__
    tcsetattr(STDIN_FILENO, TCSANOW, &oldTermios);
    std::cout << "\033[?25h";
    std::cout << "\033[0m";
    std::cout.flush();
#endif
}

int GameEngine::kbhit()
{
#ifdef _WIN32
    return _kbhit();
#else
    int bytesWaiting;
    ioctl(STDIN_FILENO, FIONREAD, &bytesWaiting);
    return bytesWaiting > 0;
#endif
}

int GameEngine::getch()
{
#ifdef _WIN32
    return _getch();
#else
    char ch = 0;
    if (read(STDIN_FILENO, &ch, 1) != 1)
        return 0;

    if (ch == '\033')
    {
        char seq[3];
        if (read(STDIN_FILENO, &seq[0], 1) != 1)
            return '\033';
        if (read(STDIN_FILENO, &seq[1], 1) != 1)
            return '\033';

        if (seq[0] == '[')
        {
            switch (seq[1])
            {
            case 'A':
                return 72;
            case 'B':
                return 80;
            case 'C':
                return 77;
            case 'D':
                return 75;
            }
        }
        return '\033';
    }
    return ch;
#endif
}

int GameEngine::getOffsetX()
{
    return OFFSET_X;
}

int GameEngine::getOffsetY()
{
    return OFFSET_Y;
}

int GameEngine::getTerminalWidth()
{
    return terminalWidth;
}

int GameEngine::getTerminalHeight()
{
    return terminalHeight;
}