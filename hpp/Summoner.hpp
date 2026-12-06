// Owner: Muhammad Al Kindi
#ifndef SUMMONER_HPP
#define SUMMONER_HPP
#include "Enemy.hpp"

// Creates a limited number of Goblins and hands ownership to the active level attempt.
class Summoner : public Enemy {
private:
    static constexpr int MAX_SUMMONS = 2;
    static constexpr float SUMMON_INTERVAL = 9.f;
    float summonTimer = 7.f;
    int summons = 0;

public:
    explicit Summoner(const Path& route);
    void draw(sf::RenderWindow& window, const Assets& assets) const override;
    Enemy* trySummon(float dt, bool roomAvailable) override;
};
#endif
