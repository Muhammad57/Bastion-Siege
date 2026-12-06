// Owner: Muhammad Al Kindi
#ifndef HUD_HPP
#define HUD_HPP
#include "Button.hpp"
#include "Assets.hpp"
#include "Player.hpp"

class Tower;

enum HudAction { HUD_NONE, HUD_ARCHER, HUD_CANNON, HUD_FROST, HUD_MENU, HUD_UPGRADE_ONE, HUD_UPGRADE_TWO, HUD_REPAIR, HUD_SELL, HUD_OPEN_UPGRADES, HUD_TARGET };

// Connects clicks on the game HUD to player actions and describes the selected tower.
class Hud {
private:
    Button shop[3];
    Button menu;
    Button towerActions[4];

public:
    Hud();
    HudAction handleClick(sf::Vector2f point, bool towerSelected) const;
    std::string describeTower(const Tower& tower) const;
    void draw(sf::RenderWindow& window, const Assets& assets, const Player& player,
              int towerCount, TowerType selectedType,
              const std::string& status, const std::string& countdown,
              const std::string& inspection, const std::string& message, const Tower* inspected) const;
};
#endif
