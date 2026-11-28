// Responsibility owner: Muhammad Asif (assignment, not authorship).
#include "CannonTower.hpp"
#include "Assets.hpp"

CannonTower::CannonTower(Vec2 position)
    : Tower(position, 110.f / MAP_SCALE, 50, 180, 1.8f, TOWER_CANNON) {
}

void CannonTower::draw(sf::RenderWindow& window, const Assets& assets) const {
    assets.unit(window, ART_CANNON_TOWER, {position.x, position.y}, 94.f);
}
