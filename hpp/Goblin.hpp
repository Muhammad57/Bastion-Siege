// Responsibility owner: Wasay Ali (assignment, not authorship).
#ifndef GOBLIN_HPP
#define GOBLIN_HPP
#include "Enemy.hpp"

class Goblin : public Enemy {
public:
    explicit Goblin(const Path& route, int goldReward = 10);
    void draw(sf::RenderWindow& window, const Assets& assets) const override;
};
#endif
