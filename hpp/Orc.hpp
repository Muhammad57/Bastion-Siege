// Responsibility owner: Wasay Ali (assignment, not authorship).
#ifndef ORC_HPP
#define ORC_HPP
#include "Enemy.hpp"

class Orc : public Enemy {
public:
    explicit Orc(const Path& route);
    void draw(sf::RenderWindow& window, const Assets& assets) const override;
};
#endif
