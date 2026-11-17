// Responsibility owner: Wasay Ali (assignment, not authorship).
#ifndef GOBLIN_HPP
#define GOBLIN_HPP
#include "Enemy.hpp"

class Goblin : public Enemy {
public:
    explicit Goblin(const Path& route);
    void draw(sf::RenderWindow& window) const override;
};
#endif
