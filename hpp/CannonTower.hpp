// Owner: Muhammad Asif
#ifndef CANNONTOWER_HPP
#define CANNONTOWER_HPP
#include "Tower.hpp"

// A heavier tower whose projectiles hit several enemies at once.
class CannonTower : public Tower {
public:
    CannonTower();
    explicit CannonTower(Vec2 position);
    void draw(sf::RenderWindow& window, const Assets& assets) const override;
};
#endif
