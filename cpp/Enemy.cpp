// Responsibility owner: Muhammad Asif (assignment, not authorship).
#include "Enemy.hpp"
#include "TowerManager.hpp"

int Enemy::aliveCount = 0;

Enemy::Enemy(const Path& route, float movementSpeed, int startingHealth, int goldReward,
             int attackDamage, float attackSeconds)
    : Entity(route.getPoint(0)), path(route), nextPoint(1), speed(movementSpeed),
      health(startingHealth), maxHealth(startingHealth), reward(goldReward),
      towerDamage(attackDamage), attackInterval(attackSeconds), arrived(route.getCount() < 2) {
    ++aliveCount;
}

Enemy::~Enemy() {
    aliveCount--;
}

void Enemy::update(float dt) {
    if (arrived || dt <= 0) {
        return;
    }
    // Account for effects that expire during this frame.
    const float boostedSeconds = boostTime < dt ? boostTime : dt;
    boostTime -= boostedSeconds;
    const float slowedSeconds = slowTime < dt ? slowTime : dt;
    slowTime -= slowedSeconds;
    const float combinedSeconds = boostedSeconds < slowedSeconds ? boostedSeconds : slowedSeconds;
    const float boost = 0.15f * (boostedSeconds - combinedSeconds * slowFraction);
    float remainingDistance = speed * (dt - slowedSeconds * slowFraction + boost);
    // Carry unused movement around corners, even when one frame crosses several points.
    while (!arrived && remainingDistance > 0) {
        Vec2 target = path.getPoint(nextPoint);
        Vec2 direction = target - position;
        float distance = direction.length();
        if (distance <= remainingDistance) {
            position = target;
            remainingDistance -= distance;
            progress += distance;
            nextPoint++;
            if (nextPoint >= path.getCount()) {
                arrived = true;
            }
        } else {
            position = position + direction * (remainingDistance / distance);
            progress += remainingDistance;
            remainingDistance = 0;
        }
    }
}

bool Enemy::hasArrived() const {
    return arrived;
}

void Enemy::configureBoss(float resistance, float range, float interval) {
    physicalResistance = resistance;
    rallyRange = range;
    rallyInterval = interval;
}

bool Enemy::isBoss() const {
    return rallyRange > 0.f;
}

void Enemy::rallyNearby(float dt, Enemy* const enemies[], int count) {
    if (!isBoss()) {
        return;
    }
    rallyTimer -= dt;
    if (rallyTimer > 0.f) {
        return;
    }
    rallyTimer = rallyInterval;
    for (int i = 0; i < count; ++i) {
        Enemy& ally = *enemies[i];
        float distance = ally.progress - progress;
        if (&ally != this && distance > -rallyRange && distance < rallyRange) {
            ally.boostTime = 3.f;
        }
    }
}

float Enemy::getSpeed() const {
    return speed;
}

int Enemy::getHealth() const {
    return health;
}

int Enemy::getMaxHealth() const {
    return maxHealth;
}

int Enemy::getReward() const {
    return reward;
}

float Enemy::getProgress() const {
    return progress;
}

void Enemy::takeDamage(int amount, TowerType source) {
    if (amount > 0 && (source == TOWER_ARCHER || source == TOWER_CANNON)) {
        amount -= int(amount * physicalResistance);
    }
    if (amount >= health) {
        health = 0;
    } else if (amount > 0) {
        health -= amount;
    }
}

const Path& Enemy::getPath() const {
    return path;
}

void Enemy::placeSummonOnRoad(Enemy& summon) const {
    summon.position = position;
    summon.nextPoint = nextPoint;
    summon.progress = progress;
}

Enemy* Enemy::trySummon(float, bool) {
    return nullptr;
}

void Enemy::refreshFrostSlow(float fraction, float seconds) {
    if (isBoss()) {
        fraction *= 0.5f;
    }
    // Refresh same-strength slows and replace weaker ones. Weaker hits cannot overwrite a stronger slow.
    if (slowTime <= 0.f || fraction >= slowFraction) {
        slowFraction = fraction;
        slowTime = seconds;
    }
}

void Enemy::attackTowers(float dt, TowerManager& towers) {
    if (towerDamage == 0 || health == 0 || arrived) {
        return;
    }
    if (attackTimer > 0.f) {
        attackTimer -= dt;
    }
    if (attackTimer > 0.f) {
        return;
    }
    // The candidate model used 62 units on a half-size map.
    float nearestDistance = 124.f;
    Tower* nearest = nullptr;
    for (int i = 0; i < towers.getCount(); ++i) {
        Tower& tower = towers.getTower(i);
        const float distance = position.distance(tower.getPosition());
        if (tower.getHealth() > 0 && distance <= nearestDistance) {
            nearestDistance = distance;
            nearest = &tower;
        }
    }
    if (nearest != nullptr) {
        nearest->takeDamage(towerDamage);
        attackTimer = attackInterval;
    }
}

int Enemy::getAliveCount() {
    return aliveCount;
}
