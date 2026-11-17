// Responsibility owner: Wasay Ali (assignment, not authorship).
#include "Level.hpp"
#include <cmath>

Level::Level(int levelNumber)
    : number(1), path(), spots(new BuildSpot[MAX_BUILD_SPOTS]), spotCount(8) {
    if (levelNumber == 2) {
        number = 2;
    }
    configure();
}

Level::~Level() {
    delete[] spots;
}

Level::Level(const Level& other) : Level(other.number) {
    *this = other;
}

Level& Level::operator=(const Level& other) {
    if (this == &other) {
        return *this;
    }
    number = other.number;
    path = other.path;
    spotCount = other.spotCount;
    for (int i = 0; i < spotCount; i++) {
        spots[i].setPosition(other.spots[i].getPosition());
        spots[i].setTower(nullptr); // a copied map never borrows another game's towers
    }
    return *this;
}

void Level::configure() {
    if (number == 1) {
        path.addPoint(Vec2(0, 220));
        path.addPoint(Vec2(330, 220));
        path.addPoint(Vec2(330, 460));
        path.addPoint(Vec2(690, 460));
        path.addPoint(Vec2(690, 270));
        path.addPoint(Vec2(1135, 270));
        Vec2 positions[] = {{160, 145}, {260, 310}, {410, 310}, {480, 535},
                            {610, 375}, {770, 375}, {900, 190}, {1050, 350}};
        for (int i = 0; i < spotCount; i++) {
            spots[i].setPosition(positions[i]);
        }
    } else {
        path.addPoint(Vec2(0, 490));
        path.addPoint(Vec2(250, 490));
        path.addPoint(Vec2(250, 210));
        path.addPoint(Vec2(570, 210));
        path.addPoint(Vec2(570, 470));
        path.addPoint(Vec2(900, 470));
        path.addPoint(Vec2(900, 270));
        path.addPoint(Vec2(1135, 270));
        Vec2 positions[] = {{150, 400}, {340, 385}, {400, 135}, {490, 300},
                            {650, 350}, {740, 540}, {820, 300}, {1030, 360}};
        for (int i = 0; i < spotCount; i++) {
            spots[i].setPosition(positions[i]);
        }
    }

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

void Level::draw(sf::RenderWindow& window) const {
    sf::RectangleShape ground({1280.f, 510.f});
    ground.setPosition({0, 90});
    if (number == 1) {
        ground.setFillColor(sf::Color(34, 49, 36));
    } else {
        ground.setFillColor(sf::Color(47, 48, 52));
    }
    window.draw(ground);
    for (int i = 0; i < 50; i++) {
        sf::CircleShape rock(3.f + i % 5, 5);
        rock.setPosition({float((i * 137 + 40) % 1250), float(110 + (i * 73) % 460)});
        if (number == 1) {
            rock.setFillColor(sf::Color(45, 62, 43));
        } else {
            rock.setFillColor(sf::Color(62, 62, 66));
        }
        window.draw(rock);
    }
    for (int i = 1; i < path.getCount(); i++) {
        Vec2 startPoint = path.getPoint(i - 1), endPoint = path.getPoint(i);
        sf::RectangleShape road({startPoint.distance(endPoint), 48.f});
        road.setOrigin({0, 24});
        road.setPosition({startPoint.x, startPoint.y});
        road.setRotation(
            sf::degrees(std::atan2(endPoint.y - startPoint.y, endPoint.x - startPoint.x) * 180.f /
                        3.14159265f));
        road.setFillColor(sf::Color(115, 94, 65));
        road.setOutlineThickness(3);
        road.setOutlineColor(sf::Color(69, 60, 45));
        window.draw(road);
        sf::CircleShape corner(24);
        corner.setOrigin({24, 24});
        corner.setPosition({startPoint.x, startPoint.y});
        corner.setFillColor(sf::Color(115, 94, 65));
        window.draw(corner);
    }
    for (int i = 0; i < spotCount; i++) {
        Vec2 spotPosition = spots[i].getPosition();
        sf::RectangleShape pad({46, 46});
        pad.setOrigin({23, 23});
        pad.setPosition({spotPosition.x, spotPosition.y});
        pad.setFillColor(sf::Color(53, 51, 42));
        pad.setOutlineThickness(2);
        pad.setOutlineColor(sf::Color(179, 145, 80));
        window.draw(pad);
        if (!spots[i].isOccupied()) {
            sf::RectangleShape mark({16, 2});
            mark.setFillColor(sf::Color(179, 145, 80));
            mark.setPosition({spotPosition.x - 8, spotPosition.y - 1});
            window.draw(mark);
            mark.setSize({2, 16});
            mark.setPosition({spotPosition.x - 1, spotPosition.y - 8});
            window.draw(mark);
        }
    }
    sf::RectangleShape keep({100, 95});
    keep.setPosition({1135, 210});
    keep.setFillColor(sf::Color(88, 83, 76));
    keep.setOutlineColor(sf::Color(154, 138, 108));
    keep.setOutlineThickness(3);
    window.draw(keep);
    for (int i = 0; i < 4; i++) {
        sf::RectangleShape battlement({16, 22});
        battlement.setPosition({1135.f + i * 28, 190});
        battlement.setFillColor(sf::Color(118, 108, 91));
        window.draw(battlement);
    }
    sf::RectangleShape gate({24, 42});
    gate.setPosition({1173, 263});
    gate.setFillColor(sf::Color(29, 23, 20));
    window.draw(gate);
}
