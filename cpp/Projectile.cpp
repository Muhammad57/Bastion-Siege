// Responsibility owner: Muhammad Al Kindi (assignment, not authorship).
#include "Projectile.hpp"
#include "Assets.hpp"
#include "Constants.hpp"
#include "Enemy.hpp"
#include <cmath>

Projectile::Projectile(Vec2 start, Enemy& enemy, int hitDamage, TowerType towerType)
    : position(start), target(&enemy), damage(hitDamage), type(towerType) {
    if (type == TOWER_CANNON) {
        splashRange = CANNON_SPLASH_RANGE;
    } else if (type == TOWER_FROST) {
        slowFraction = FROST_SLOW_FRACTION;
        slowSeconds = FROST_SLOW_SECONDS;
    }
}

void Projectile::setEffects(float splash, float slow, float duration) {
    splashRange = splash;
    slowFraction = slow;
    slowSeconds = duration;
}

Vec2 Projectile::aimPoint() const {
    return target->getPosition() + Vec2(0.f, -25.f);
}

bool Projectile::update(float dt, Enemy* const enemies[], int enemyCount) {
    if (impactTime > 0.f) {
        impactTime -= dt;
        return impactTime <= 0.f;
    }
    if (target == nullptr || target->getHealth() == 0) {
        return true;
    }
    float referenceSpeed = 430.f;
    if (type == TOWER_CANNON) {
        referenceSpeed = 330.f;
    } else if (type == TOWER_FROST) {
        referenceSpeed = 390.f;
    }
    const Vec2 direction = aimPoint() - position;
    const float distance = direction.length();
    const float step = referenceSpeed / MAP_SCALE * dt;
    if (distance <= step) {
        if (type == TOWER_ARCHER) {
            target->takeDamage(damage, type);
            return true;
        }

        position = target->getPosition();
        if (splashRange > 0.f) {
            // The active array contains each enemy once, including the direct target.
            for (int i = 0; i < enemyCount; ++i) {
                Enemy& enemy = *enemies[i];
                if (enemy.getHealth() > 0 && position.distance(enemy.getPosition()) <= splashRange) {
                    enemy.takeDamage(damage, type);
                    if (slowFraction > 0.f && enemy.getHealth() > 0) {
                        enemy.refreshFrostSlow(slowFraction, slowSeconds);
                    }
                }
            }
        } else {
            target->takeDamage(damage, type);
            if (target->getHealth() > 0) {
                target->refreshFrostSlow(slowFraction, slowSeconds);
            }
        }
        // An impact stores a position only, so it can outlive its target.
        target = nullptr;
        impactTime = 0.20f;
        return false;
    }
    position = position + direction * (step / distance);
    return false;
}

bool Projectile::isShowingImpact() const {
    return impactTime > 0.f;
}

bool Projectile::targets(const Enemy* enemy) const {
    return target == enemy;
}

void Projectile::draw(sf::RenderWindow& window, const Assets& assets) const {
    if (isShowingImpact()) {
        const ArtId art = type == TOWER_CANNON ? ART_CANNON_IMPACT : ART_FROST_IMPACT;
        const float height = type == TOWER_CANNON ? 70.f : 46.f;
        assets.unit(window, art, {position.x, position.y + height / 2.f}, height);
        return;
    }
    if (target == nullptr) {
        return;
    }
    const Vec2 direction = aimPoint() - position;
    ArtId art = ART_ARROW;
    float width = 40.f;
    if (type == TOWER_CANNON) {
        art = ART_CANNONBALL;
        width = 24.f;
    } else if (type == TOWER_FROST) {
        art = ART_FROST_BOLT;
    }
    assets.rotatingPicture(window, art, {position.x, position.y}, width,
                           sf::radians(std::atan2(direction.y, direction.x)));
}
