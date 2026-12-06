// Owner: Wasay Ali
#ifndef ASSETS_HPP
#define ASSETS_HPP
#include <SFML/Graphics.hpp>
#include "Constants.hpp"
#include <filesystem>
#include <string>

enum ArtId {
    ART_GREEN, ART_STONE, ART_ARCHER, ART_GOBLIN, ART_ORC, ART_COIN, ART_HEART,
    ART_WAVE, ART_SPEED, ART_PAUSE, ART_HOME, ART_PANEL,
    ART_BUTTON, ART_SHOP_ARCHER, ART_SHOP_CANNON, ART_SHOP_FROST, ART_UPGRADE,
    ART_SELL, ART_EXIT, ART_ARROW, ART_CANNON_TOWER, ART_FROST_TOWER,
    ART_CANNONBALL, ART_FROST_BOLT,
    ART_SHADOW_RUNNER, ART_SHIELD_BEARER, ART_SUMMONER, ART_REPAIR,
    ART_ORC_WARLORD, ART_SHADOW_COMMANDER,
    ART_MENU_SCENE, ART_MENU_PLAY, ART_MENU_LEVEL_SELECT, ART_MENU_HOW_TO_PLAY,
    ART_MENU_OPTIONS, ART_MENU_CREDITS, ART_LEVEL_SCENE, ART_HELP_SCENE,
    ART_CREDITS_SCENE, ART_PAUSE_FRAME, ART_OPTIONS_SCENE, ART_VICTORY_SCENE,
    ART_DEFEAT_SCENE, ART_UPGRADE_HEADER,
    ART_HEAVY, ART_BARRAGE, ART_SIEGE,
    ART_FREEZE, ART_NOVA, ART_COMBAT_POSES, ART_COMBAT_EFFECTS,
    ART_LEVEL_LOCK, ART_TUTORIAL_PREV, ART_TUTORIAL_NEXT,
    ART_ARCHER_T2, ART_ARCHER_T3, ART_CANNON_T2, ART_CANNON_T3, ART_FROST_T2, ART_FROST_T3, ART_COUNT
};

enum CombatEffect {
    EFFECT_ARROW_HIT, EFFECT_EXPLOSION, EFFECT_FROST, EFFECT_SUMMON, EFFECT_REPAIR, EFFECT_DEBRIS
};

// Loads the game textures and fonts and shares them with each screen.
class Assets {
private:
    sf::Font headings;
    sf::Font body;
    sf::Texture textures[ART_COUNT];
    bool fontsLoaded;
    bool loaded;

public:
    Assets();
    explicit Assets(const std::filesystem::path& directory);
    bool isLoaded() const;
    bool hasApprovedFonts() const;
    void text(sf::RenderWindow& window, const std::string& words, float x, float y,
              unsigned int size = 22, sf::Color color = sf::Color(225, 212, 184),
              bool heading = false) const;
    void picture(sf::RenderWindow& window, ArtId id, sf::Vector2f position,
                 sf::Vector2f size, sf::Color tint = sf::Color::White) const;
    void fit(sf::RenderWindow& window, ArtId id, const sf::FloatRect& bounds, bool fill = false) const;
    void frame(sf::RenderWindow& window, ArtId id, const sf::FloatRect& bounds,
               sf::Color tint = sf::Color::White) const;
    void centeredText(sf::RenderWindow& window, const std::string& words,
                      const sf::FloatRect& bounds, unsigned int size, sf::Color color,
                      bool heading = false) const;
    static ArtId towerArt(TowerType type, int tier);
    void pose(sf::RenderWindow& window, ArtId art, int frame, sf::Vector2f feet, float height) const;
    void effect(sf::RenderWindow& window, CombatEffect type, float progress,
                sf::Vector2f center, float size) const;
    void unit(sf::RenderWindow& window, ArtId id, sf::Vector2f feet, float height) const;
    void rotatingPicture(sf::RenderWindow& window, ArtId id, sf::Vector2f center,
                         float width, sf::Angle direction) const;
    Assets(const Assets&) = delete;
    Assets& operator=(const Assets&) = delete;
};
#endif
