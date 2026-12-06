// Owner: Muhammad Al Kindi
#include "ShieldBearer.hpp"
#include "Assets.hpp"

// Speed is converted from reference-view pixels per second.
ShieldBearer::ShieldBearer(const Path& route) : Enemy(route, 35.f / MAP_SCALE, 260, 30, 5, 1.6f) {
    setVisual(ART_SHIELD_BEARER, 74.f);
}

void ShieldBearer::draw(sf::RenderWindow& window, const Assets& assets) const {
    drawPose(window, assets);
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
