// Responsibility owner: Muhammad Asif (assignment, not authorship).
#ifndef FROSTTOWER_HPP
#define FROSTTOWER_HPP
#include "Tower.hpp"

class FrostTower : public Tower {
public:
    explicit FrostTower(Vec2 position);
    void draw(sf::RenderWindow& window, const Assets& assets) const override;
};
#endif
