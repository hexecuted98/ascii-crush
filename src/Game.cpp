#include "Game.hpp"
#include <iostream>
#include <thread>
#include <chrono>

Game::Game() : cursorX(0), cursorY(0), selectedX(-1), selectedY(-1), 
               isSelected(false), score(0), gameRunning(true), inGame(false) {
    GameEngine::initializeConsole();
}

Game::~Game() {
    GameEngine::restoreConsole();
}

void Game::run() {
    GameEngine::clearScreen(); 
    GameEngine::hideCursor();

    while (gameRunning) {
        if (!inGame) {
            while (menu.isActive() && gameRunning) {
                menu.draw();
                menu.handleInput();
                
                if (menu.shouldStartGame()) {
                    inGame = true;
                    initializeGame();
                }
                
                std::this_thread::sleep_for(std::chrono::milliseconds(50));
            }
        } else {
            draw();
            handleInput();
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
        }
    }

    showGameOver();
}

void Game::initializeGame() {
    GameEngine::clearScreen();
    board.initializeBoard();
    
    while(!board.checkMatches().empty()) {
        board.initializeBoard();
    }
    
    cursorX = 0;
    cursorY = 0;
    selectedX = -1;
    selectedY = -1;
    isSelected = false;
    score = 0;
}

void Game::handleInput() {
    if (GameEngine::kbhit()) {
        int key = GameEngine::getch();
        bool needRedraw = false;

        if (key == 72 || key == 75 || key == 77 || key == 80) { 
            switch (key) {
                case 72: if (cursorY > 0) cursorY--; needRedraw = true; break; 
                case 80: if (cursorY < BOARD_SIZE - 1) cursorY++; needRedraw = true; break; 
                case 75: if (cursorX > 0) cursorX--; needRedraw = true; break;
                case 77: if (cursorX < BOARD_SIZE - 1) cursorX++; needRedraw = true; break;
            }
        } 
        else if (key == 32 || key == 13) { 
            if (!isSelected) {
                selectedX = cursorX;
                selectedY = cursorY;
                isSelected = true;
                needRedraw = true;
            } else {
                if (board.swapGems(selectedX, selectedY, cursorX, cursorY)) {
                    isSelected = false;
                    draw();
                    std::this_thread::sleep_for(std::chrono::milliseconds(200));
                    
                    auto matches = board.checkMatches();
                    if (matches.empty()) {
                        board.swapGems(selectedX, selectedY, cursorX, cursorY);
                        draw();
                    } else {
                        board.processMatchesLoop(score);
                    }
                } else {
                    isSelected = false; 
                }
                needRedraw = true;
            }
        }
        else if (key == 27) { 
            returnToMenu();
        }

        if (needRedraw) draw();
    }
}

void Game::draw() const {
    if (GameEngine::getTerminalWidth() < 40 || GameEngine::getTerminalHeight() < 20) {
        GameEngine::clearScreen();
        GameEngine::gotoxy(0, 0);
        GameEngine::setColor(12);
        std::cout << "Terminal too small!\n";
        std::cout << "Current: " << GameEngine::getTerminalWidth() << "x" << GameEngine::getTerminalHeight() << "\n";
        std::cout << "Required: 40x20 minimum\n";
        std::cout << "Please resize your terminal and restart the game.\n";
        return;
    }

    board.drawBoard(cursorX, cursorY, selectedX, selectedY, isSelected, score);
    
    GameEngine::gotoxy(GameEngine::getOffsetX(), GameEngine::getOffsetY() + BOARD_SIZE * 2 + 2);
    GameEngine::setColor(Board::getBackgroundColor());
    std::cout << "Press ESC to return to Menu";
    
    GameEngine::gotoxy(2, 1);
    GameEngine::setColor(8);
    std::cout << "Terminal: " << GameEngine::getTerminalWidth() << "x" << GameEngine::getTerminalHeight();
}

void Game::returnToMenu() {
    inGame = false;
    menu.setActive(true);
    GameEngine::clearScreen();
}

bool Game::isRunning() const {
    return gameRunning;
}

void Game::exit() {
    gameRunning = false;
    GameEngine::restoreConsole();
}

void Game::resetGame() {
    cursorX = 0;
    cursorY = 0;
    selectedX = -1;
    selectedY = -1;
    isSelected = false;
    score = 0;
    inGame = false;
    menu.reset();
}

void Game::showGameOver() {
    GameEngine::clearScreen();
    std::cout << "\n\n\t=== GAME OVER ===\n";
    std::cout << "\tFinal Score: " << score << "\n\n";
    GameEngine::getch();
    GameEngine::restoreConsole();
}