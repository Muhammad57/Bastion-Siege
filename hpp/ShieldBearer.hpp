// Responsibility owner: Wasay Ali (assignment, not authorship).
#ifndef SHIELDBEARER_HPP
#define SHIELDBEARER_HPP
#include "Enemy.hpp"

class ShieldBearer : public Enemy {
public:
    explicit ShieldBearer(const Path& route);
    void draw(sf::RenderWindow& window, const Assets& assets) const override;
    void takeDamage(int amount, TowerType source = TOWER_ARCHER) override;
};
#endif
