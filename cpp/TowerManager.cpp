// Owner: Muhammad Asif
#include "TowerManager.hpp"
#include "TowerFactory.hpp"
#include <algorithm>
#include <cassert>

TowerManager::TowerManager() : TowerManager(MAX_TOWERS) {
}

TowerManager::TowerManager(int towerLimit)
    : towers{}, spots{}, count(0), activeLimit(std::clamp(towerLimit, 0, MAX_TOWERS)) {
}

TowerManager::~TowerManager() {
    for (int i = 0; i < count; i++) {
        spots[i]->setTower(nullptr);
        delete towers[i];
    }
}

bool TowerManager::place(TowerType type, BuildSpot& spot) {
    if (count >= activeLimit || spot.isOccupied()) {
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

// Rebuild the tower with its saved upgrades, health and targeting.
bool TowerManager::place(TowerType type, BuildSpot& spot, int branch, int tier,
                         int health, TargetMode targetMode) {
    if (!place(type, spot)) {
        return false;
    }
    Tower& tower = *spot.getTower();
    for (int currentTier = 1; currentTier < tier; ++currentTier) {
        tower.upgrade(branch);
    }
    tower.takeDamage(tower.getMaxHealth() - health);
    tower.setTargetMode(targetMode);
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
    assert(index >= 0 && index < count);
    return *towers[index];
}

void TowerManager::draw(sf::RenderWindow& window, const Assets& assets, bool healthBars) const {
    for (int i = 0; i < count; i++) {
        const Tower& tower = *towers[i];
        tower.draw(window, assets);
        if (healthBars && tower.getHealth() < tower.getMaxHealth()) {
            const Vec2 position = tower.getPosition();
            const float fill = float(tower.getHealth()) / tower.getMaxHealth();
            sf::RectangleShape healthBar({52.f * fill, 5.f});
            healthBar.setPosition({position.getX() - 26.f, position.getY() - 100.f});
            healthBar.setFillColor(sf::Color(232, 132, 50));
            window.draw(healthBar);
        }
    }
}
