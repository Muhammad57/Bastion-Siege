// Owner: Muhammad Al Kindi
#include "Goblin.hpp"
#include "Assets.hpp"
#include "Constants.hpp"

Goblin::Goblin(const Path& route, int goldReward) : Enemy(route, 120.f / MAP_SCALE, 40, goldReward, 3, 1.3f) {
    setVisual(ART_GOBLIN, 52.f);
}

void Goblin::draw(sf::RenderWindow& window, const Assets& assets) const {
    drawPose(window, assets);
}
