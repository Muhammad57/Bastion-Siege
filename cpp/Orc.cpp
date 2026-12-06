// Owner: Muhammad Al Kindi
#include "Orc.hpp"
#include "Assets.hpp"
#include "Constants.hpp"

Orc::Orc(const Path& route) : Enemy(route, 60.f / MAP_SCALE, 120, 20, 8, 1.5f) {
    setVisual(ART_ORC, 68.f);
}

void Orc::draw(sf::RenderWindow& window, const Assets& assets) const {
    drawPose(window, assets);
}
