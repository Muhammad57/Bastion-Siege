// Responsibility owner: Muhammad Asif (assignment, not authorship).
#ifndef BUILDSPOT_HPP
#define BUILDSPOT_HPP
#include "Vec2.hpp"
class Tower;

class BuildSpot {
private:
    Vec2 position;
    Tower* tower; // borrowed from TowerManager
public:
    BuildSpot();
    void setPosition(Vec2 value);
    Vec2 getPosition() const;
    bool isOccupied() const;
    Tower* getTower() const;
    void setTower(Tower* value);
};
#endif
