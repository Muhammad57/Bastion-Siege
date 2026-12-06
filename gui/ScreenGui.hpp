// Owner: Wasay Ali
// Drawing functions borrow their parameters.
#ifndef SCREENGUI_HPP
#define SCREENGUI_HPP
#include "Assets.hpp"
#include "Button.hpp"
#include "Player.hpp"
class Tower;

void drawMenu(sf::RenderWindow& window, const Assets& assets, Button* const* buttons, int buttonCount);
void drawLevelSelect(sf::RenderWindow& window, const Assets& assets, bool stonePassAvailable, int greenBest, int stoneBest);
sf::FloatRect highScoresBack();
void drawHighScores(sf::RenderWindow& window, const Assets& assets, const int greenScores[], const int stoneScores[]);
sf::FloatRect pauseButton(int row);
sf::FloatRect resultButton(int index);
sf::FloatRect upgradePathsButton();
sf::FloatRect targetButton();
sf::FloatRect upgradeChoice(int choice);
sf::FloatRect upgradeConfirm();
sf::FloatRect upgradeClose();
void drawPause(sf::RenderWindow& window, const Assets& assets, int retriesLeft);
void drawResult(sf::RenderWindow& window, const Assets& assets, bool won, int level, const std::string& message, const Player& player, int retriesLeft, int highScore);
void drawUpgrade(sf::RenderWindow& window, const Assets& assets, const Tower& tower, int choice, const Player& player, const std::string& inspection);
void drawPanelButton(sf::RenderWindow& window, const Assets& assets, const sf::FloatRect& bounds, const std::string& label, bool enabled = true);
void drawHud(sf::RenderWindow& window, const Assets& assets, const Player& player, int towerCount, TowerType selectedType, const std::string& status, const std::string& countdown, const std::string& inspection, const std::string& message, const Tower* inspected, const Button shop[], const Button& menu, const Button towerActions[]);

#endif
