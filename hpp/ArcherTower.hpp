// Responsibility owner: Muhammad Asif (assignment, not authorship).
#ifndef ARCHERTOWER_HPP
#define ARCHERTOWER_HPP
#include "Tower.hpp"

class ArcherTower : public Tower {
public:
    explicit ArcherTower(Vec2 position);
    void draw(sf::RenderWindow& window, const Assets& assets) const override;
};
#endif
