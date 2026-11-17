// Responsibility owner: Muhammad Asif (assignment, not authorship).
#include "TowerManager.hpp"
#include "TowerFactory.hpp"

TowerManager::TowerManager() : towers{}, spots{}, count(0) {
}

TowerManager::~TowerManager() {
    for (int i = 0; i < count; i++) {
        spots[i]->setTower(nullptr);
        delete towers[i];
    }
}

bool TowerManager::place(TowerType type, BuildSpot& spot) {
    if (count >= MAX_TOWERS || spot.isOccupied()) {
        return false;
    }
    Tower* tower = TowerFactory::create(type, spot.getPosition());
    if (!tower) {
        return false;
    }
    towers[count] = tower;
    spots[count] = &spot;
    count++;
    spot.setTower(tower);
    return true;
}

int TowerManager::getCount() const {
    return count;
}

void TowerManager::draw(sf::RenderWindow& window) const {
    for (int i = 0; i < count; i++) {
        towers[i]->draw(window);
    }
}
