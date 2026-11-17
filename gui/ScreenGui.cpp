// Responsibility owner: Wasay Ali (assignment, not authorship).
#include "ScreenGui.hpp"

// These functions draw only; they do not own game objects.

// Draw the title and the existing menu buttons.
void drawMenu(sf::RenderWindow& window, const Assets& assets, Button* const* buttons,
              int buttonCount) {
    assets.backdrop(window);
    assets.text(window, "BASTION SIEGE", 340, 55, 64, sf::Color(212, 166, 74));
    assets.text(window, "Hold the road. Defend the crown.", 417, 190, 26);
    for (int i = 0; i < buttonCount; i++) {
        buttons[i]->draw(window, assets);
    }
}

// Both maps are independently available for placement.
void drawLevelSelect(sf::RenderWindow& window, const Assets& assets, Button* const* buttons) {
    assets.backdrop(window);
    assets.text(window, "CHOOSE YOUR FRONT", 300, 65, 48, sf::Color(212, 166, 74));
    assets.text(window, "01  /  GREEN VALLEY", 160, 235, 30);
    assets.text(window, "Lowland path and build pads", 160, 290, 21);
    assets.text(window, "Archer placement demo", 160, 330, 21);
    assets.text(window, "02  /  STONE PASS", 700, 235, 30);
    assets.text(window, "Mountain path and build pads", 700, 290, 21);
    assets.text(window, "Archer placement demo", 700, 330, 21);
    for (int i = 0; i < 3; i++) {
        buttons[i]->draw(window, assets);
    }
}

// Draw a button using its existing bounds and enabled state.
void drawButton(sf::RenderWindow& window, const Assets& assets, const sf::FloatRect& bounds,
                const std::string& label, bool enabled) {
    bool hover = false;
    if (enabled) {
        sf::Vector2f mousePosition = window.mapPixelToCoords(sf::Mouse::getPosition(window));
        hover = bounds.contains(mousePosition);
    }
    sf::RectangleShape shape(bounds.size);
    shape.setPosition(bounds.position);
    if (hover) {
        shape.setFillColor(sf::Color(82, 62, 37));
        shape.setOutlineThickness(2.f);
    } else {
        shape.setFillColor(sf::Color(43, 39, 36));
        shape.setOutlineThickness(1.f);
    }
    sf::Color textColor;
    if (enabled) {
        shape.setOutlineColor(sf::Color(176, 137, 69));
        textColor = sf::Color(235, 218, 177);
    } else {
        shape.setOutlineColor(sf::Color(80, 76, 69));
        textColor = sf::Color(120, 115, 105);
    }
    window.draw(shape);
    assets.text(window, label, bounds.position.x + 18, bounds.position.y + 12, 21, textColor);
}

// Show actual gold and tower counts. Lives do not decrease in this version.
void drawHud(sf::RenderWindow& window, const Assets& assets, const Player& player,
             const Level& level, int towerCount, bool archerSelected,
             const std::string& message, const Button& archer, const Button& menu) {
    sf::RectangleShape panel({1280, 90});
    panel.setFillColor(sf::Color(27, 23, 20));
    window.draw(panel);
    panel.setPosition({0, 600});
    panel.setSize({1280, 120});
    window.draw(panel);
    assets.text(window, "BASTION SIEGE", 25, 12, 25, sf::Color(212, 166, 74));
    if (level.getNumber() == 1) {
        assets.text(window, "GREEN VALLEY", 25, 48, 16);
    } else {
        assets.text(window, "STONE PASS", 25, 48, 16);
    }
    assets.text(window, "Gold  " + std::to_string(player.getGold()), 300, 28, 25);
    assets.text(window, "Lives  " + std::to_string(player.getLives()), 460, 28, 25);
    assets.text(window, "Towers  " + std::to_string(towerCount), 650, 28, 25);
    archer.draw(window, assets);
    menu.draw(window, assets);
    if (archerSelected) {
        assets.text(window, "ARCHER SELECTED: click a free build pad", 285, 615, 19);
    } else {
        assets.text(window, "Choose Archer, or click a tower to inspect it", 285, 615, 19);
    }
    assets.text(window, message, 285, 650, 19, sf::Color(212, 166, 74));
    assets.text(window, "G: fast Goblin / O: slow Orc / one enemy at a time / no combat or life loss", 30, 690, 15,
                sf::Color(151, 140, 120));
}
