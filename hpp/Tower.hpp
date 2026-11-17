// Responsibility owner: Muhammad Asif (assignment, not authorship).
#ifndef TOWER_HPP
#define TOWER_HPP
#include <SFML/Graphics.hpp>
#include "Vec2.hpp"
#include "Constants.hpp"

class Tower {
protected:
    Vec2 position;
    float range;
    int damage;
    static int aliveCount;

public:
    Tower(Vec2 location, float displayRange, int displayDamage);
    virtual ~Tower();
    Vec2 getPosition() const;
    float getRange() const;
    int getDamage() const;
    static int getAliveCount();
    virtual void draw(sf::RenderWindow& window) const = 0;
    Tower(const Tower&) = delete;
    Tower& operator=(const Tower&) = delete;
};
#endif
