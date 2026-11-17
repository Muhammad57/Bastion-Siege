// Responsibility owner: Muhammad Asif (assignment, not authorship).
#include "TowerFactory.hpp"
#include "ArcherTower.hpp"

Tower* TowerFactory::create(TowerType type, Vec2 position) {
    if (type == TOWER_ARCHER) {
        return new ArcherTower(position);
    }
    return nullptr;
}

int TowerFactory::getCost(TowerType type) {
    if (type == TOWER_ARCHER) {
        return 50;
    }
    return -1;
}
