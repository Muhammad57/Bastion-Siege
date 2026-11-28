// Responsibility owner: Wasay Ali (assignment, not authorship).
#include "ShadowCommander.hpp"
#include "Assets.hpp"

// Temporary campaign HP is close to 60% of the handoff's 1900 HP candidate.
constexpr int COMMANDER_HP = 1150;

// Other boss values follow the provisional balancing handoff.
ShadowCommander::ShadowCommander(const Path& route)
    : Enemy(route, 38.f / MAP_SCALE, COMMANDER_HP, 0, 18, 2.0f) {
    configureBoss(0.25f, 240.f, 10.f);
}

void ShadowCommander::draw(sf::RenderWindow& window, const Assets& assets) const {
    assets.unit(window, ART_SHADOW_COMMANDER, {position.x, position.y}, 122.f);
}
