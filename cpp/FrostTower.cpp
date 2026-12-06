// Owner: Muhammad Asif
#include "FrostTower.hpp"
#include "Assets.hpp"

FrostTower::FrostTower() : FrostTower(Vec2()) {
}

FrostTower::FrostTower(Vec2 position)
    : Tower(position, 115.f / MAP_SCALE, 8, 120, 1.2f, TOWER_FROST) {
}

void FrostTower::draw(sf::RenderWindow& window, const Assets& assets) const {
    drawPose(window, assets);
}
