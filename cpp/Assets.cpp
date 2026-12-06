// Owner: Wasay Ali
#include "Assets.hpp"
#include <algorithm>
#include <fstream>
#include <iostream>

Assets::Assets() : Assets("assets") {
}

Assets::Assets(const std::filesystem::path& directory) : fontsLoaded(false), loaded(true) {
    // Keep paths in ArtId order so each identifier selects its own texture.
    const char* files[ART_COUNT] = {
        "green-valley.png", "stone-pass.png", "archer.png", "goblin.png", "orc.png",
        "coin.png", "heart.png", "wave.png", "speed.png", "pause.png",
        "home.png", "panel.png", "button.png", "shop-archer.png",
        "shop-cannon.png", "shop-frost.png", "upgrade.png", "sell.png", "exit.png", "archer-arrow.png",
        "cannon-tower.png", "frost-tower.png", "cannonball.png", "frost-bolt.png",
        "shadow-runner.png", "shield-bearer.png", "summoner.png", "repair.png",
        "orc-warlord.png", "shadow-commander.png",
        "menu-scene.png", "menu-play.png", "menu-level-select.png", "menu-how-to-play.png",
        "menu-options.png", "menu-credits.png", "level-scene.png", "help-scene.png",
        "credits-scene.png", "pause-frame.png", "options-scene.png", "victory-scene.png",
        "defeat-scene.png", "upgrade-header.png",
        "branch-heavy.png", "branch-barrage.png", "branch-siege.png",
        "branch-freeze.png", "branch-nova.png", "combat-poses.png", "combat-effects.png",
        "level-lock.png", "tutorial-prev.png", "tutorial-next.png",
        "archer-tier-2.png", "archer-tier-3.png", "cannon-tower-tier-2.png", "cannon-tower-tier-3.png",
        "frost-tower-tier-2.png", "frost-tower-tier-3.png"
    };
    for (int i = 0; i < ART_COUNT; ++i) {
        const std::filesystem::path path = directory / files[i];
        if (!textures[i].loadFromFile(path)) {
            std::cerr << "Missing approved image: " << path.generic_string() << '\n';
            loaded = false;
        } else {
            textures[i].setSmooth(true);
        }
    }
    const std::filesystem::path headingFile = directory / "fonts/Cinzel_Decorative/CinzelDecorative-Regular.ttf";
    const std::filesystem::path bodyFile = directory / "fonts/Almendra/Almendra-Regular.ttf";
    const bool headingReady = std::ifstream(headingFile) && headings.openFromFile(headingFile) && headings.getInfo().family == "Cinzel Decorative";
    const bool bodyReady = std::ifstream(bodyFile) && body.openFromFile(bodyFile) && body.getInfo().family == "Almendra";
    fontsLoaded = headingReady && bodyReady;
    if (!headingReady) {
        std::cerr << "Missing or invalid Cinzel Decorative font: " << headingFile.generic_string() << '\n';
    }
    if (!bodyReady) {
        std::cerr << "Missing or invalid Almendra font: " << bodyFile.generic_string() << '\n';
    }
}

bool Assets::isLoaded() const {
    return loaded;
}

bool Assets::hasApprovedFonts() const {
    return fontsLoaded;
}

void Assets::text(sf::RenderWindow& window, const std::string& words, float x, float y, unsigned int size, sf::Color color, bool heading) const {
    if (!fontsLoaded) {
        return;
    }
    sf::Text label(heading ? headings : body, words, size);
    label.setPosition({x, y});
    label.setFillColor(color);
    window.draw(label);
}

void Assets::picture(sf::RenderWindow& window, ArtId id, sf::Vector2f position, sf::Vector2f size, sf::Color tint) const {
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

void Assets::fit(sf::RenderWindow& window, ArtId id, const sf::FloatRect& bounds, bool fill) const {
    const sf::Vector2u pixels = textures[id].getSize();
    if (pixels.x == 0 || pixels.y == 0) {
        return;
    }
    const float widthScale = bounds.size.x / pixels.x;
    const float heightScale = bounds.size.y / pixels.y;
    const float scale = fill ? std::max(widthScale, heightScale) : std::min(widthScale, heightScale);
    const sf::Vector2f size(pixels.x * scale, pixels.y * scale);
    picture(window, id, bounds.position + (bounds.size - size) / 2.f, size);
}

// Stretch only the edges and middle of approved panels, keeping corners in proportion.
void Assets::frame(sf::RenderWindow& window, ArtId id, const sf::FloatRect& bounds, sf::Color tint) const {
    const sf::Texture& texture = textures[id];
    const int width = int(texture.getSize().x);
    const int height = int(texture.getSize().y);
    if (width == 0 || height == 0) {
        return;
    }
    // Use the original panel dimensions for layout and the larger texture for sampling.
    const int textureScale = (id == ART_PANEL || id == ART_BUTTON) ? 2 : 1;
    const int cornerX = width / (6 * textureScale);
    const int cornerY = height / (3 * textureScale);
    const float scale = std::min(1.f, std::min(bounds.size.x / (3 * cornerX), bounds.size.y / (3 * cornerY)));
    const float capX = cornerX * scale;
    const float capY = cornerY * scale;
    const int sourceX[] = {0, cornerX * textureScale, width - cornerX * textureScale, width};
    const int sourceY[] = {0, cornerY * textureScale, height - cornerY * textureScale, height};
    const float x[] = {0.f, capX, bounds.size.x - capX, bounds.size.x};
    const float y[] = {0.f, capY, bounds.size.y - capY, bounds.size.y};
    for (int row = 0; row < 3; ++row) {
        for (int col = 0; col < 3; ++col) {
            const sf::Vector2i size(sourceX[col + 1] - sourceX[col], sourceY[row + 1] - sourceY[row]);
            sf::Sprite patch(texture, sf::IntRect({sourceX[col], sourceY[row]}, size));
            patch.setPosition(bounds.position + sf::Vector2f(x[col], y[row]));
            patch.setScale({(x[col + 1] - x[col]) / size.x, (y[row + 1] - y[row]) / size.y});
            patch.setColor(tint);
            window.draw(patch);
        }
    }
}

void Assets::centeredText(sf::RenderWindow& window, const std::string& words, const sf::FloatRect& bounds, unsigned int size, sf::Color color, bool heading) const {
    if (!fontsLoaded) {
        return;
    }
    sf::Text label(heading ? headings : body, words, size);
    // Keep long values inside their panel, especially in fullscreen and upgraded-tower HUDs.
    while (size > 11 && label.getLocalBounds().size.x > bounds.size.x - 8.f) {
        label.setCharacterSize(--size);
    }
    const sf::FloatRect textBounds = label.getLocalBounds();
    label.setOrigin(textBounds.position + textBounds.size / 2.f);
    label.setPosition(bounds.position + bounds.size / 2.f);
    label.setFillColor(color);
    window.draw(label);
}

ArtId Assets::towerArt(TowerType type, int tier) {
    const ArtId art[3][3] = {{ART_ARCHER, ART_ARCHER_T2, ART_ARCHER_T3}, {ART_CANNON_TOWER, ART_CANNON_T2, ART_CANNON_T3}, {ART_FROST_TOWER, ART_FROST_T2,ART_FROST_T3}};
    return art[type][tier - 1];
}

// Select the actor row and pose column in the shared combat sprite sheet.
void Assets::pose(sf::RenderWindow& window, ArtId art, int frame, sf::Vector2f feet, float height) const {
    const ArtId actors[] = {ART_ARCHER, ART_CANNON_TOWER, ART_FROST_TOWER, ART_GOBLIN, ART_ORC, ART_SHADOW_RUNNER, ART_SHIELD_BEARER, ART_SUMMONER, ART_ORC_WARLORD, ART_SHADOW_COMMANDER};
    for (int row = 0; row < 10; ++row) {
        if (actors[row] != art) {
            continue;
        }
        constexpr int CELL_WIDTH = 272;
        constexpr int CELL_HEIGHT = 194;
        sf::Sprite sprite(textures[ART_COMBAT_POSES],
            sf::IntRect({frame * CELL_WIDTH, row * CELL_HEIGHT}, {CELL_WIDTH, CELL_HEIGHT}));
        sprite.setOrigin({136.f, 174.f});
        sprite.setPosition(feet);
        const float scale = height / 112.f;
        sprite.setScale({scale, scale});
        window.draw(sprite);
        return;
    }
    unit(window, art, feet, height);
}

// Each effect uses three frames, selected by how far the effect has played.
void Assets::effect(sf::RenderWindow& window, CombatEffect type, float progress, sf::Vector2f center, float size) const {
    const int frame = std::min(2, std::max(0, int(progress * 3.f)));
    sf::Sprite sprite(textures[ART_COMBAT_EFFECTS], sf::IntRect({frame * 128, type * 112}, {128, 112}));
    sprite.setOrigin({64.f, 56.f});
    sprite.setPosition(center);
    const float scale = size / 94.f;
    sprite.setScale({scale, scale});
    window.draw(sprite);
}

void Assets::unit(sf::RenderWindow& window, ArtId id, sf::Vector2f feet, float height) const {
    const sf::Texture& texture = textures[id];
    const sf::Vector2u pixels = texture.getSize();
    if (pixels.x == 0 || pixels.y == 0) {
        return;
    }
    const float scale = height / pixels.y;
    picture(window, id, {feet.x - pixels.x * scale / 2.f, feet.y - height}, {pixels.x * scale, height});
}

void Assets::rotatingPicture(sf::RenderWindow& window, ArtId id, sf::Vector2f center, float width, sf::Angle direction) const {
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
