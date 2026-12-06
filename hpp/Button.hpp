// Owner: Wasay Ali
#ifndef BUTTON_HPP
#define BUTTON_HPP
#include <SFML/Graphics.hpp>

// Stores a screen region and checks whether the pointer is inside it.
class Button {
private:
    sf::FloatRect bounds;

public:
    Button();
    Button(float x, float y, float width, float height);
    bool contains(sf::Vector2f point) const;
    const sf::FloatRect& getBounds() const;
};
#endif
