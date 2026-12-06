// Owner: Muhammad Asif
#ifndef TOWERMANAGER_HPP
#define TOWERMANAGER_HPP
#include "Tower.hpp"
#include "BuildSpot.hpp"

// Owns placed towers and keeps their borrowed build-platform links in sync.
class TowerManager {
private:
    Tower* towers[MAX_TOWERS];
    BuildSpot* spots[MAX_TOWERS];
    int count;
    int activeLimit;

public:
    TowerManager();
    explicit TowerManager(int towerLimit);
    ~TowerManager();
    bool place(TowerType type, BuildSpot& spot);
    // Rebuild an owned tower from a wave snapshot without charging the player again.
    bool place(TowerType type, BuildSpot& spot, int branch, int tier, int health, TargetMode targetMode);
    bool remove(Tower* tower);
    int getCount() const;
    // Index must be within the current tower count.
    Tower& getTower(int index);
    void draw(sf::RenderWindow& window, const Assets& assets, bool healthBars = true) const;
    TowerManager(const TowerManager&) = delete;
    TowerManager& operator=(const TowerManager&) = delete;
};
#endif
