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
    void configure();

public:
    explicit Level(int levelNumber);
    ~Level();
    Level(const Level& other);
    Level& operator=(const Level& other);
    const Path& getPath() const;
    int getNumber() const;
    int getSpotCount() const;
    BuildSpot& getSpot(int index);
    void draw(sf::RenderWindow& window) const;
};
#endif
