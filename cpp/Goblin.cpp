// Responsibility owner: Wasay Ali (assignment, not authorship).
#include "Goblin.hpp"

Goblin::Goblin(const Path& route) : Enemy(route, 120, 40) {
}

void Goblin::draw(sf::RenderWindow& window) const {
    // Small green body and pointed ears distinguish the faster enemy.
    sf::CircleShape body(12, 6);
    body.setOrigin({12, 12});
    body.setPosition({position.x, position.y});
    body.setFillColor(sf::Color(116, 151, 66));
    body.setOutlineColor(sf::Color(32, 40, 23));
    body.setOutlineThickness(2);
    window.draw(body);
    for (int i = 0; i < 2; i++) {
        sf::CircleShape ear(6, 3);
        ear.setOrigin({6, 6});
        ear.setPosition({position.x - 11 + i * 22, position.y - 7});
        ear.setFillColor(sf::Color(116, 151, 66));
        window.draw(ear);
    }
}
