// Responsibility owner: Muhammad Asif (assignment, not authorship).
#include "FrostTower.hpp"
#include "Assets.hpp"

FrostTower::FrostTower(Vec2 position)
    : Tower(position, 115.f / MAP_SCALE, 8, 120, 1.2f, TOWER_FROST) {
}

void FrostTower::draw(sf::RenderWindow& window, const Assets& assets) const {
    assets.unit(window, ART_FROST_TOWER, {position.x, position.y}, 94.f);
}
