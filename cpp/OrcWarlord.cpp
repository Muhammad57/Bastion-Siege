// Responsibility owner: Wasay Ali (assignment, not authorship).
#include "OrcWarlord.hpp"
#include "Assets.hpp"

// Provisional boss values from the balancing handoff.
OrcWarlord::OrcWarlord(const Path& route)
    : Enemy(route, 28.f / MAP_SCALE, 1200, 0, 22, 2.3f) {
    configureBoss(0.15f, 200.f, 12.f);
}

void OrcWarlord::draw(sf::RenderWindow& window, const Assets& assets) const {
    assets.unit(window, ART_ORC_WARLORD, {position.x, position.y}, 122.f);
}
