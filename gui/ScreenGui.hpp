// Responsibility owner: Wasay Ali (assignment, not authorship).
// Drawing functions borrow their parameters.
#ifndef SCREENGUI_HPP
#define SCREENGUI_HPP
#include "Assets.hpp"
#include "Button.hpp"
#include "Player.hpp"
class Tower;

void drawMenu(sf::RenderWindow& window, const Assets& assets, Button* const* buttons,
              int buttonCount);
void drawLevelSelect(sf::RenderWindow& window, const Assets& assets, Button* const* buttons,
                     PlayMode mode, bool stonePassAvailable);
void drawCampaignOverlay(sf::RenderWindow& window, const Assets& assets,
                         const std::string& title, const std::string& prompt);
void drawButton(sf::RenderWindow& window, const Assets& assets, const sf::FloatRect& bounds,
                const std::string& label, bool enabled);
void drawHud(sf::RenderWindow& window, const Assets& assets, const Player& player,
             int towerCount, TowerType selectedType,
             const std::string& status, const std::string& countdown,
             const std::string& inspection, const std::string& message, const Tower* inspected, const Button shop[], const Button& menu, const Button towerActions[]);

#endif
