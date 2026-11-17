// Responsibility owner: Wasay Ali (assignment, not authorship).
#include "Orc.hpp"

Orc::Orc(const Path& route) : Enemy(route, 60, 120) {
}

void Orc::draw(sf::RenderWindow& window) const {
    // A larger body and armour distinguish the slower, higher-health enemy.
    sf::RectangleShape body({32, 32});
    body.setOrigin({16, 16});
    body.setPosition({position.x, position.y});
    body.setFillColor(sf::Color(91, 111, 64));
    body.setOutlineColor(sf::Color(30, 35, 25));
    body.setOutlineThickness(2);
    window.draw(body);
    sf::RectangleShape armour({26, 12});
    armour.setOrigin({13, 6});
    armour.setPosition({position.x, position.y + 7});
    armour.setFillColor(sf::Color(119, 100, 80));
    window.draw(armour);
}
