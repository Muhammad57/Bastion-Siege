// Owner: Muhammad Al Kindi
#include "ShadowCommander.hpp"
#include "Assets.hpp"

// The Commander moves faster and resists more physical damage than the Warlord.
constexpr int COMMANDER_HP = 1075;

// Other boss values follow the provisional balancing handoff.
ShadowCommander::ShadowCommander(const Path& route)
    : Enemy(route, 38.f / MAP_SCALE, COMMANDER_HP, 0, 18, 2.0f) {
    setVisual(ART_SHADOW_COMMANDER, 122.f);
    configureBoss(0.25f, 240.f, 10.f);
}

void ShadowCommander::draw(sf::RenderWindow& window, const Assets& assets) const {
    drawPose(window, assets);
}
