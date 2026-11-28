// Responsibility owner: Wasay Ali (assignment, not authorship).
#ifndef ASSETS_HPP
#define ASSETS_HPP
#include <SFML/Graphics.hpp>
#include <string>

enum ArtId {
    ART_GREEN, ART_STONE, ART_ARCHER, ART_GOBLIN, ART_ORC, ART_COIN, ART_HEART,
    ART_WAVE, ART_PLAY, ART_SPEED, ART_PAUSE, ART_HOME, ART_HELP, ART_PANEL,
    ART_BUTTON, ART_SHOP_ARCHER, ART_SHOP_CANNON, ART_SHOP_FROST, ART_UPGRADE,
    ART_SELL, ART_EXIT, ART_ARROW, ART_CANNON_TOWER, ART_FROST_TOWER,
    ART_CANNONBALL, ART_FROST_BOLT, ART_CANNON_IMPACT, ART_FROST_IMPACT,
    ART_SHADOW_RUNNER, ART_SHIELD_BEARER, ART_SUMMONER, ART_REPAIR,
    ART_ORC_WARLORD, ART_SHADOW_COMMANDER, ART_COUNT
};

class Assets {
private:
    sf::Font headings;
    sf::Font body;
    sf::Texture textures[ART_COUNT];
    bool fontsLoaded;
    bool loaded;

public:
    Assets();
    bool isLoaded() const;
    bool hasApprovedFonts() const;
    void text(sf::RenderWindow& window, const std::string& words, float x, float y,
              unsigned int size = 22, sf::Color color = sf::Color(225, 212, 184),
              bool heading = false) const;
    void picture(sf::RenderWindow& window, ArtId id, sf::Vector2f position,
                 sf::Vector2f size, sf::Color tint = sf::Color::White) const;
    void unit(sf::RenderWindow& window, ArtId id, sf::Vector2f feet, float height) const;
    void rotatingPicture(sf::RenderWindow& window, ArtId id, sf::Vector2f center,
                         float width, sf::Angle direction) const;
    Assets(const Assets&) = delete;
    Assets& operator=(const Assets&) = delete;
};
#endif
