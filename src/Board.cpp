#include "Board.hpp"
#include "GameEngine.hpp"
#include <iostream>

const char Board::gem_tile[GEM_TYPES] = {'%', '#', '@', '&', '$'};

Board::Board() {
    initializeBoard();
}

void Board::initializeBoard() {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> dist(0, GEM_TYPES - 1);
    
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = gem_tile[dist(gen)];
        }
    }
}

void Board::drawBoard(int cursorX, int cursorY, int selectedX, int selectedY, bool isSelected, int score) const {
    int offsetX = GameEngine::getOffsetX();
    int offsetY = GameEngine::getOffsetY();
    
    int titleWidth = 33; 
    std::string title = "ASCII CRUSH";
    std::string scoreText = "Score: " + std::to_string(score);
    
    GameEngine::gotoxy(offsetX + (titleWidth - title.length()) / 2, offsetY - 4);
    GameEngine::setColor(getTextColor()); 
    std::cout << title;
    
    GameEngine::gotoxy(offsetX + (titleWidth - scoreText.length()) / 2, offsetY - 3);
    GameEngine::setColor(getScoreColor()); 
    std::cout << scoreText;
    
    GameEngine::gotoxy(offsetX, offsetY - 2);
    GameEngine::setColor(getTextColor()); 
    std::cout << "[Arrows]: Move  [Space]: Select/Swap  [ESC]: Exit";

    GameEngine::gotoxy(offsetX, offsetY);
    GameEngine::setColor(getBackgroundColor()); 
    std::cout << "+";
    for (int j = 0; j < BOARD_SIZE; j++) std::cout << "---+";
    
    for (int i = 0; i < BOARD_SIZE; i++) {
        GameEngine::gotoxy(offsetX, offsetY + (i * 2) + 1);
        GameEngine::setColor(getBackgroundColor()); 
        std::cout << "|"; 
        
        for (int j = 0; j < BOARD_SIZE; j++) {
            int color = getTextColor();
            int bgColor = 0;

            for (int k = 0; k < GEM_TYPES; k++) {
                if (board[i][j] == gem_tile[k]) {
                    color = getColor(k);
                    break;
                }
            }

            if (isSelected && i == selectedY && j == selectedX) {
                bgColor = getSelectionColor();
                color = 0; 
            } else if (i == cursorY && j == cursorX) {
                bgColor = getCursorColor();
                if(color == getColor(4)) color = 15; 
            }

            GameEngine::setColor(color | bgColor);
            std::cout << " " << board[i][j] << " ";
            
            GameEngine::setColor(getBackgroundColor()); 
            std::cout << "|";
        }

        GameEngine::gotoxy(offsetX, offsetY + (i * 2) + 2);
        std::cout << "+";
        for (int j = 0; j < BOARD_SIZE; j++) std::cout << "---+";
    }
    
    GameEngine::setColor(getTextColor());
}

bool Board::swapGems(int x1, int y1, int x2, int y2) {
    if (x1 < 0 || x1 >= BOARD_SIZE || y1 < 0 || y1 >= BOARD_SIZE ||
        x2 < 0 || x2 >= BOARD_SIZE || y2 < 0 || y2 >= BOARD_SIZE) return false;
    
    int dx = abs(x1 - x2);
    int dy = abs(y1 - y2);
    
    if ((dx == 1 && dy == 0) || (dx == 0 && dy == 1)) {
        std::swap(board[y1][x1], board[y2][x2]);
        return true;
    }
    return false;
}

std::vector<std::pair<int, int>> Board::checkMatches() const {
    std::vector<std::pair<int, int>> matches;
    
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE - 2; j++) {
            if (board[i][j] != ' ' && board[i][j] == board[i][j+1] && board[i][j] == board[i][j+2]) {
                matches.push_back({i, j});
                matches.push_back({i, j+1});
                matches.push_back({i, j+2});
            }
        }
    }
    
    for (int j = 0; j < BOARD_SIZE; j++) {
        for (int i = 0; i < BOARD_SIZE - 2; i++) {
            if (board[i][j] != ' ' && board[i][j] == board[i+1][j] && board[i][j] == board[i+2][j]) {
                matches.push_back({i, j});
                matches.push_back({i+1, j});
                matches.push_back({i+2, j});
            }
        }
    }

    std::sort(matches.begin(), matches.end());
    matches.erase(std::unique(matches.begin(), matches.end()), matches.end());
    
    return matches;
}

void Board::animateMatches(const std::vector<std::pair<int, int>>& matches, int score) const {
    if (matches.empty()) return;

    for (int k = 0; k < 2; k++) {
        for (const auto& m : matches) {
            int r = m.first;
            int c = m.second;
            GameEngine::gotoxy(GameEngine::getOffsetX() + (c * 4) + 2, GameEngine::getOffsetY() + (r * 2) + 1);
            GameEngine::setColor(getSelectionColor() | 15); 
            std::cout << "X";
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(150));
        drawBoard(-1, -1, -1, -1, false, score);
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
}

void Board::applyGravity() {
    bool moved = false;
    do {
        moved = false;
        for (int j = 0; j < BOARD_SIZE; j++) {
            for (int i = BOARD_SIZE - 1; i > 0; i--) {
                if (board[i][j] == ' ' && board[i-1][j] != ' ') {
                    board[i][j] = board[i-1][j];
                    board[i-1][j] = ' ';
                    moved = true;
                }
            }
        }
        if (moved) {
            drawBoard(-1, -1, -1, -1, false, 0);
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
    } while(moved);
}

void Board::fillEmptySpaces() {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> dist(0, GEM_TYPES - 1);
    
    bool filled = false;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == ' ') {
                board[i][j] = gem_tile[dist(gen)];
                filled = true;
            }
        }
    }
    if (filled) {
        drawBoard(-1, -1, -1, -1, false, 0);
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
    }
}

void Board::processMatchesLoop(int& score) {
    while (true) {
        auto matches = checkMatches();
        if (matches.empty()) break;
        
        animateMatches(matches, score);
        for (const auto& m : matches) {
            board[m.first][m.second] = ' ';
        }
        
        score += matches.size() * 10;
        drawBoard(-1, -1, -1, -1, false, score);
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
        
        applyGravity();
        fillEmptySpaces();
    }
}

char Board::getGem(int x, int y) const {
    return board[y][x];
}

const char* Board::getGemTiles() {
    return gem_tile;
}

int Board::getColor(int index) {
#ifdef _WIN32
    const int COLORS[GEM_TYPES] = {12, 10, 14, 13, 11};
    return COLORS[index];
#else
    const int COLORS[GEM_TYPES] = {31, 32, 33, 35, 36};
    return COLORS[index];
#endif
}

int Board::getSelectionColor() {
#ifdef _WIN32
    return BACKGROUND_RED | BACKGROUND_GREEN | BACKGROUND_BLUE | BACKGROUND_INTENSITY;
#else
    return 47; 
#endif
}

int Board::getCursorColor() {
#ifdef _WIN32
    return BACKGROUND_BLUE | BACKGROUND_GREEN;
#else
    return 46; 
#endif
}

int Board::getTextColor() {
#ifdef _WIN32
    return 7;
#else
    return 0;
#endif
}

int Board::getScoreColor() {
#ifdef _WIN32
    return 14;
#else
    return 33; 
#endif
}

int Board::getBackgroundColor() {
#ifdef _WIN32
    return 8;
#else
    return 90;
#endif
}