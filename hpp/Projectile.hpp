// Owner: Muhammad Asif
#ifndef PROJECTILE_HPP
#define PROJECTILE_HPP
#include <SFML/Graphics.hpp>
#include "Vec2.hpp"
#include "Constants.hpp"

class Assets;
class Enemy;

// Moves toward a borrowed enemy target and resolves damage on impact.
class Projectile {
private:
    Vec2 position;
    Enemy* target = nullptr; // Borrowed from PlayState.
    int damage = 0;
    TowerType type = TOWER_ARCHER;
    float impactTime = 0.f;
    bool arrowHit = false;
    float splashRange = 0.f;
    float slowFraction = 0.f;
    float slowSeconds = 0.f;

    Vec2 aimPoint() const;

public:
    Projectile();
    Projectile(Vec2 start, Enemy& enemy, int hitDamage, TowerType towerType = TOWER_ARCHER);
    void setEffects(float splash, float slow, float duration);
    bool update(float dt, Enemy* const enemies[] = nullptr, int enemyCount = 0);
    TowerType getType() const;
    bool isShowingImpact() const;
    bool didArrowHit() const;
    Vec2 getVisualPosition() const;
    bool targets(const Enemy* enemy) const;
    void draw(sf::RenderWindow& window, const Assets& assets) const;
};
#endif
