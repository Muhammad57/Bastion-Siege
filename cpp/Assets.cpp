// Responsibility owner: Wasay Ali (assignment, not authorship).
#include "Assets.hpp"
#include <fstream>
#include <iostream>

Assets::Assets() : fontsLoaded(false), loaded(true) {
    const char* files[ART_COUNT] = {
        "green-valley.png", "stone-pass.png", "archer.png", "goblin.png", "orc.png",
        "coin.png", "heart.png", "wave.png", "play.png", "speed.png", "pause.png",
        "home.png", "help.png", "panel.png", "button.png", "shop-archer.png",
        "shop-cannon.png", "shop-frost.png", "upgrade.png", "sell.png", "exit.png", "archer-arrow.png",
        "cannon-tower.png", "frost-tower.png", "cannonball.png", "frost-bolt.png",
        "cannon-impact.png", "frost-impact.png",
        "shadow-runner.png", "shield-bearer.png", "summoner.png", "repair.png",
        "orc-warlord.png", "shadow-commander.png"
    };
    for (int i = 0; i < ART_COUNT; ++i) {
        if (!textures[i].loadFromFile(std::string("assets/") + files[i])) {
            std::cerr << "Missing approved image: " << files[i] << '\n';
            loaded = false;
        } else {
            textures[i].setSmooth(true);
        }
    }
    const char* headingFile = "assets/fonts/Cinzel_Decorative/CinzelDecorative-Regular.ttf";
    const char* bodyFile = "assets/fonts/Almendra/Almendra-Regular.ttf";
    const bool headingReady = std::ifstream(headingFile) &&
        headings.openFromFile(headingFile) && headings.getInfo().family == "Cinzel Decorative";
    const bool bodyReady = std::ifstream(bodyFile) &&
        body.openFromFile(bodyFile) && body.getInfo().family == "Almendra";
    fontsLoaded = headingReady && bodyReady;
    if (!headingReady) {
        std::cerr << "Expected Cinzel Decorative at " << headingFile << '\n';
    }
    if (!bodyReady) {
        std::cerr << "Expected Almendra at " << bodyFile << '\n';
    }
}

bool Assets::isLoaded() const {
    return loaded;
}

bool Assets::hasApprovedFonts() const {
    return fontsLoaded;
}

void Assets::text(sf::RenderWindow& window, const std::string& words, float x, float y,
                  unsigned int size, sf::Color color, bool heading) const {
    if (!fontsLoaded) {
        return;
    }
    sf::Text label(heading ? headings : body, words, size);
    label.setPosition({x, y});
    label.setFillColor(color);
    window.draw(label);
}

void Assets::picture(sf::RenderWindow& window, ArtId id, sf::Vector2f position,
                     sf::Vector2f size, sf::Color tint) const {
    const sf::Texture& texture = textures[id];
    const sf::Vector2u pixels = texture.getSize();
    if (pixels.x == 0 || pixels.y == 0) {
        return;
    }
    sf::Sprite sprite(texture);
    sprite.setPosition(position);
    sprite.setScale({size.x / pixels.x, size.y / pixels.y});
    sprite.setColor(tint);
    window.draw(sprite);
}

void Assets::unit(sf::RenderWindow& window, ArtId id, sf::Vector2f feet, float height) const {
    const sf::Texture& texture = textures[id];
    const sf::Vector2u pixels = texture.getSize();
    if (pixels.x == 0 || pixels.y == 0) {
        return;
    }
    const float scale = height / pixels.y;
    picture(window, id, {feet.x - pixels.x * scale / 2.f, feet.y - height},
            {pixels.x * scale, height});
}

void Assets::rotatingPicture(sf::RenderWindow& window, ArtId id, sf::Vector2f center,
                             float width, sf::Angle direction) const {
    const sf::Texture& texture = textures[id];
    const sf::Vector2u size = texture.getSize();
    sf::Sprite sprite(texture);
    const float scale = width / size.x;
    sprite.setOrigin({size.x / 2.f, size.y / 2.f});
    sprite.setPosition(center);
    sprite.setScale({scale, scale});
    sprite.setRotation(direction);
    window.draw(sprite);
}
