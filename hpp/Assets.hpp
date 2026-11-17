// Responsibility owner: Wasay Ali (assignment, not authorship).
#ifndef ASSETS_HPP
#define ASSETS_HPP
#include <SFML/Graphics.hpp>
#include <string>

class Assets {
private:
    sf::Font font;
    bool loaded;

public:
    Assets();
    bool isLoaded() const;
    void text(sf::RenderWindow& window, const std::string& words, float x, float y,
              unsigned int size = 22, sf::Color color = sf::Color(225, 212, 184)) const;
    void backdrop(sf::RenderWindow& window) const;
    Assets(const Assets&) = delete;
    Assets& operator=(const Assets&) = delete;
};
#endif
