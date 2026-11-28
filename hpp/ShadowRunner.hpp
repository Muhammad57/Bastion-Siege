// Responsibility owner: Wasay Ali (assignment, not authorship).
#ifndef SHADOWRUNNER_HPP
#define SHADOWRUNNER_HPP
#include "Enemy.hpp"

class ShadowRunner : public Enemy {
public:
    explicit ShadowRunner(const Path& route);
    void draw(sf::RenderWindow& window, const Assets& assets) const override;
};
#endif
