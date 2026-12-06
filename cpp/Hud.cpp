// Owner: Muhammad Al Kindi
#include "ScreenGui.hpp"
#include "Hud.hpp"
#include "TowerFactory.hpp"

Hud::Hud() : shop{{12, 660, 148, 51},
                  {168, 660, 148, 51},
                  {324, 660, 148, 51}},
             menu(1218, 8, 52, 48),
             towerActions{{482, 660, 198, 51},
                          {686, 660, 198, 51},
                          {890, 660, 181, 51},
                          {1077, 660, 191, 51}} {
}

HudAction Hud::handleClick(sf::Vector2f point, bool towerSelected) const {
    if (towerSelected) {
        if (upgradePathsButton().contains(point)) {
            return HUD_OPEN_UPGRADES;
        }
        if (targetButton().contains(point)) {
            return HUD_TARGET;
        }
        const HudAction actions[] = {HUD_UPGRADE_ONE, HUD_UPGRADE_TWO, HUD_REPAIR, HUD_SELL};
        for (int i = 0; i < 4; ++i) {
            if (towerActions[i].contains(point)) {
                return actions[i];
            }
        }
    }
    const HudAction actions[] = {HUD_ARCHER, HUD_CANNON, HUD_FROST};
    for (int i = 0; i < 3; ++i) {
        if (shop[i].contains(point)) {
            return actions[i];
        }
    }
    if (menu.contains(point)) {
        return HUD_MENU;
    }
    return HUD_NONE;
}

std::string Hud::describeTower(const Tower& tower) const {
    const int range = int(tower.getRange() * MAP_SCALE + 0.5f);
    const int interval = int(tower.getEffectiveInterval() * 1000.f + 0.5f);
    std::string text = TowerFactory::getName(tower.getType());
    text += " L" + std::to_string(tower.getTier());
    text += "  |  Dmg " + std::to_string(tower.getDamage());
    text += "   |   Range " + std::to_string(range);
    text += "   |   Interval " + std::to_string(interval) + " ms";
    text += "   |   HP " + std::to_string(tower.getHealth()) + "/" + std::to_string(tower.getMaxHealth());

    if (tower.getSplashRange() > 0.f) {
        const int radius = int(tower.getSplashRange() * MAP_SCALE + 0.5f);
        text += "  |  Splash " + std::to_string(radius);
    }
    if (tower.getSlowFraction() > 0.f) {
        const int percent = int(tower.getSlowFraction() * 100.f + 0.5f);
        const int tenths = int(tower.getSlowSeconds() * 10.f);
        text += "  |  Slow " + std::to_string(percent) + "% / ";
        text += std::to_string(tenths / 10) + "." + std::to_string(tenths % 10) + " s";
    }
    return text;
}

void Hud::draw(sf::RenderWindow& window, const Assets& assets, const Player& player,
               int towerCount, TowerType selectedType,
               const std::string& status, const std::string& countdown,
              const std::string& inspection, const std::string& message, const Tower* inspected) const {
    drawHud(window, assets, player, towerCount, selectedType,
            status, countdown, inspection, message, inspected, shop, menu, towerActions);
}
