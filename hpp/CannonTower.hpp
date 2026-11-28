// Responsibility owner: Muhammad Asif (assignment, not authorship).
#ifndef CANNONTOWER_HPP
#define CANNONTOWER_HPP
#include "Tower.hpp"

class CannonTower : public Tower {
public:
    explicit CannonTower(Vec2 position);
    void draw(sf::RenderWindow& window, const Assets& assets) const override;
};
#endif
