#ifndef GAME_HPP
#define GAME_HPP

#include "Board.hpp"
#include "Menu.hpp"
#include "GameEngine.hpp"

class Game {
public:
    Game();
    ~Game();

    void run();
    void exit();
    bool isRunning() const;

private:
    int cursorX;
    int cursorY;
    int selectedX;
    int selectedY;
    bool isSelected;

    int score;
    bool gameRunning;
    bool inGame;

    Board board;
    Menu menu;

    void initializeGame();
    void handleInput();
    void draw() const;
    void returnToMenu();
    void resetGame();
    void showGameOver();
};

#endif
