#pragma once
#include "GameEngine.hpp"
#include <string>
#include <vector>

class Menu {
private:
  std::vector<std::string> menuItems;
  size_t selectedIndex;
  bool menuActive;
  bool showCredits;

public:
  Menu();
  void draw() const;
  void handleInput();
  bool shouldStartGame() const;
  bool isActive() const;
  void setActive(bool active);
  void reset();
};