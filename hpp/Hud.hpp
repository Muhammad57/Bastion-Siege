// Responsibility owner: Muhammad Al Kindi (assignment, not authorship).
#ifndef HUD_HPP
#define HUD_HPP
#include "Button.hpp"
#include "Assets.hpp"
#include "Player.hpp"
#include "Level.hpp"

enum HudAction { HUD_NONE, HUD_ARCHER, HUD_MENU };

class Hud {
private:
    Button archer;
    Button menu;

public:
    Hud();
    HudAction handleClick(sf::Vector2f point) const;
    void draw(sf::RenderWindow& window, const Assets& assets, const Player& player,
              const Level& level, int towerCount, bool archerSelected,
              const std::string& message) const;
};
#endif
