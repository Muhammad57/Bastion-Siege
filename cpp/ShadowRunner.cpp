// Owner: Muhammad Al Kindi
#include "ShadowRunner.hpp"
#include "Assets.hpp"

// Speed is converted from reference-view pixels per second.
ShadowRunner::ShadowRunner(const Path& route) : Enemy(route, 160.f / MAP_SCALE, 75, 16) {
    setVisual(ART_SHADOW_RUNNER, 63.f);
}

void ShadowRunner::draw(sf::RenderWindow& window, const Assets& assets) const {
    drawPose(window, assets);
}
