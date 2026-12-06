// Owner: Wasay Ali
#include "ScreenGui.hpp"
#include "TowerFactory.hpp"

// These functions draw only; they do not own game objects.

namespace {
const sf::Color lightText(255, 237, 194);
}

// Each menu sign uses a separate red-and-gold button and icon.
void drawMenu(sf::RenderWindow& window, const Assets& assets, Button* const* buttons,
              int buttonCount) {
    assets.fit(window, ART_MENU_SCENE, {{0.f, 0.f}, {1280.f, 720.f}});
    assets.centeredText(window, "Bastion Siege", {{820.f, 64.f}, {399.f, 72.f}},
                        40, lightText, true);
    assets.centeredText(window, "Defend the castle", {{834.f, 169.f}, {371.f, 40.f}},
                        25, sf::Color(57, 24, 16), true);
    assets.centeredText(window, "Build towers and survive four waves.",
                        {{853.f, 205.f}, {333.f, 42.f}}, 21, sf::Color(57, 24, 16));
    const ArtId signs[] = {ART_MENU_PLAY, ART_MENU_LEVEL_SELECT, ART_MENU_HOW_TO_PLAY,
                           ART_MENU_OPTIONS, ART_MENU_CREDITS};
    const char* words[] = {"Play", "Level Select", "How to Play", "Options", "Credits"};
    for (int i = 0; i < buttonCount && i < 5; ++i) {
        const sf::FloatRect sign = buttons[i]->getBounds();
        const bool hover = sign.contains(window.mapPixelToCoords(sf::Mouse::getPosition(window)));
        assets.picture(window, signs[i], sign.position, sign.size,
                       hover ? sf::Color::White : sf::Color(235, 221, 194));
        assets.centeredText(window, words[i], {sign.position + sf::Vector2f(85.f, 0.f),
                           {sign.size.x - 105.f, sign.size.y}}, 28, sf::Color(255, 241, 201));
    }
    drawPanelButton(window, assets, buttons[5]->getBounds(), "Exit");
    drawPanelButton(window, assets, buttons[6]->getBounds(), "High Scores");
}

sf::FloatRect highScoresBack() {
    return {{543.f, 528.f}, {194.f, 49.f}};
}

void drawHighScores(sf::RenderWindow& window, const Assets& assets,
                    const int greenScores[], const int stoneScores[]) {
    sf::RectangleShape shade({1280.f, 720.f});
    shade.setFillColor(sf::Color(0, 0, 0, 125));
    window.draw(shade);
    const sf::Color ink(57, 24, 16);
    assets.frame(window, ART_PANEL, {{294.f, 130.f}, {692.f, 469.f}});
    assets.centeredText(window, "High Scores", {{294.f, 151.f}, {692.f, 66.f}}, 38, ink, true);
    assets.centeredText(window, "Campaign victories", {{294.f, 215.f}, {692.f, 35.f}}, 23, ink);
    const char* names[] = {"Green Valley", "Stone Pass"};
    const int* scores[] = {greenScores, stoneScores};
    for (int map = 0; map < 2; ++map) {
        const float x = 324.f + 319.f * map;
        assets.frame(window, ART_BUTTON, {{x + 12.f, 263.f}, {286.f, 37.f}});
        assets.centeredText(window, names[map], {{x + 18.f, 263.f}, {274.f, 37.f}}, 24, lightText, true);
        for (int i = 0; i < Player::MAX_HIGH_SCORES; ++i) {
            std::string row = std::to_string(i + 1) + ". ";
            if (scores[map][i] > 0) {
                row += std::to_string(scores[map][i]);
            } else {
                row += "-";
            }
            assets.centeredText(window, row, {{x, 305.f + 40.f * i}, {313.f, 36.f}}, 25, ink);
        }
    }
    drawPanelButton(window, assets, highScoresBack(), "Back");
}

void drawLevelSelect(sf::RenderWindow& window, const Assets& assets,
                     bool stonePassAvailable, int greenBest, int stoneBest) {
    assets.fit(window, ART_LEVEL_SCENE, {{0.f, 0.f}, {1280.f, 720.f}});
    assets.centeredText(window, "Select Level", {{400.f, 55.f}, {480.f, 70.f}}, 39, lightText, true);
    const sf::Color ink(57, 24, 16);
    const char* names[] = {"Green Valley", "Stone Pass"};
    const char* bosses[] = {"Orc Warlord", "Shadow Commander"};
    const ArtId maps[] = {ART_GREEN, ART_STONE};
    const int best[] = {greenBest, stoneBest};
    for (int i = 0; i < 2; ++i) {
        const float x = 244.f + 464.f * i;
        assets.centeredText(window, names[i], {{x, 190.f}, {332.f, 60.f}}, 27, lightText, true);
        const sf::FloatRect preview({x - 20.f, 266.f}, {372.f, 208.f});
        sf::RectangleShape edge(preview.size);
        edge.setPosition(preview.position);
        edge.setFillColor(sf::Color(55, 29, 20));
        edge.setOutlineColor(sf::Color(242, 181, 59));
        edge.setOutlineThickness(3.f);
        window.draw(edge);
        assets.fit(window, maps[i], preview);
        assets.centeredText(window, std::string("4 waves   |   ") + bosses[i],
                            {{x - 16.f, 478.f}, {364.f, 28.f}}, 23, ink);
        const std::string score = best[i] > 0 ? std::to_string(best[i]) : "-";
        assets.centeredText(window, "Best score  " + score, {{x, 506.f}, {332.f, 26.f}}, 20, ink);
        const bool open = i == 0 || stonePassAvailable;
        drawPanelButton(window, assets, {{x + 22.f, 541.f}, {288.f, 59.f}}, open ? "Play" : "Locked", open);
        if (!open) {
            assets.fit(window, ART_LEVEL_LOCK, {{x + 43.f, 553.f}, {34.f, 34.f}});
        }
    }
    drawPanelButton(window, assets, {{18.f, 634.f}, {190.f, 58.f}}, "Back");
}

void drawPanelButton(sf::RenderWindow& window, const Assets& assets, const sf::FloatRect& bounds,
                     const std::string& label, bool enabled) {
    const bool hovered = enabled && bounds.contains(window.mapPixelToCoords(sf::Mouse::getPosition(window)));
    assets.frame(window, ART_BUTTON, bounds,
                 enabled ? (hovered ? sf::Color::White : sf::Color(228, 211, 180))
                           : sf::Color(155, 144, 132));
    assets.centeredText(window, label, bounds, 23, lightText);
}

sf::FloatRect pauseButton(int row) {
    return {{474.f, 254.f + 77.f * row}, {324.f, 55.f}};
}

sf::FloatRect resultButton(int index) {
    return {{187.f + 304.f * index, 610.f}, {296.f, 57.f}};
}

sf::FloatRect upgradePathsButton() {
    return {{1080.f, 631.f}, {178.f, 26.f}};
}

sf::FloatRect targetButton() {
    return {{495.f, 630.f}, {202.f, 28.f}};
}

sf::FloatRect upgradeChoice(int choice) {
    return {{488.f + 266.f * (choice - 1), 306.f}, {253.f, 199.f}};
}

sf::FloatRect upgradeConfirm() {
    return {{409.f, 586.f}, {275.f, 57.f}};
}

sf::FloatRect upgradeClose() {
    return {{698.f, 586.f}, {173.f, 57.f}};
}

void drawPause(sf::RenderWindow& window, const Assets& assets, int retriesLeft) {
    sf::RectangleShape shade({1280.f, 720.f});
    shade.setFillColor(sf::Color(25, 12, 13, 126));
    window.draw(shade);
    assets.fit(window, ART_PAUSE_FRAME, {{0.f, 0.f}, {1280.f, 720.f}});
    assets.centeredText(window, "Paused", {{475.f, 153.f}, {330.f, 54.f}},
                        34, lightText, true);
    drawPanelButton(window, assets, pauseButton(0), "Resume");
    drawPanelButton(window, assets, pauseButton(1),
                    "Restart Wave (" + std::to_string(retriesLeft) + ")", retriesLeft > 0);
    drawPanelButton(window, assets, pauseButton(2), "Options");
    drawPanelButton(window, assets, pauseButton(3), "Main Menu");
}

void drawResult(sf::RenderWindow& window, const Assets& assets, bool won, int level,
                const std::string& message, const Player& player, int retriesLeft, int highScore) {
    assets.fit(window, won ? ART_VICTORY_SCENE : ART_DEFEAT_SCENE,
               {{0.f, 0.f}, {1280.f, 720.f}}, true);
    assets.fit(window, ART_HOME, {{1218.f, 8.f}, {52.f, 48.f}});
    assets.centeredText(window, won ? "Victory" : "Defeat", {{425.f, 126.f}, {430.f, 68.f}},
                        41, lightText, true);
    assets.centeredText(window, level == 1 ? "Green Valley" : "Stone Pass",
                        {{385.f, 204.f}, {510.f, 52.f}}, 28, sf::Color(57, 28, 17), true);
    assets.frame(window, ART_PANEL, {{187.f, 499.f}, {904.f, 74.f}});
    assets.fit(window, ART_HEART, {{224.f, 519.f}, {30.f, 32.f}});
    assets.text(window, std::to_string(player.getLives()), 262.f, 523.f, 23, sf::Color(57, 28, 17));
    assets.fit(window, ART_COIN, {{975.f, 519.f}, {32.f, 32.f}});
    assets.text(window, std::to_string(player.getGold()), 1012.f, 523.f, 22, sf::Color(57, 28, 17));
    const sf::Color ink(57, 28, 17);
    const std::string best = highScore > 0 ? std::to_string(highScore) : "-";
    const std::string summary = "Score " + std::to_string(player.getScore()) + "   |   Best " +
        best + "   |   Waves cleared " + std::to_string(player.getWavesCleared());
    assets.centeredText(window, message, {{340.f, 508.f}, {600.f, 28.f}}, 22, ink);
    assets.centeredText(window, summary, {{340.f, 536.f}, {600.f, 26.f}}, 19, ink);
    if (won) {
        if (level == 1) {
            drawPanelButton(window, assets, resultButton(0), "Next Level");
        }
        drawPanelButton(window, assets, resultButton(1), "Replay");
    } else {
        drawPanelButton(window, assets, resultButton(0),
                        "Restart Wave (" + std::to_string(retriesLeft) + ")", retriesLeft > 0);
        drawPanelButton(window, assets, resultButton(1), "Try Again");
    }
    drawPanelButton(window, assets, resultButton(2), "Main Menu");
}

void drawUpgrade(sf::RenderWindow& window, const Assets& assets, const Tower& tower,
                 int choice, const Player& player, const std::string& inspection) {
    const int type = tower.getType();
    const ArtId icons[][2] = {{ART_UPGRADE, ART_HEAVY}, {ART_BARRAGE, ART_SIEGE}, {ART_FREEZE, ART_NOVA}};
    const char* descriptions[][2] = {{"Shorter firing interval", "More damage per shot"},
                                    {"Wider splash and faster firing", "Heavier cannon rounds"},
                                    {"Stronger slow for longer", "Slows an area on impact"}};
    const sf::Color ink(57, 28, 17);
    sf::RectangleShape shade({1280.f, 720.f});
    shade.setFillColor(sf::Color(25, 12, 13, 126));
    window.draw(shade);
    assets.frame(window, ART_PANEL, {{125.f, 182.f}, {1023.f, 472.f}});
    assets.fit(window, ART_UPGRADE_HEADER, {{390.f, 105.f}, {500.f, 127.f}});
    assets.centeredText(window, "Upgrade Tower", {{445.f, 135.f}, {390.f, 63.f}}, 29, lightText, true);
    assets.fit(window, Assets::towerArt(tower.getType(), tower.getTier()), {{268.f, 296.f}, {169.f, 168.f}});
    assets.centeredText(window, TowerFactory::getName(tower.getType()),
                        {{270.f, 476.f}, {164.f, 42.f}}, 18, ink, true);
    assets.centeredText(window, inspection, {{173.f, 235.f}, {926.f, 51.f}}, 20, ink);
    for (int i = 1; i <= 2; ++i) {
        const sf::FloatRect box = upgradeChoice(i);
        assets.frame(window, ART_PANEL, box, choice == i ? sf::Color::White : sf::Color(222, 202, 178));
        if (choice == i) {
            sf::RectangleShape selection(box.size);
            selection.setPosition(box.position);
            selection.setFillColor(sf::Color::Transparent);
            selection.setOutlineColor(sf::Color(154, 47, 26));
            selection.setOutlineThickness(2.f);
            window.draw(selection);
        }
        assets.fit(window, icons[type][i - 1], {box.position + sf::Vector2f(63.f, 9.f), {127.f, 68.f}});
        assets.centeredText(window, tower.getUpgradeName(i),
                            {box.position + sf::Vector2f(0.f, 78.f), {box.size.x, 36.f}}, 16, ink, true);
        assets.centeredText(window, descriptions[type][i - 1],
                            {box.position + sf::Vector2f(14.f, 116.f), {box.size.x - 28.f, 27.f}}, 17, ink);
        const int cost = tower.getUpgradeCost(i);
        if (cost < 0) {
            const char* reason = tower.getBranch() == i ? "Maximum tier" : "Branch locked";
            assets.centeredText(window, reason,
                                {box.position + sf::Vector2f(0.f, 151.f), {box.size.x, 36.f}}, 20, ink);
        } else {
            assets.fit(window, ART_COIN, {box.position + sf::Vector2f(87.f, 155.f), {24.f, 24.f}});
            assets.text(window, std::to_string(cost), box.position.x + 120.f, box.position.y + 154.f, 22, ink);
        }
    }
    int damage;
    float interval, splash, slow, seconds;
    if (tower.previewUpgrade(choice, damage, interval, splash, slow, seconds)) {
        const float healthFactor = tower.getEffectiveInterval() / tower.getFireInterval();
        const int intervalMs = int(interval * healthFactor * 1000.f + 0.5f);
        std::string stats = "Next tier   |   Damage " + std::to_string(damage) +
            "   |   Interval " + std::to_string(intervalMs) + " ms";
        if (splash > 0.f) {
            stats += "   |   Splash " + std::to_string(int(splash * MAP_SCALE + 0.5f));
        }
        if (slow > 0.f) {
            const int tenths = int(seconds * 10.f + 0.5f);
            stats += "   |   Slow " + std::to_string(int(slow * 100.f + 0.5f)) + "% for " +
                     std::to_string(tenths / 10) + "." + std::to_string(tenths % 10) + " s";
        }
        assets.centeredText(window, stats, {{169.f, 522.f}, {942.f, 44.f}}, 21, ink);
    }
    const int cost = tower.getUpgradeCost(choice);
    const bool affordable = cost >= 0 && player.getGold() >= cost;
    const char* confirmLabel = "Confirm Upgrade";
    if (cost < 0) {
        confirmLabel = tower.getBranch() == choice ? "Maximum tier" : "Branch locked";
    } else if (!affordable) {
        confirmLabel = "Not enough gold";
    }
    drawPanelButton(window, assets, upgradeConfirm(), confirmLabel, affordable);
    drawPanelButton(window, assets, upgradeClose(), "Cancel");
}

// Show the live combat state using separate approved UI pieces.
void drawHud(sf::RenderWindow& window, const Assets& assets, const Player& player,
             int towerCount, TowerType selectedType,
             const std::string& status, const std::string& countdown,
             const std::string& inspection, const std::string& message, const Tower* inspected, const Button shop[], const Button& menu, const Button towerActions[]) {
    const sf::Color ink(54, 29, 23);
    assets.frame(window, ART_BUTTON, {{304.f, 8.f}, {91.f, 39.f}});
    assets.fit(window, ART_HEART, {{315.f, 15.f}, {26.f, 24.f}});
    assets.centeredText(window, std::to_string(player.getLives()), {{346.f, 8.f}, {41.f, 39.f}}, 20, lightText);

    assets.frame(window, ART_BUTTON, {{400.f, 8.f}, {111.f, 39.f}});
    assets.fit(window, ART_COIN, {{411.f, 14.f}, {27.f, 25.f}});
    assets.centeredText(window, std::to_string(player.getGold()), {{443.f, 8.f}, {57.f, 39.f}}, 20, lightText);

    assets.frame(window, ART_BUTTON, {{516.f, 8.f}, {155.f, 39.f}});
    assets.fit(window, ART_WAVE, {{524.f, 15.f}, {24.f, 24.f}});
    assets.centeredText(window, status, {{552.f, 8.f}, {111.f, 39.f}}, 18, lightText);
    assets.frame(window, ART_BUTTON, {{676.f, 8.f}, {108.f, 39.f}});
    assets.centeredText(window, "Score " + std::to_string(player.getScore()),
                        {{684.f, 8.f}, {92.f, 39.f}}, 17, lightText);

    if (!countdown.empty()) {
        const sf::FloatRect phase({789.f, 8.f}, {202.f, 39.f});
        assets.frame(window, ART_BUTTON, phase);
        assets.centeredText(window, countdown, {{799.f, 8.f}, {182.f, 39.f}}, 18, lightText);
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
        assets.fit(window, icons[i], {origin + sf::Vector2f(7.f, 5.f), {39.f, 41.f}});
        assets.text(window, TowerFactory::getName(types[i]), origin.x + 49, origin.y + 5, 17, lightText);
        assets.picture(window, ART_COIN, origin + sf::Vector2f(51.f, 26.f), {22.f, 18.f});
        assets.text(window, std::to_string(TowerFactory::getCost(types[i])),
                    origin.x + 81, origin.y + 23, 18, lightText);
    }
    assets.picture(window, ART_HOME, menu.getBounds().position, menu.getBounds().size);

    if (!assets.hasApprovedFonts()) {
        return;
    }
    if (inspected != nullptr) {
        assets.frame(window, ART_PANEL, {{482.f, 596.f}, {786.f, 62.f}});
        assets.centeredText(window, inspection, {{505.f, 598.f}, {737.f, 29.f}}, 19, ink);
        const std::string target = std::string("Target ") + inspected->getTargetModeName() + " (T)";
        assets.centeredText(window, target, targetButton(), 17, ink);
        assets.centeredText(window, message, {{700.f, 629.f}, {367.f, 27.f}}, 16, ink);
        const auto paths = upgradePathsButton();
        assets.picture(window, ART_BUTTON, paths.position, paths.size);
        assets.centeredText(window, "Upgrade paths (U)", paths, 16, lightText);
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
            assets.text(window, names[i], origin.x + 45, origin.y + 4, 17, lightText);
            if (costs[i] >= 0) {
                assets.picture(window, ART_COIN, origin + sf::Vector2f(46.f, 27.f), {20.f, 17.f});
                assets.text(window, std::to_string(costs[i]), origin.x + 74, origin.y + 23, 18, lightText);
            } else {
                const char* label = i == 2 ? "Full HP" : "Locked";
                if (i < 2 && inspected->getTier() == 3 && inspected->getBranch() == i + 1) {
                    label = "Max tier";
                }
                assets.text(window, label, origin.x + 45, origin.y + 24, 16, lightText);
            }
        }
        return;
    }
    assets.frame(window, ART_PANEL, {{482.f, 659.f}, {786.f, 53.f}});
    const std::string detail = inspection.empty()
        ? "Towers: " + std::to_string(towerCount) + "   |   Select a tower to change targeting"
        : inspection;
    assets.centeredText(window, detail, {{501.f, 662.f}, {745.f, 22.f}}, 17, ink);
    assets.centeredText(window, message, {{501.f, 684.f}, {745.f, 23.f}}, 17, ink);
}
