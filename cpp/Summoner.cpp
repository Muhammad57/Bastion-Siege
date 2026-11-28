// Responsibility owner: Wasay Ali (assignment, not authorship).
#include "Summoner.hpp"
#include "Assets.hpp"
#include "Goblin.hpp"

// Temporary enemy trial balance: speed is in reference-view pixels per second.
Summoner::Summoner(const Path& route) : Enemy(route, 40.f / MAP_SCALE, 140, 25, 4, 1.8f) {
}

void Summoner::draw(sf::RenderWindow& window, const Assets& assets) const {
    assets.unit(window, ART_SUMMONER, {position.x, position.y}, 69.f);
}

Enemy* Summoner::trySummon(float dt, bool roomAvailable) {
    if (getHealth() == 0 || hasArrived() || summons == MAX_SUMMONS) {
        return nullptr;
    }
    if (summonTimer > 0.f) {
        summonTimer -= dt;
    }
    if (summonTimer > 0.f || !roomAvailable) {
        return nullptr;
    }
    Goblin* minion = new Goblin(getPath(), 0);
    placeSummonOnRoad(*minion);
    ++summons;
    summonTimer = SUMMON_INTERVAL;
    return minion; // PlayState takes ownership.
}
