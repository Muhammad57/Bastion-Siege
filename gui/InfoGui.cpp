// Owner: Muhammad Asif
#include "InfoGui.hpp"
#include "Audio.hpp"
#include "ScreenGui.hpp"
#include "TowerFactory.hpp"
#include "ArcherTower.hpp"
#include "CannonTower.hpp"
#include "FrostTower.hpp"

namespace {
const sf::Color ink(57, 28, 17);
const sf::Color headingText(255, 237, 194);
const sf::FloatRect screen({0.f, 0.f}, {1280.f, 720.f});
const sf::FloatRect helpClose({963.f, 72.f}, {54.f, 55.f});
const sf::FloatRect helpPrevious({461.f, 609.f}, {97.f, 44.f});
const sf::FloatRect helpNext({721.f, 609.f}, {97.f, 44.f});
const sf::FloatRect optionsBack({456.f, 572.f}, {368.f, 61.f});
const sf::FloatRect fullscreenToggle({888.f, 400.f}, {134.f, 53.f});
const sf::FloatRect healthToggle({888.f, 472.f}, {134.f, 53.f});
const sf::FloatRect musicDown({730.f, 239.f}, {42.f, 44.f});
const sf::FloatRect musicUp({842.f, 239.f}, {42.f, 44.f});
const sf::FloatRect musicMute({896.f, 239.f}, {126.f, 44.f});
const sf::FloatRect effectsDown({730.f, 301.f}, {42.f, 44.f});
const sf::FloatRect effectsUp({842.f, 301.f}, {42.f, 44.f});
const sf::FloatRect effectsMute({896.f, 301.f}, {126.f, 44.f});
const sf::FloatRect creditMenu({454.f, 617.f}, {370.f, 61.f});
const sf::FloatRect creditClose({998.f, 100.f}, {58.f, 54.f});
constexpr const char* tabs[] = {"Game Basics", "Tower Upgrades", "Towers & Stats", "Enemies"};

sf::FloatRect tabBounds(int tab) {
    return {{251.f + 194.f * tab, 151.f}, {189.f, 45.f}};
}

void tutorialCard(sf::RenderWindow& window, const Assets& assets, float x, float y,
                  ArtId art, const char* title, const std::string& text) {
    assets.frame(window, ART_PANEL, {{x, y}, {340.f, 78.f}});
    assets.fit(window, art, {{x + 17.f, y + 11.f}, {59.f, 62.f}});
    assets.text(window, title, x + 86, y + 15, 15, ink, true);
    assets.text(window, text, x + 86, y + 42, 17, ink);
}

void towerStats(sf::RenderWindow& window, const Assets& assets, const Tower& tower, ArtId art, int row) {
    const float y = 293.f + 98.f * row;
    const std::string name = TowerFactory::getName(tower.getType());
    assets.frame(window, ART_PANEL, {{296.f, y}, {690.f, 83.f}});
    assets.fit(window, art, {{310.f, y + 8.f}, {62.f, 66.f}});
    assets.text(window, name, 395.f, y + 10.f, 21, ink, true);
    const int range = int(tower.getRange() * MAP_SCALE + 0.5f);
    const int interval = int(tower.getFireInterval() * 1000.f + 0.5f);
    std::string stats = "Damage " + std::to_string(tower.getDamage()) + "    Range " +
        std::to_string(range) + "    Interval " + std::to_string(interval) + " ms";
    assets.text(window, stats, 395.f, y + 42.f, 20, ink);
    assets.fit(window, ART_COIN, {{874.f, y + 29.f}, {28.f, 25.f}});
    assets.text(window, std::to_string(TowerFactory::getCost(tower.getType())), 909.f, y + 28.f, 22, ink);
}
}

int instructionTabAt(sf::Vector2f point) {
    for (int i = 0; i < 4; i++) {
        if (tabBounds(i).contains(point)) {
            return i;
        }
    }
    if (helpPrevious.contains(point)) {
        return 4;
    }
    if (helpNext.contains(point)) {
        return 5;
    }
    if (helpClose.contains(point)) {
        return 6;
    }
    return -1;
}

OptionAction optionAt(sf::Vector2f point) {
    if (optionsBack.contains(point)) {
        return OPTION_BACK;
    }
    if (fullscreenToggle.contains(point)) {
        return OPTION_FULLSCREEN;
    }
    if (healthToggle.contains(point)) {
        return OPTION_HEALTH_BARS;
    }
    if (musicDown.contains(point)) {
        return OPTION_MUSIC_DOWN;
    }
    if (musicUp.contains(point)) {
        return OPTION_MUSIC_UP;
    }
    if (musicMute.contains(point)) {
        return OPTION_MUSIC_MUTE;
    }
    if (effectsDown.contains(point)) {
        return OPTION_EFFECTS_DOWN;
    }
    if (effectsUp.contains(point)) {
        return OPTION_EFFECTS_UP;
    }
    if (effectsMute.contains(point)) {
        return OPTION_EFFECTS_MUTE;
    }
    return OPTION_NONE;
}

bool creditsBack(sf::Vector2f point) {
    return creditMenu.contains(point) || creditClose.contains(point);
}

void drawInstructions(sf::RenderWindow& window, const Assets& assets, int tab) {
    assets.fit(window, ART_HELP_SCENE, screen);
    assets.centeredText(window, "How to Play", {{446.f, 64.f}, {388.f, 59.f}}, 36, headingText, true);
    assets.fit(window, ART_EXIT, helpClose);
    for (int i = 0; i < 4; i++) {
        const auto box = tabBounds(i);
        if (i == tab) {
            assets.frame(window, ART_BUTTON, box, sf::Color(255, 255, 255));
            assets.centeredText(window, tabs[i], box, 23, sf::Color(255, 237, 194));
        } else {
            drawPanelButton(window, assets, box, tabs[i]);
        }
    }
    assets.centeredText(window, tabs[tab], {{286.f, 218.f}, {708.f, 49.f}}, 29, ink, true);
    if (tab == 0) {
        tutorialCard(window, assets, 290, 287, ART_GREEN, "Objective", "Stop the boss and clear four waves.");
        tutorialCard(window, assets, 642, 287, ART_SHOP_ARCHER, "Build towers", "Pick a tower, then a free pad.");
        tutorialCard(window, assets, 290, 387, ART_COIN, "Gold", "Earned by defeating enemies.");
        tutorialCard(window, assets, 642, 387, ART_HEART, "Lives", "Enemy leak: lose 1 life. Boss: defeat.");
        tutorialCard(window, assets, 290, 487, ART_WAVE, "Waves", "Press Enter or click Start Wave.");
        tutorialCard(window, assets, 642, 487, ART_PAUSE, "Pause", "Press P, then R to restart a wave.");
    } else if (tab == 1) {
        tutorialCard(window, assets, 290, 298, ART_SHOP_ARCHER, "Select a tower", "Click a placed tower to inspect it.");
        tutorialCard(window, assets, 642, 298, ART_UPGRADE, "Choose a path", "The first upgrade locks the branch.");
        tutorialCard(window, assets, 290, 418, ART_REPAIR, "Repair", "Pay gold to restore tower HP.");
        tutorialCard(window, assets, 642, 418, ART_SELL, "Sell", "Get gold back and free the pad.");
        assets.centeredText(window, "Press U to open the full upgrade window.", {{290.f, 533.f}, {700.f, 47.f}}, 20, ink);
    } else if (tab == 2) {
        const ArcherTower archer;
        const CannonTower cannon;
        const FrostTower frost;
        towerStats(window, assets, archer, ART_ARCHER, 0);
        towerStats(window, assets, cannon, ART_CANNON_TOWER, 1);
        towerStats(window, assets, frost, ART_FROST_TOWER, 2);
    } else {
        const ArtId enemies[] = {ART_GOBLIN, ART_ORC, ART_SHADOW_RUNNER, ART_SHIELD_BEARER,
                                 ART_SUMMONER, ART_ORC_WARLORD, ART_SHADOW_COMMANDER};
        const char* names[] = {"Goblin", "Orc", "Shadow Runner", "Shield Bearer", "Summoner",
                               "Orc Warlord", "Shadow Commander"};
        const char* notes[] = {"Quick and lightly armored.", "Slow but tough.", "Moves the fastest.",
                              "Reduces physical damage.", "Summons Goblins.", "Green Valley boss.",
                              "Stone Pass boss."};
        for (int i = 0; i < 7; i++) {
            const float x = i < 6 ? 290.f + 352.f * (i % 2) : 466.f;
            const float y = 271.f + 82.f * (i / 2);
            tutorialCard(window, assets, x, y, enemies[i], names[i], notes[i]);
        }
    }
    assets.fit(window, ART_TUTORIAL_PREV, helpPrevious);
    assets.fit(window, ART_TUTORIAL_NEXT, helpNext);
    assets.centeredText(window, std::to_string(tab + 1) + " / 4", {{558.f, 609.f}, {163.f, 44.f}}, 21, ink);
}

void drawOptions(sf::RenderWindow& window, const Assets& assets, bool fullscreen,
                 bool healthBars, const Audio& audio) {
    assets.fit(window, ART_OPTIONS_SCENE, screen, true);
    assets.centeredText(window, "Options", {{450.f, 99.f}, {380.f, 60.f}}, 38, headingText, true);
    assets.text(window, "Music", 298, 249, 28, ink);
    assets.text(window, "Sound effects", 298, 311, 28, ink);
    for (int row = 0; row < 2; ++row) {
        const bool music = row == 0;
        const sf::Vector2f position(544.f, 256.f + 62.f * row);
        sf::RectangleShape track({155.f, 10.f});
        track.setPosition(position);
        track.setFillColor(sf::Color(91, 48, 36));
        window.draw(track);
        sf::RectangleShape fill({1.55f * audio.getVolume(music), 10.f});
        fill.setPosition(position);
        fill.setFillColor(audio.isMuted(music) ? sf::Color(143, 116, 100) : sf::Color(239, 176, 43));
        window.draw(fill);
    }
    drawPanelButton(window, assets, musicDown, "-");
    drawPanelButton(window, assets, musicUp, "+");
    drawPanelButton(window, assets, musicMute, audio.isMuted(true) ? "Unmute" : "Mute");
    assets.centeredText(window, std::to_string(audio.getVolume(true)) + "%",
                        {{773.f, 239.f}, {68.f, 44.f}}, 22, ink);
    drawPanelButton(window, assets, effectsDown, "-");
    drawPanelButton(window, assets, effectsUp, "+");
    drawPanelButton(window, assets, effectsMute, audio.isMuted(false) ? "Unmute" : "Mute");
    assets.centeredText(window, std::to_string(audio.getVolume(false)) + "%",
                        {{773.f, 301.f}, {68.f, 44.f}}, 22, ink);
    assets.text(window, "Fullscreen", 298, 410, 28, ink);
    assets.text(window, "Show health bars", 298, 482, 28, ink);
    drawPanelButton(window, assets, fullscreenToggle, fullscreen ? "ON" : "OFF");
    drawPanelButton(window, assets, healthToggle, healthBars ? "ON" : "OFF");
    drawPanelButton(window, assets, optionsBack, "Back");
}

void drawCredits(sf::RenderWindow& window, const Assets& assets) {
    assets.fit(window, ART_CREDITS_SCENE, screen);
    assets.centeredText(window, "Credits", {{459.f, 100.f}, {362.f, 56.f}}, 36, headingText, true);
    assets.fit(window, ART_EXIT, creditClose);
    assets.centeredText(window, "Bastion Siege", {{330.f, 194.f}, {620.f, 62.f}}, 43, ink, true);
    assets.centeredText(window, "Group 13   |   Section L7", {{330.f, 260.f}, {620.f, 38.f}}, 25, ink);
    const char* team[] = {"Muhammad Al Kindi", "Wasay Ali", "Muhammad Asif"};
    for (int i = 0; i < 3; ++i) {
        const sf::FloatRect line({397.f, 318.f + 56.f * i}, {486.f, 45.f});
        assets.frame(window, ART_BUTTON, line);
        assets.centeredText(window, team[i], line, 25, headingText);
    }
    assets.centeredText(window, "Thank you to our OOP instructor and teaching assistants.",
                        {{290.f, 511.f}, {700.f, 35.f}}, 22, ink);
    assets.centeredText(window, "Artwork, audio and font sources are listed in README.md.",
                        {{290.f, 547.f}, {700.f, 33.f}}, 18, ink);
    drawPanelButton(window, assets, creditMenu, "Main Menu");
}
