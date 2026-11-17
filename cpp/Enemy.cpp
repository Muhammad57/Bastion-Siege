// Responsibility owner: Muhammad Asif (assignment, not authorship).
#include "Enemy.hpp"

int Enemy::aliveCount = 0;

Enemy::Enemy(const Path& route, float movementSpeed, int startingHealth)
    : Entity(route.getPoint(0)), path(route), nextPoint(1), speed(movementSpeed),
      health(startingHealth), arrived(route.getCount() < 2) {aliveCount++;}

Enemy::~Enemy() {
    aliveCount--;
}

void Enemy::update(float dt) {
    if (arrived || dt <= 0) {
        return;
    }
    float remainingDistance = speed * dt;
    // Carry unused movement around corners, even when one frame crosses several points.
    while (!arrived && remainingDistance > 0) {
        Vec2 target = path.getPoint(nextPoint);
        Vec2 direction = target - position;
        float distance = direction.length();
        if (distance <= remainingDistance) {
            position = target;
            remainingDistance -= distance;
            nextPoint++;
            if (nextPoint >= path.getCount()) {
                arrived = true;
            }
        } else {
            position = position + direction * (remainingDistance / distance);
            remainingDistance = 0;
        }
    }
}

bool Enemy::hasArrived() const {
    return arrived;
}

float Enemy::getSpeed() const {
    return speed;
}

int Enemy::getHealth() const {
    return health;
}

int Enemy::getAliveCount() {
    return aliveCount;
}
