// Responsibility owner: Muhammad Asif (assignment, not authorship).
#include "Tower.hpp"
#include "Enemy.hpp"
#include <algorithm>
int Tower::aliveCount = 0;

Tower::Tower(Vec2 location, float attackRange, int baseDamage, int maxHealth, float interval,
             TowerType towerType)
    : position(location), range(attackRange), damage(baseDamage), health(maxHealth),
      fireInterval(interval), type(towerType), maxHealth(maxHealth) {
    if (type == TOWER_CANNON) {
        splashRange = CANNON_SPLASH_RANGE;
    } else if (type == TOWER_FROST) {
        slowFraction = FROST_SLOW_FRACTION;
        slowSeconds = FROST_SLOW_SECONDS;
    }
    aliveCount++;
}

Tower::~Tower() {
    aliveCount--;
}

TowerType Tower::getType() const {
    return type;
}

Vec2 Tower::getPosition() const {
    return position;
}

float Tower::getRange() const {
    return range;
}

TargetMode Tower::getTargetMode() const {
    return targetMode;
}

void Tower::setTargetMode(TargetMode mode) {
    targetMode = mode;
}

void Tower::cycleTargetMode() {
    if (targetMode == TARGET_WEAKEST) {
        targetMode = TARGET_FIRST;
    } else {
        targetMode = TargetMode(targetMode + 1);
    }
}

const char* Tower::getTargetModeName() const {
    const char* names[] = {"First", "Last", "Strongest", "Weakest"};
    return names[targetMode];
}

bool Tower::prefers(const Enemy& candidate, const Enemy& current) const {
    if (targetMode == TARGET_LAST) {
        return candidate.getProgress() < current.getProgress();
    }
    if (candidate.getHealth() != current.getHealth()) {
        if (targetMode == TARGET_STRONGEST) {
            return candidate.getHealth() > current.getHealth();
        }
        if (targetMode == TARGET_WEAKEST) {
            return candidate.getHealth() < current.getHealth();
        }
    }
    return candidate.getProgress() > current.getProgress();
}

int Tower::getDamage() const {
    return damage;
}

int Tower::getHealth() const {
    return health;
}

float Tower::getFireInterval() const {
    return fireInterval;
}

float Tower::getEffectiveInterval() const {
    const float rate = 0.5f + 0.5f * float(health) / maxHealth;
    return fireInterval / rate;
}

int Tower::getMaxHealth() const {
    return maxHealth;
}

int Tower::getTier() const {
    return tier;
}

int Tower::getBranch() const {
    return branch;
}

float Tower::getSplashRange() const {
    return splashRange;
}

float Tower::getSlowFraction() const {
    return slowFraction;
}

float Tower::getSlowSeconds() const {
    return slowSeconds;
}

void Tower::recordPurchase(int cost) {
    investedGold = cost;
}

int Tower::getSellRefund() const {
    // Candidate economy: half the purchase and upgrade investment, rounded down.
    return investedGold / 2;
}

int Tower::getRepairCost() const {
    if (health <= 0 || health == maxHealth) {
        return -1;
    }
    constexpr int costs[] = {20, 30, 25};
    return costs[type];
}

void Tower::repair() {
    if (getRepairCost() >= 0) {
        health = std::min(maxHealth, health + maxHealth / 2);
    }
}

void Tower::takeDamage(int amount) {
    if (amount > 0) {
        health = amount >= health ? 0 : health - amount;
    }
}

const char* Tower::getUpgradeName(int choice) const {
    static const char* const names[][2] = {
        {"Rapid Fire", "Heavy Arrows"},
        {"Explosive Barrage", "Siege Cannon"},
        {"Deep Freeze", "Frost Nova"}
    };
    if (choice < 1 || choice > 2) {
        return "";
    }
    return names[type][choice - 1];
}

int Tower::getUpgradeCost(int choice) const {
    if (choice < 1 || choice > 2 || tier == 3 || health <= 0 ||
        (branch != 0 && branch != choice)) {
        return -1;
    }
    // Candidate prices for level 2 and level 3, shared by each tower's two branches.
    constexpr int costs[][2] = {{60, 95}, {90, 140}, {75, 115}};
    return costs[type][tier - 1];
}

void Tower::upgrade(int choice) {
    const int cost = getUpgradeCost(choice);
    if (cost < 0) {
        return;
    }
    investedGold += cost;
    branch = choice;
    ++tier;
    const int levelIndex = tier - 2;

    // The two values in each array are the provisional tier 2 and tier 3 stats.
    if (type == TOWER_ARCHER && branch == 1) {
        const float intervals[] = {0.45f, 0.32f};
        fireInterval = intervals[levelIndex];
    } else if (type == TOWER_ARCHER) {
        const int damageValues[] = {27, 38};
        const float intervals[] = {0.65f, 0.70f};
        damage = damageValues[levelIndex];
        fireInterval = intervals[levelIndex];
    } else if (type == TOWER_CANNON && branch == 1) {
        const int damageValues[] = {60, 68};
        const float intervals[] = {1.5f, 1.2f};
        const float radii[] = {65.f, 75.f};
        damage = damageValues[levelIndex];
        fireInterval = intervals[levelIndex];
        splashRange = radii[levelIndex] / MAP_SCALE;
    } else if (type == TOWER_CANNON) {
        const int damageValues[] = {80, 115};
        const float intervals[] = {2.0f, 2.2f};
        const float radii[] = {55.f, 60.f};
        damage = damageValues[levelIndex];
        fireInterval = intervals[levelIndex];
        splashRange = radii[levelIndex] / MAP_SCALE;
    } else {
        const int damageValues[] = {10, 12};
        damage = damageValues[levelIndex];
        if (branch == 1) {
            const float slowStrengths[] = {0.50f, 0.60f};
            const float slowDurations[] = {2.5f, 3.f};
            slowFraction = slowStrengths[levelIndex];
            slowSeconds = slowDurations[levelIndex];
        } else {
            const float radii[] = {25.f, 45.f};
            splashRange = radii[levelIndex] / MAP_SCALE;
            slowFraction = 0.35f;
        }
    }
}

void Tower::updateCooldown(float dt) {
    if (cooldown > 0.f) {
        cooldown -= dt * (fireInterval / getEffectiveInterval());
    }
}

bool Tower::canFire() const {
    return cooldown <= 0.f;
}

void Tower::resetCooldown() {
    cooldown = fireInterval;
}

void Tower::readyForWave() {
    cooldown = 0.f;
}

int Tower::getAliveCount() {
    return aliveCount;
}
