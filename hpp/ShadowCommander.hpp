// Responsibility owner: Wasay Ali (assignment, not authorship).
#ifndef SHADOWCOMMANDER_HPP
#define SHADOWCOMMANDER_HPP
#include "Enemy.hpp"

class ShadowCommander : public Enemy {
public:
    explicit ShadowCommander(const Path& route);
    void draw(sf::RenderWindow& window, const Assets& assets) const override;
};

#endif
