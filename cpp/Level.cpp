// Owner: Wasay Ali
#include "Level.hpp"
#include <algorithm>
#include <cassert>
#include <cmath>
#include <fstream>

Level::Level() : Level(1) {
}

Level::Level(int levelNumber) : number(1), path(), spots(new BuildSpot[MAX_BUILD_SPOTS]), spotCount(0), loaded(false) {
    if (levelNumber == 2) {
        number = 2;
    }
    loaded = configure();
}

Level::~Level() {
    delete[] spots;
}

Level::Level(const Level& other) : number(1), path(), spots(new BuildSpot[MAX_BUILD_SPOTS]), spotCount(0), loaded(false) {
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

// Check both counts and every coordinate before the map can be played.
bool Level::configure() {
    std::ifstream data(number == 1 ? "assets/green-valley.txt" : "assets/stone-pass.txt");
    int points = 0;
    int pads = 0;
    if (!(data >> points >> pads) || points < 2 || points > MAX_PATH_POINTS || pads != (number == 1 ? 8 : 10) || pads > MAX_BUILD_SPOTS) {
        return false;
    }
    for (int i = 0; i < points + pads; ++i) {
        float x, y;
        if (!(data >> x >> y) || !std::isfinite(x) || !std::isfinite(y) || x < 0 || x >= MAP_WIDTH || y < 0 || y >= MAP_HEIGHT) {
            return false;
        }
        const Vec2 point(x, y);
        if (i == 0) {
            path = Path(point);
        } else if (i < points) {
            if (!path.addPoint(point)) {
                return false;
            }
        } else {
            spots[i - points] = BuildSpot(point);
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
    assert(index >= 0 && index < spotCount);
    return spots[index];
}

BuildSpot* Level::getSpot(const Vec2& worldPoint) {
    for (int i = 0; i < spotCount; ++i) {
        if (spots[i].getPosition().distance(worldPoint) <= 34.f) {
            return &spots[i];
        }
    }
    return nullptr;
}

bool Level::isLoaded() const {
    return loaded;
}

// Fit the map without stretching it. Clicks use the same view to find world coordinates.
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
