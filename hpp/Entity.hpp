// Responsibility owner: Muhammad Al Kindi (assignment, not authorship).
#ifndef ENTITY_HPP
#define ENTITY_HPP
#include <SFML/Graphics.hpp>
#include "Vec2.hpp"

class Assets;

class Entity {
protected:
    Vec2 position;

public:
    explicit Entity(Vec2 startPosition);
    virtual ~Entity();
    Vec2 getPosition() const;
    virtual void update(float dt) = 0;
    virtual void draw(sf::RenderWindow& window, const Assets& assets) const = 0;
};
#endif
