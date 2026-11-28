// Responsibility owner: Muhammad Asif (assignment, not authorship).
#ifndef TOWERFACTORY_HPP
#define TOWERFACTORY_HPP
#include "Tower.hpp"

class TowerFactory {
public:
    static Tower* create(TowerType type, Vec2 position);
    static int getCost(TowerType type);
    static const char* getName(TowerType type);
};
#endif
