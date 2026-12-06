// Owner: Wasay Ali
#include "Button.hpp"

Button::Button() : Button(0.f, 0.f, 0.f, 0.f) {
}

Button::Button(float x, float y, float width, float height)
    : bounds({x, y}, {width, height}) {
}

bool Button::contains(sf::Vector2f point) const {
    return bounds.contains(point);
}

const sf::FloatRect& Button::getBounds() const {
    return bounds;
}
