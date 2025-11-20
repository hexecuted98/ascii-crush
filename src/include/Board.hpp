#pragma once
#include <vector>
#include <random>
#include <algorithm>
#include <utility>
#include <thread>
#include <chrono>

#define BOARD_SIZE 8
#define GEM_TYPES 5

class Board {
private:
    char board[BOARD_SIZE][BOARD_SIZE];
    static const char gem_tile[GEM_TYPES];
    
public:
    Board();
    void initializeBoard();
    void drawBoard(int cursorX, int cursorY, int selectedX, int selectedY, bool isSelected, int score) const;
    bool swapGems(int x1, int y1, int x2, int y2);
    std::vector<std::pair<int, int>> checkMatches() const;
    void animateMatches(const std::vector<std::pair<int, int>>& matches, int score) const;
    void applyGravity();
    void fillEmptySpaces();
    void processMatchesLoop(int& score);
    char getGem(int x, int y) const;
    static const char* getGemTiles();
    static int getColor(int index);
    static int getSelectionColor();
    static int getCursorColor();
    static int getTextColor();
    static int getScoreColor();
    static int getBackgroundColor();
};