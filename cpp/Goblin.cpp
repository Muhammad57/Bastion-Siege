// Responsibility owner: Wasay Ali (assignment, not authorship).
#include "Goblin.hpp"
#include "Assets.hpp"
#include "Constants.hpp"

Goblin::Goblin(const Path& route, int goldReward) : Enemy(route, 120.f / MAP_SCALE, 40, goldReward, 3, 1.3f) {
}

void Goblin::draw(sf::RenderWindow& window, const Assets& assets) const {
    assets.unit(window, ART_GOBLIN, {position.x, position.y}, 52.f);
}
