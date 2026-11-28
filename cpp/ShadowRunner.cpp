// Responsibility owner: Wasay Ali (assignment, not authorship).
#include "ShadowRunner.hpp"
#include "Assets.hpp"

// Temporary enemy trial balance: speed is in reference-view pixels per second.
ShadowRunner::ShadowRunner(const Path& route) : Enemy(route, 160.f / MAP_SCALE, 75, 16) {
}

void ShadowRunner::draw(sf::RenderWindow& window, const Assets& assets) const {
    assets.unit(window, ART_SHADOW_RUNNER, {position.x, position.y}, 63.f);
}
