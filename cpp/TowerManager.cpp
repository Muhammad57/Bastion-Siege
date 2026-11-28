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
    tower->recordPurchase(TowerFactory::getCost(type));
    towers[count] = tower;
    spots[count] = &spot;
    count++;
    spot.setTower(tower);
    return true;
}

bool TowerManager::remove(Tower* tower) {
    for (int i = 0; i < count; ++i) {
        if (towers[i] == tower) {
            spots[i]->setTower(nullptr);
            delete towers[i];
            --count;
            towers[i] = towers[count];
            spots[i] = spots[count];
            towers[count] = nullptr;
            spots[count] = nullptr;
            return true;
        }
    }
    return false;
}

int TowerManager::getCount() const {
    return count;
}

Tower& TowerManager::getTower(int index) {
    return *towers[index];
}

void TowerManager::draw(sf::RenderWindow& window, const Assets& assets) const {
    for (int i = 0; i < count; i++) {
        const Tower& tower = *towers[i];
        tower.draw(window, assets);
        if (tower.getHealth() < tower.getMaxHealth()) {
            const Vec2 position = tower.getPosition();
            const float fill = float(tower.getHealth()) / tower.getMaxHealth();
            sf::RectangleShape healthBar({52.f * fill, 5.f});
            healthBar.setPosition({position.x - 26.f, position.y - 100.f});
            healthBar.setFillColor(sf::Color(232, 132, 50));
            window.draw(healthBar);
        }
    }
}
