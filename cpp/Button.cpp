// Responsibility owner: Wasay Ali (assignment, not authorship).
#include "ScreenGui.hpp"
#include "Button.hpp"
#include "Assets.hpp"

Button::Button(float x, float y, float width, float height, const std::string& caption)
    : bounds({x, y}, {width, height}), label(caption) {
}

bool Button::contains(sf::Vector2f point) const {
    return bounds.contains(point);
}

void Button::draw(sf::RenderWindow& window, const Assets& assets, bool enabled) const {
    drawButton(window, assets, bounds, label, enabled);
}

const sf::FloatRect& Button::getBounds() const {
    return bounds;
}
