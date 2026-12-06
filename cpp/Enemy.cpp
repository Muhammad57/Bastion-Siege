// Owner: Muhammad Al Kindi
#include "Enemy.hpp"
#include "TowerManager.hpp"

Enemy::Enemy(const Path& route, float movementSpeed, int startingHealth, int goldReward,
             int attackDamage, float attackSeconds)
    : Entity(route.getPoint(0)), path(route), nextPoint(1), speed(movementSpeed),
      health(startingHealth), maxHealth(startingHealth), reward(goldReward),
      towerDamage(attackDamage), attackInterval(attackSeconds), arrived(route.getCount() < 2) {
}

Enemy::~Enemy() = default;

// Spend the frame movement across as many waypoints as it reaches.
void Enemy::update(float dt) {
    if (arrived || dt <= 0) {
        return;
    }
    poseTime -= dt;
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

void Enemy::setVisual(ArtId art, float height) {
    visualArt = art;
    visualHeight = height;
}

ArtId Enemy::getVisualArt() const {
    return visualArt;
}

float Enemy::getVisualHeight() const {
    return visualHeight;
}

int Enemy::getPoseFrame() const {
    if (poseTime > 0.f) {
        if (castingPose) {
            return 7;
        }
        return poseTime > 0.13f ? 3 : 4;
    }
    return int(progress / 12.f) % 3;
}

void Enemy::drawPose(sf::RenderWindow& window, const Assets& assets) const {
    assets.pose(window, visualArt, getPoseFrame(), {position.getX(), position.getY()}, visualHeight);
}

void Enemy::startCastPose() {
    castingPose = true;
    poseTime = 0.42f;
}

void Enemy::configureBoss(float resistance, float range, float interval) {
    physicalResistance = resistance;
    rallyRange = range;
    rallyInterval = interval;
}

bool Enemy::isBoss() const {
    return rallyRange > 0.f;
}

// A boss periodically speeds up nearby allies measured along the road.
bool Enemy::rallyNearby(float dt, Enemy* const enemies[], int count) {
    if (!isBoss()) {
        return false;
    }
    rallyTimer -= dt;
    if (rallyTimer > 0.f) {
        return false;
    }
    rallyTimer = rallyInterval;
    startCastPose();
    for (int i = 0; i < count; ++i) {
        Enemy& ally = *enemies[i];
        float distance = ally.progress - progress;
        if (&ally != this && distance > -rallyRange && distance < rallyRange) {
            ally.boostTime = 3.f;
        }
    }
    return true;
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

// Pick a tower in reach when this enemy is able to attack.
bool Enemy::attackTowers(float dt, TowerManager& towers) {
    if (towerDamage == 0 || health == 0 || arrived) {
        return false;
    }
    if (attackTimer > 0.f) {
        attackTimer -= dt;
    }
    if (attackTimer > 0.f) {
        return false;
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
        if (!castingPose || poseTime <= 0.f) {
            castingPose = false;
            poseTime = 0.26f;
        }
        attackTimer = attackInterval;
        return true;
    }
    return false;
}
