// Responsibility owner: Wasay Ali (assignment, not authorship).
#include "Assets.hpp"
#include <cstdlib>
#include <fstream>
#include <iostream>

Assets::Assets() : loaded(false) {
    // Used installed Windows fonts.
    const char* root = std::getenv("WINDIR");
    std::string directory = "C:/Windows";
    if (root != nullptr) {
        directory = root;
    }
    const char* names[] = {"georgia.ttf", "arial.ttf", "segoeui.ttf"};
    for (int i = 0; i < 3 && !loaded; i++) {
        std::string path = directory + "/Fonts/" + names[i];
        std::ifstream file(path, std::ios::binary);
        if (file) {
            loaded = font.openFromFile(path);
        }
    }
    if (!loaded) {
        std::cerr << "No supported Windows font found. Install Georgia, Arial or Segoe UI.\n";
    }
}

bool Assets::isLoaded() const {
    return loaded;
}

void Assets::text(sf::RenderWindow& window, const std::string& words, float x, float y,
                  unsigned int size, sf::Color color) const {
    if (!loaded) {
        return;
    }
    sf::Text label(font, words, size);
    label.setPosition({x, y});
    label.setFillColor(color);
    window.draw(label);
}

void Assets::backdrop(sf::RenderWindow& window) const {
    window.clear(sf::Color(20, 17, 15));
    for (int row = 0; row < 10; row++) {
        for (int col = 0; col < 12; col++) {
            sf::RectangleShape stone({118.f, 68.f});
            stone.setPosition({col * 122.f - (row % 2) * 60.f, row * 72.f});
            int shade = 25 + (row + col) % 3 * 3;
            stone.setFillColor(sf::Color(shade, shade - 3, shade - 5));
            window.draw(stone);
        }
    }
    sf::RectangleShape line({1120.f, 2.f});
    line.setFillColor(sf::Color(140, 106, 59));
    line.setPosition({80.f, 165.f});
    window.draw(line);
    line.setPosition({80.f, 650.f});
    window.draw(line);
    text(window, "GROUP XIII  /  BASTION SIEGE", 80, 675, 16, sf::Color(155, 139, 115));
}
