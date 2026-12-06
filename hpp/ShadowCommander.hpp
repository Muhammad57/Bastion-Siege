// Owner: Muhammad Al Kindi
#ifndef SHADOWCOMMANDER_HPP
#define SHADOWCOMMANDER_HPP
#include "Enemy.hpp"

// The Stone Pass boss, which rallies nearby enemies and resists physical damage.
class ShadowCommander : public Enemy {
public:
    explicit ShadowCommander(const Path& route);
    void draw(sf::RenderWindow& window, const Assets& assets) const override;
};

#endif
