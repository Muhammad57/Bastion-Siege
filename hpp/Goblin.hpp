// Owner: Muhammad Al Kindi
#ifndef GOBLIN_HPP
#define GOBLIN_HPP
#include "Enemy.hpp"

// A fast, weak enemy that can also be spawned by a Summoner.
class Goblin : public Enemy {
public:
    explicit Goblin(const Path& route, int goldReward = 10);
    void draw(sf::RenderWindow& window, const Assets& assets) const override;
};
#endif
