// Responsibility owner: Wasay Ali (assignment, not authorship).
#ifndef LEVEL_HPP
#define LEVEL_HPP
#include <SFML/Graphics.hpp>
#include "Path.hpp"
#include "BuildSpot.hpp"

class Level {
private:
    int number;
    Path path;
    BuildSpot* spots;
    int spotCount;
    bool configure();
    bool loaded;

public:
    explicit Level(int levelNumber);
    ~Level();
    Level(const Level& other);
    // Assign map data before play. An occupied destination keeps its existing data.
    Level& operator=(const Level& other);
    const Path& getPath() const;
    int getNumber() const;
    int getSpotCount() const;
    BuildSpot& getSpot(int index);
    bool isLoaded() const;
    sf::View mapView(const sf::RenderWindow& window) const;
    void drawDebug(sf::RenderWindow& window) const;
};
#endif
