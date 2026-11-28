// Responsibility owner: Wasay Ali (assignment, not authorship).
#include "Level.hpp"
#include <algorithm>
#include <cmath>
#include <fstream>

Level::Level(int levelNumber)
    : number(1), path(), spots(new BuildSpot[MAX_BUILD_SPOTS]), spotCount(0), loaded(false) {
    if (levelNumber == 2) {
        number = 2;
    }
    loaded = configure();
}

Level::~Level() {
    delete[] spots;
}

Level::Level(const Level& other)
    : number(1), path(), spots(new BuildSpot[MAX_BUILD_SPOTS]), spotCount(0), loaded(false) {
    *this = other;
}

Level& Level::operator=(const Level& other) {
    if (this == &other) {
        return *this;
    }
    // A tower manager can still own a tower on this map.
    for (int i = 0; i < spotCount; i++) {
        if (spots[i].isOccupied()) {
            return *this;
        }
    }
    number = other.number;
    path = other.path;
    spotCount = other.spotCount;
    loaded = other.loaded;
    for (int i = 0; i < spotCount; i++) {
        spots[i].setPosition(other.spots[i].getPosition());
        spots[i].setTower(nullptr); // a copied map never borrows another game's towers
    }
    return *this;
}

bool Level::configure() {
    std::ifstream data(number == 1 ? "assets/green-valley.txt" : "assets/stone-pass.txt");
    int points = 0;
    int pads = 0;
    if (!(data >> points >> pads) || points < 2 || points > MAX_PATH_POINTS ||
        pads != (number == 1 ? 8 : 10) || pads > MAX_BUILD_SPOTS) {
        return false;
    }
    for (int i = 0; i < points + pads; ++i) {
        Vec2 point;
        if (!(data >> point.x >> point.y) || !std::isfinite(point.x) ||
            !std::isfinite(point.y) || point.x < 0 || point.x >= MAP_WIDTH ||
            point.y < 0 || point.y >= MAP_HEIGHT) {
            return false;
        }
        if (i < points) {
            if (!path.addPoint(point)) {
                return false;
            }
        } else {
            spots[i - points].setPosition(point);
        }
    }
    spotCount = pads;
    return true;
}

const Path& Level::getPath() const {
    return path;
}

int Level::getNumber() const {
    return number;
}

int Level::getSpotCount() const {
    return spotCount;
}

BuildSpot& Level::getSpot(int index) {
    return spots[index];
}

bool Level::isLoaded() const {
    return loaded;
}

sf::View Level::mapView(const sf::RenderWindow& window) const {
    sf::View view(sf::FloatRect({0.f, 0.f}, {float(MAP_WIDTH), float(MAP_HEIGHT)}));
    const sf::Vector2u size = window.getSize();
    if (size.x == 0 || size.y == 0) {
        return view;
    }
    const float scale = std::min(float(size.x) / MAP_WIDTH, float(size.y) / MAP_HEIGHT);
    const float width = MAP_WIDTH * scale / size.x;
    const float height = MAP_HEIGHT * scale / size.y;
    view.setViewport(sf::FloatRect({(1.f - width) / 2.f, (1.f - height) / 2.f}, {width, height}));
    return view;
}

void Level::drawDebug(sf::RenderWindow& window) const {
    sf::VertexArray trace(sf::PrimitiveType::LineStrip, path.getCount());
    for (int i = 0; i < path.getCount(); ++i) {
        Vec2 point = path.getPoint(i);
        trace[i] = {{point.x, point.y}, sf::Color::Red};
    }
    window.draw(trace);
    for (int i = 0; i < spotCount; ++i) {
        Vec2 point = spots[i].getPosition();
        sf::CircleShape marker(18.f);
        marker.setOrigin({18.f, 18.f});
        marker.setPosition({point.x, point.y});
        marker.setFillColor(sf::Color::Transparent);
        marker.setOutlineColor(sf::Color::Cyan);
        marker.setOutlineThickness(3.f);
        window.draw(marker);
    }
}
