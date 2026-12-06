// Owner: Muhammad Asif
#ifndef FROSTTOWER_HPP
#define FROSTTOWER_HPP
#include "Tower.hpp"

// A support tower that slows enemies hit by its projectiles.
class FrostTower : public Tower {
public:
    FrostTower();
    explicit FrostTower(Vec2 position);
    void draw(sf::RenderWindow& window, const Assets& assets) const override;
};
#endif
