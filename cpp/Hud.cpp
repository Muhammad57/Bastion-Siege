// Responsibility owner: Muhammad Al Kindi (assignment, not authorship).
#include "ScreenGui.hpp"
#include "Hud.hpp"

Hud::Hud() : archer(30, 620, 230, 56, "Archer / 50 gold"),
             menu(1140, 18, 110, 50, "Menu") {
}

HudAction Hud::handleClick(sf::Vector2f point) const {
    if (archer.contains(point)) {
        return HUD_ARCHER;
    }
    if (menu.contains(point)) {
        return HUD_MENU;
    }
    return HUD_NONE;
}

void Hud::draw(sf::RenderWindow& window, const Assets& assets, const Player& player,
               const Level& level, int towerCount, bool archerSelected,
               const std::string& message) const {
    drawHud(window, assets, player, level, towerCount, archerSelected, message, archer, menu);
}
