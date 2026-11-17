// Responsibility owner: Muhammad Asif (assignment, not authorship).
#include "Tower.hpp"
int Tower::aliveCount = 0;

// Range and damage are inspection values; this version only places towers.
Tower::Tower(Vec2 location, float displayRange, int displayDamage)
    : position(location), range(displayRange), damage(displayDamage) {
    aliveCount++;
}

Tower::~Tower() {
    aliveCount--;
}

Vec2 Tower::getPosition() const {
    return position;
}

float Tower::getRange() const {
    return range;
}

int Tower::getDamage() const {
    return damage;
}

int Tower::getAliveCount() {
    return aliveCount;
}
