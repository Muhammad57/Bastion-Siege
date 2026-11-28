// Responsibility owner: Muhammad Asif (assignment, not authorship).
#include "ArcherTower.hpp"
#include "Assets.hpp"

ArcherTower::ArcherTower(Vec2 position) : Tower(position, 125.f / MAP_SCALE, 18, 100, 0.6f, TOWER_ARCHER) {
}

void ArcherTower::draw(sf::RenderWindow& window, const Assets& assets) const {
    assets.unit(window, ART_ARCHER, {position.x, position.y}, 94.f);
}
