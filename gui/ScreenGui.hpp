// Responsibility owner: Wasay Ali (assignment, not authorship).
// Drawing functions borrow their parameters.
#ifndef SCREENGUI_HPP
#define SCREENGUI_HPP
#include "Assets.hpp"
#include "Button.hpp"
#include "Player.hpp"
#include "Level.hpp"

void drawMenu(sf::RenderWindow& window, const Assets& assets, Button* const* buttons,
              int buttonCount);
void drawLevelSelect(sf::RenderWindow& window, const Assets& assets, Button* const* buttons);
void drawButton(sf::RenderWindow& window, const Assets& assets, const sf::FloatRect& bounds,
                const std::string& label, bool enabled);
void drawHud(sf::RenderWindow& window, const Assets& assets, const Player& player,
             const Level& level, int towerCount, bool archerSelected,
             const std::string& message, const Button& archer, const Button& menu);

#endif
