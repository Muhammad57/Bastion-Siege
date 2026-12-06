// Owner: Muhammad Asif
#include "CannonTower.hpp"
#include "Assets.hpp"

CannonTower::CannonTower() : CannonTower(Vec2()) {
}

CannonTower::CannonTower(Vec2 position)
    : Tower(position, 110.f / MAP_SCALE, 50, 180, 1.8f, TOWER_CANNON) {
}

void CannonTower::draw(sf::RenderWindow& window, const Assets& assets) const {
    drawPose(window, assets);
}
