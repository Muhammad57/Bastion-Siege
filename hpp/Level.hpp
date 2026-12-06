// Owner: Wasay Ali
#ifndef LEVEL_HPP
#define LEVEL_HPP
#include <SFML/Graphics.hpp>
#include "Path.hpp"
#include "BuildSpot.hpp"

// Owns the map path and build platforms and maps world coordinates to the window.
class Level {
private:
    int number;
    Path path;
    BuildSpot* spots;
    int spotCount;
    bool configure();
    bool loaded;

public:
    Level();
    explicit Level(int levelNumber);
    ~Level();
    Level(const Level& other);
    // Assign map data before play. An occupied destination keeps its existing data.
    Level& operator=(const Level& other);
    const Path& getPath() const;
    int getNumber() const;
    int getSpotCount() const;
    // Indexed access is for existing pads. The index must be less than getSpotCount().
    BuildSpot& getSpot(int index);
    // A map click may miss every pad, in which case it returns nullptr.
    BuildSpot* getSpot(const Vec2& worldPoint);
    bool isLoaded() const;
    sf::View mapView(const sf::RenderWindow& window) const;
};
#endif
