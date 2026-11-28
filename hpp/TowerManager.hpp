// Responsibility owner: Muhammad Asif (assignment, not authorship).
#ifndef TOWERMANAGER_HPP
#define TOWERMANAGER_HPP
#include "Tower.hpp"
#include "BuildSpot.hpp"

class TowerManager {
private:
    Tower* towers[MAX_TOWERS];
    BuildSpot* spots[MAX_TOWERS];
    int count;

public:
    TowerManager();
    ~TowerManager();
    bool place(TowerType type, BuildSpot& spot);
    bool remove(Tower* tower);
    int getCount() const;
    Tower& getTower(int index);
    void draw(sf::RenderWindow& window, const Assets& assets) const;
    TowerManager(const TowerManager&) = delete;
    TowerManager& operator=(const TowerManager&) = delete;
};
#endif
