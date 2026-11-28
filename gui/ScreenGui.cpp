// Responsibility owner: Wasay Ali (assignment, not authorship).
#include "ScreenGui.hpp"
#include "TowerFactory.hpp"

// These functions draw only; they do not own game objects.

// Draw the title and the existing menu buttons.
void drawMenu(sf::RenderWindow& window, const Assets& assets, Button* const* buttons,
              int buttonCount) {

    assets.text(window, "BASTION SIEGE", 340, 55, 64, sf::Color(212, 166, 74), true);
    assets.text(window, "Hold the road. Defend the crown.", 417, 190, 26);
    const ArtId icons[] = {ART_PLAY, ART_HELP, ART_EXIT};
    for (int i = 0; i < buttonCount && i < 3; i++) {
        buttons[i]->draw(window, assets);
        assets.picture(window, icons[i], buttons[i]->getBounds().position + sf::Vector2f(5.f, 5.f),
                       {46.f, 46.f});
    }
}

// Campaign progression controls which maps can be selected.
void drawLevelSelect(sf::RenderWindow& window, const Assets& assets, Button* const* buttons,
                     PlayMode mode, bool stonePassAvailable) {

    assets.text(window, "CHOOSE YOUR FRONT", 300, 65, 48, sf::Color(212, 166, 74), true);
    assets.text(window, "01  /  GREEN VALLEY", 160, 235, 30, sf::Color(225, 212, 184), true);
    assets.text(window, "Lowland path and build pads", 160, 290, 21);
    if (mode == CAMPAIGN) {
        assets.text(window, "Four campaign waves", 160, 330, 21);
    }
    if (mode == TWO_WAVE_DEMO) {
        assets.text(window, "Test mode: two-wave demo", 160, 155, 23);
    } else if (mode == ENEMY_TRIAL) {
        assets.text(window, "Test mode: enemy trial", 160, 155, 23);
    } else {
        assets.text(window, "Campaign mode", 160, 155, 23);
    }
    assets.text(window, "02  /  STONE PASS", 700, 235, 30, sf::Color(225, 212, 184), true);
    assets.text(window, "Mountain path and build pads", 700, 290, 21);
    if (mode == CAMPAIGN) {
        const char* description = stonePassAvailable ? "Four campaign waves" : "Win Green Valley to unlock";
        assets.text(window, description, 700, 330, 21);
    }
    assets.text(window, "F1: Campaign   |   F2: Two-wave demo   |   F4: Enemy trial",
                340, 500, 23);
    for (int i = 0; i < 3; i++) {
        if (i == 1 && !stonePassAvailable) {
            drawButton(window, assets, buttons[i]->getBounds(), "Stone Pass locked", false);
        } else {
            buttons[i]->draw(window, assets);
        }
        const sf::Vector2f origin = buttons[i]->getBounds().position;
        if (i < 2) {
            assets.picture(window, i == 0 ? ART_GREEN : ART_STONE, origin + sf::Vector2f(5.f, 0.f),
                           {110.f, 110.f * MAP_HEIGHT / MAP_WIDTH});
        } else {
            assets.picture(window, ART_HOME, origin + sf::Vector2f(5.f, 5.f), {46.f, 46.f});
        }
    }
}

// Draw a button using its existing bounds and enabled state.
void drawButton(sf::RenderWindow& window, const Assets& assets, const sf::FloatRect& bounds,
                const std::string& label, bool enabled) {
    const bool hover = enabled &&
        bounds.contains(window.mapPixelToCoords(sf::Mouse::getPosition(window)));
    sf::Color tint(218, 201, 176);
    if (!enabled) {
        tint = sf::Color(165, 148, 130);
    } else if (hover) {
        tint = sf::Color::White;
    }
    assets.picture(window, ART_BUTTON, bounds.position, bounds.size, tint);
    assets.text(window, label, bounds.position.x + (bounds.size.x >= 300 ? 120.f : 57.f), bounds.position.y + 16, 19,
                sf::Color(49, 24, 19));
}

// The existing parchment graphic provides the temporary campaign result panel.
void drawCampaignOverlay(sf::RenderWindow& window, const Assets& assets,
                         const std::string& title, const std::string& prompt) {
    const sf::Color ink(54, 29, 23);
    assets.picture(window, ART_PANEL, {320.f, 265.f}, {640.f, 155.f});
    assets.text(window, title, 365, 293, 28, ink, true);
    assets.text(window, prompt, 365, 355, 21, ink);
}

// Show the live combat state using separate approved UI pieces.
void drawHud(sf::RenderWindow& window, const Assets& assets, const Player& player,
             int towerCount, TowerType selectedType,
             const std::string& status, const std::string& countdown,
             const std::string& inspection, const std::string& message, const Tower* inspected, const Button shop[], const Button& menu, const Button towerActions[]) {
    const sf::Color ink(54, 29, 23);
    assets.picture(window, ART_PANEL, {312.f, 8.f}, {88.f, 39.f});
    assets.picture(window, ART_HEART, {320.f, 15.f}, {28.f, 24.f});
    assets.text(window, std::to_string(player.getLives()), 356, 14, 20, ink);

    assets.picture(window, ART_PANEL, {404.f, 8.f}, {105.f, 39.f});
    assets.picture(window, ART_COIN, {411.f, 14.f}, {30.f, 25.f});
    assets.text(window, std::to_string(player.getGold()), 449, 14, 20, ink);

    assets.picture(window, ART_PANEL, {514.f, 8.f}, {267.f, 39.f});
    const sf::Color waveTint = player.getLives() == 0 ? sf::Color(235, 66, 66) : sf::Color::White;
    assets.picture(window, ART_WAVE, {523.f, 14.f}, {26.f, 26.f}, waveTint);
    assets.text(window, status, 561, 14, 18, ink);

    if (!countdown.empty()) {
        assets.picture(window, ART_PANEL, {787.f, 8.f}, {205.f, 39.f});
        assets.text(window, countdown, 804, 14, 18, ink);
    }

    const TowerType types[] = {TOWER_ARCHER, TOWER_CANNON, TOWER_FROST};
    const ArtId icons[] = {ART_SHOP_ARCHER, ART_SHOP_CANNON, ART_SHOP_FROST};
    for (int i = 0; i < 3; ++i) {
        const sf::FloatRect& bounds = shop[i].getBounds();
        const sf::Vector2f origin = bounds.position;
        const bool selected = selectedType == types[i];
        const sf::Color tint = selected ? sf::Color::White : sf::Color(216, 200, 172);
        assets.picture(window, ART_BUTTON, origin, bounds.size, tint);
        if (selected) {
            sf::RectangleShape selection(bounds.size);
            selection.setPosition(origin);
            selection.setFillColor(sf::Color::Transparent);
            selection.setOutlineThickness(2.f);
            selection.setOutlineColor(sf::Color(252, 214, 119));
            window.draw(selection);
        }
        assets.picture(window, icons[i], origin + sf::Vector2f(6.f, 5.f), {38.f, 44.f});
        assets.text(window, TowerFactory::getName(types[i]), origin.x + 49, origin.y + 5, 17, ink);
        assets.picture(window, ART_COIN, origin + sf::Vector2f(51.f, 26.f), {22.f, 18.f});
        assets.text(window, std::to_string(TowerFactory::getCost(types[i])),
                    origin.x + 81, origin.y + 23, 18, ink);
    }
    assets.picture(window, ART_HOME, menu.getBounds().position, menu.getBounds().size);

    if (!assets.hasApprovedFonts()) {
        return;
    }
    if (inspected != nullptr) {
        assets.picture(window, ART_PANEL, {482.f, 609.f}, {786.f, 48.f});
        assets.text(window, inspection, 505, 612, 17, ink);
        const std::string target = std::string("Target ") + inspected->getTargetModeName() + " (T)";
        assets.text(window, target + "  |  " + message, 505, 633, 16, ink);
        const ArtId actionIcons[] = {ART_UPGRADE, ART_UPGRADE, ART_REPAIR, ART_SELL};
        const char* names[] = {inspected->getUpgradeName(1), inspected->getUpgradeName(2), "Repair", "Sell"};
        const int costs[] = {inspected->getUpgradeCost(1), inspected->getUpgradeCost(2),
                             inspected->getRepairCost(), inspected->getSellRefund()};
        for (int i = 0; i < 4; ++i) {
            const sf::FloatRect& bounds = towerActions[i].getBounds();
            const sf::Vector2f origin = bounds.position;
            const bool available = costs[i] >= 0 && (i == 3 || player.getGold() >= costs[i]);
            assets.picture(window, ART_BUTTON, origin, bounds.size,
                           available ? sf::Color::White : sf::Color(190, 174, 154));
            assets.picture(window, actionIcons[i], origin + sf::Vector2f(9.f, 11.f), {27.f, 27.f});
            assets.text(window, names[i], origin.x + 45, origin.y + 4, 17, ink);
            if (costs[i] >= 0) {
                assets.picture(window, ART_COIN, origin + sf::Vector2f(46.f, 27.f), {20.f, 17.f});
                assets.text(window, std::to_string(costs[i]), origin.x + 74, origin.y + 23, 18, ink);
            } else {
                const char* label = i == 2 ? "Full HP" : "Locked";
                if (i < 2 && inspected->getTier() == 3 && inspected->getBranch() == i + 1) {
                    label = "Max tier";
                }
                assets.text(window, label, origin.x + 45, origin.y + 24, 16, ink);
            }
        }
        return;
    }
    assets.picture(window, ART_PANEL, {482.f, 659.f}, {786.f, 53.f});
    if (inspection.empty()) {
        assets.text(window, "Towers: " + std::to_string(towerCount) + "  |  Select a tower to change targeting  |  F3: geometry",
                    505, 663, 17, ink);
    } else {
        assets.text(window, inspection, 505, 663, 18, ink);
    }
    assets.text(window, message, 505, 684, 16, ink);
}
