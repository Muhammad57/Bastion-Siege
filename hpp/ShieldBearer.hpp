// Owner: Muhammad Al Kindi
#ifndef SHIELDBEARER_HPP
#define SHIELDBEARER_HPP
#include "Enemy.hpp"

// An enemy that reduces incoming physical damage.
class ShieldBearer : public Enemy {
public:
    explicit ShieldBearer(const Path& route);
    void draw(sf::RenderWindow& window, const Assets& assets) const override;
    void takeDamage(int amount, TowerType source = TOWER_ARCHER) override;
};
#endif
