// Owner: Muhammad Al Kindi
#include "Summoner.hpp"
#include "Assets.hpp"
#include "Goblin.hpp"

// Speed is converted from reference-view pixels per second.
Summoner::Summoner(const Path& route) : Enemy(route, 40.f / MAP_SCALE, 140, 25, 4, 1.8f) {
    setVisual(ART_SUMMONER, 69.f);
}

void Summoner::draw(sf::RenderWindow& window, const Assets& assets) const {
    drawPose(window, assets);
}

// Respect the cooldown, the per-enemy limit and the available space before allocating a Goblin.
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
    startCastPose();
    summonTimer = SUMMON_INTERVAL;
    return minion; // PlayState takes ownership.
}
