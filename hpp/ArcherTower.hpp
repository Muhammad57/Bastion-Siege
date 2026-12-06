// Owner: Muhammad Asif
#ifndef ARCHERTOWER_HPP
#define ARCHERTOWER_HPP
#include "Tower.hpp"

// An inexpensive tower with fast, single-target shots.
class ArcherTower : public Tower {
public:
    ArcherTower();
    explicit ArcherTower(Vec2 position);
    void draw(sf::RenderWindow& window, const Assets& assets) const override;
};
#endif
