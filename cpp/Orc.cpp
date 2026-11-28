// Responsibility owner: Wasay Ali (assignment, not authorship).
#include "Orc.hpp"
#include "Assets.hpp"
#include "Constants.hpp"

Orc::Orc(const Path& route) : Enemy(route, 60.f / MAP_SCALE, 120, 20, 8, 1.5f) {
}

void Orc::draw(sf::RenderWindow& window, const Assets& assets) const {
    assets.unit(window, ART_ORC, {position.x, position.y}, 68.f);
}
