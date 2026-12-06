// Owner: Muhammad Asif
#include "ArcherTower.hpp"
#include "Assets.hpp"

ArcherTower::ArcherTower() : ArcherTower(Vec2()) {
}

ArcherTower::ArcherTower(Vec2 position) : Tower(position, 125.f / MAP_SCALE, 18, 100, 0.6f, TOWER_ARCHER) {
}

void ArcherTower::draw(sf::RenderWindow& window, const Assets& assets) const {
    drawPose(window, assets);
}
