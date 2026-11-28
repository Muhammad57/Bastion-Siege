// Responsibility owner: Wasay Ali (assignment, not authorship).
#ifndef BUTTON_HPP
#define BUTTON_HPP
#include <SFML/Graphics.hpp>
#include <string>
class Assets;

class Button {
private:
    sf::FloatRect bounds;
    std::string label;

public:
    Button(float x, float y, float width, float height, const std::string& caption);
    bool contains(sf::Vector2f point) const;
    void draw(sf::RenderWindow& window, const Assets& assets, bool enabled = true) const;
    const sf::FloatRect& getBounds() const;
};
#endif
