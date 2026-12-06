// Owner: Muhammad Al Kindi
#ifndef ORC_HPP
#define ORC_HPP
#include "Enemy.hpp"

// A slower enemy with more health and stronger attacks than a Goblin.
class Orc : public Enemy {
public:
    explicit Orc(const Path& route);
    void draw(sf::RenderWindow& window, const Assets& assets) const override;
};
#endif
