// Responsibility owner: Muhammad Asif (assignment, not authorship).
#include "ArcherTower.hpp"

ArcherTower::ArcherTower(Vec2 position) : Tower(position, 175, 30) {
}

void ArcherTower::draw(sf::RenderWindow& window) const {
    sf::RectangleShape base({32, 34});
    base.setOrigin({16, 17});
    base.setPosition({position.x, position.y});
    base.setFillColor(sf::Color(125, 110, 80));
    base.setOutlineThickness(2);
    base.setOutlineColor(sf::Color(26, 24, 21));
    window.draw(base);
    sf::CircleShape roof(25, 3);
    roof.setOrigin({25, 25});
    roof.setPosition({position.x, position.y - 12});
    roof.setFillColor(sf::Color(93, 44, 32));
    window.draw(roof);
    sf::RectangleShape bow({4, 24});
    bow.setOrigin({2, 12});
    bow.setPosition({position.x, position.y});
    bow.setFillColor(sf::Color(235, 190, 88));
    window.draw(bow);
}
