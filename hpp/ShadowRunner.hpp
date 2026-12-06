// Owner: Muhammad Al Kindi
#ifndef SHADOWRUNNER_HPP
#define SHADOWRUNNER_HPP
#include "Enemy.hpp"

// A fast enemy that pressures towers with a short time in range.
class ShadowRunner : public Enemy {
public:
    explicit ShadowRunner(const Path& route);
    void draw(sf::RenderWindow& window, const Assets& assets) const override;
};
#endif
