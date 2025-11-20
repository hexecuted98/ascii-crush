#include "Menu.hpp"

#include "Board.hpp"

#include <iostream>

Menu::Menu() : selectedIndex(0), menuActive(true), showCredits(false)
{
    menuItems = {"Play", "Credits", "Exit"};
}

void Menu::draw() const
{
    if (showCredits)
    {
        int centerX = GameEngine::getTerminalWidth() / 2 - 20;
        int centerY = GameEngine::getTerminalHeight() / 2 - 4;

        GameEngine::gotoxy(centerX, centerY - 2);
        GameEngine::setColor(14);
        std::cout << "          ASCII CRUSH - CREDITS         ";

        GameEngine::gotoxy(centerX, centerY);
        GameEngine::setColor(11);
        std::cout << "    This Game Developed with C++ by @adjidev, @espacioo's       ";

        GameEngine::gotoxy(centerX, centerY + 2);
        GameEngine::setColor(10);
        std::cout << "     Controls:                         ";

        GameEngine::gotoxy(centerX, centerY + 3);
        GameEngine::setColor(7);
        std::cout << "     Arrow Keys - Move cursor          ";

        GameEngine::gotoxy(centerX, centerY + 4);
        std::cout << "     Space     - Select/Swap gems      ";

        GameEngine::gotoxy(centerX, centerY + 5);
        std::cout << "     ESC       - Exit game             ";

        GameEngine::gotoxy(centerX, centerY + 8);
        GameEngine::setColor(13);
        std::cout << "     Press SPACE to return to menu     ";

        return;
    }

    int centerX = GameEngine::getTerminalWidth() / 2 - 20;
    int centerY = GameEngine::getTerminalHeight() / 2 - 4;

    GameEngine::gotoxy(centerX, centerY - 4);
    GameEngine::setColor(14);
    std::cout << "           ASCII CRUSH          ";

    GameEngine::gotoxy(centerX, centerY - 2);
    GameEngine::setColor(7);
    std::cout << "            @adjidev     ";

    for (size_t i = 0; i < menuItems.size(); i++)
    {
        GameEngine::gotoxy(centerX + 10, centerY + (i * 2));

        if (i == selectedIndex)
        {
            GameEngine::setColor(Board::getCursorColor() | 15);
            std::cout << "> " << menuItems[i] << " <";
        }
        else
        {
            GameEngine::setColor(7);
            std::cout << "  " << menuItems[i] << "  ";
        }
    }

    GameEngine::gotoxy(centerX, centerY + 8);
    GameEngine::setColor(8);
    std::cout << "   Use UP/DOWN arrows and SPACE to select  ";

    GameEngine::gotoxy(2, 1);
    GameEngine::setColor(8);
    std::cout << "Terminal: " << GameEngine::getTerminalWidth() << "x"
              << GameEngine::getTerminalHeight();

    GameEngine::setColor(7);
}

void Menu::handleInput()
{
    if (showCredits)
    {
        if (GameEngine::kbhit())
        {
            int key = GameEngine::getch();
            if (key == 32 || key == 13 || key == 27)
            {
                showCredits = false;
                GameEngine::clearScreen();
            }
        }
        return;
    }

    if (GameEngine::kbhit())
    {
        int key = GameEngine::getch();

        if (key == 72 || key == 75 || key == 77 || key == 80)
        {
            switch (key)
            {
            case 72:
            case 75:
                if (selectedIndex > 0)
                    selectedIndex--;
                break;
            case 80:
            case 77:
                if (selectedIndex < menuItems.size() - 1)
                    selectedIndex++;
                break;
            }
        }
        else if (key == 32 || key == 13)
        {
            switch (selectedIndex)
            {
            case 0:
                menuActive = false;
                GameEngine::clearScreen();
                break;
            case 1:
                showCredits = true;
                GameEngine::clearScreen();
                break;
            case 2:
                GameEngine::clearScreen();
                GameEngine::restoreConsole();
                exit(0);
                break;
            }
        }
        else if (key == 27)
        {
            GameEngine::clearScreen();
            GameEngine::restoreConsole();
            exit(0);
        }
    }
}

bool Menu::shouldStartGame() const
{
    return !menuActive && !showCredits;
}

bool Menu::isActive() const
{
    return menuActive || showCredits;
}

void Menu::setActive(bool active)
{
    menuActive = active;
    if (active)
    {
        showCredits = false;
        selectedIndex = 0;
    }
}

void Menu::reset() {
    selectedIndex = 0;
    menuActive = true;
    showCredits = false;
}