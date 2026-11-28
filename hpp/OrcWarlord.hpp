// Responsibility owner: Wasay Ali (assignment, not authorship).
#ifndef ORCWARLORD_HPP
#define ORCWARLORD_HPP
#include "Enemy.hpp"

class OrcWarlord : public Enemy {
public:
    explicit OrcWarlord(const Path& route);
    void draw(sf::RenderWindow& window, const Assets& assets) const override;
};

#endif
