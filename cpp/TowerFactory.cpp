// Responsibility owner: Muhammad Asif (assignment, not authorship).
#include "TowerFactory.hpp"
#include "ArcherTower.hpp"
#include "CannonTower.hpp"
#include "FrostTower.hpp"

Tower* TowerFactory::create(TowerType type, Vec2 position) {
    if (type == TOWER_ARCHER) {
        return new ArcherTower(position);
    }
    if (type == TOWER_CANNON) {
        return new CannonTower(position);
    }
    if (type == TOWER_FROST) {
        return new FrostTower(position);
    }
    return nullptr;
}

int TowerFactory::getCost(TowerType type) {
    if (type == TOWER_ARCHER) {
        return 50;
    }
    if (type == TOWER_CANNON) {
        return 100;
    }
    if (type == TOWER_FROST) {
        return 75;
    }
    return -1;
}

const char* TowerFactory::getName(TowerType type) {
    switch (type) {
        case TOWER_ARCHER: return "Archer";
        case TOWER_CANNON: return "Cannon";
        case TOWER_FROST: return "Frost";
        default: return "";
    }
}
