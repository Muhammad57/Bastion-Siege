// Owner: Muhammad Asif
#ifndef TOWERFACTORY_HPP
#define TOWERFACTORY_HPP
#include "Tower.hpp"

// Creates the chosen tower subclass and leaves ownership to the caller.
class TowerFactory {
public:
    static Tower* create(TowerType type, Vec2 position);
    static int getCost(TowerType type);
    static const char* getName(TowerType type);
};
#endif
