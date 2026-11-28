// Responsibility owner: Wasay Ali (assignment, not authorship).
#include "ShieldBearer.hpp"
#include "Assets.hpp"

// Temporary enemy trial balance: speed is in reference-view pixels per second.
ShieldBearer::ShieldBearer(const Path& route) : Enemy(route, 35.f / MAP_SCALE, 260, 30, 5, 1.6f) {
}

void ShieldBearer::draw(sf::RenderWindow& window, const Assets& assets) const {
    assets.unit(window, ART_SHIELD_BEARER, {position.x, position.y}, 74.f);
}

void ShieldBearer::takeDamage(int amount, TowerType source) {
    if (amount <= 0) {
        return;
    }
    // Temporary rule: block 40% of physical damage, rounded down.
    if (source == TOWER_ARCHER || source == TOWER_CANNON) {
        amount -= int(amount * 0.40);
    }
    Enemy::takeDamage(amount, source);
}
