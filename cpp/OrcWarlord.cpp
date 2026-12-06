// Owner: Muhammad Al Kindi
#include "OrcWarlord.hpp"
#include "Assets.hpp"

// Provisional boss values from the balancing handoff.
OrcWarlord::OrcWarlord(const Path& route)
    : Enemy(route, 28.f / MAP_SCALE, 1200, 0, 22, 2.3f) {
    setVisual(ART_ORC_WARLORD, 122.f);
    configureBoss(0.15f, 200.f, 12.f);
}

void OrcWarlord::draw(sf::RenderWindow& window, const Assets& assets) const {
    drawPose(window, assets);
}
