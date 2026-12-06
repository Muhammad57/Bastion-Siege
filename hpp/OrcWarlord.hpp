// Owner: Muhammad Al Kindi
#ifndef ORCWARLORD_HPP
#define ORCWARLORD_HPP
#include "Enemy.hpp"

// The Green Valley boss, which can rally nearby enemies.
class OrcWarlord : public Enemy {
public:
    explicit OrcWarlord(const Path& route);
    void draw(sf::RenderWindow& window, const Assets& assets) const override;
};

#endif
