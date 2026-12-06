// Owner: Wasay Ali
#ifndef BUILDSPOT_HPP
#define BUILDSPOT_HPP
#include "Vec2.hpp"
class Tower;

// A level-owned platform that refers to its current tower without owning it.
class BuildSpot {
private:
    Vec2 position;
    Tower* tower; // borrowed from TowerManager
public:
    BuildSpot();
    explicit BuildSpot(const Vec2& center);
    void setPosition(Vec2 value);
    Vec2 getPosition() const;
    bool isOccupied() const;
    Tower* getTower() const;
    void setTower(Tower* value);
};
#endif
