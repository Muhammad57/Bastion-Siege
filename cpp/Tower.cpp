// Owner: Muhammad Asif
#include "Tower.hpp"
#include "Assets.hpp"
#include "Enemy.hpp"
#include <algorithm>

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
}

Tower::~Tower() = default;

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
    if (cost < 0 || !previewUpgrade(choice, damage, fireInterval, splashRange, slowFraction, slowSeconds)) {
        return;
    }
    investedGold += cost;
    branch = choice;
    ++tier;
}

// Calculate the next tier using the same values for the preview and purchase.
bool Tower::previewUpgrade(int choice, int& nextDamage, float& nextInterval,
                           float& nextSplash, float& nextSlow, float& nextSlowSeconds) const {
    if (getUpgradeCost(choice) < 0) {
        return false;
    }
    nextDamage = damage;
    nextInterval = fireInterval;
    nextSplash = splashRange;
    nextSlow = slowFraction;
    nextSlowSeconds = slowSeconds;
    const int levelIndex = tier - 1;
    // The two values in each array are the provisional tier 2 and tier 3 stats.
    if (type == TOWER_ARCHER && choice == 1) {
        const float intervals[] = {0.45f, 0.32f};
        nextInterval = intervals[levelIndex];
    } else if (type == TOWER_ARCHER) {
        const int damageValues[] = {27, 38};
        const float intervals[] = {0.65f, 0.70f};
        nextDamage = damageValues[levelIndex];
        nextInterval = intervals[levelIndex];
    } else if (type == TOWER_CANNON && choice == 1) {
        const int damageValues[] = {60, 68};
        const float intervals[] = {1.5f, 1.2f};
        const float radii[] = {65.f, 75.f};
        nextDamage = damageValues[levelIndex];
        nextInterval = intervals[levelIndex];
        nextSplash = radii[levelIndex] / MAP_SCALE;
    } else if (type == TOWER_CANNON) {
        const int damageValues[] = {80, 115};
        const float intervals[] = {2.0f, 2.2f};
        const float radii[] = {55.f, 60.f};
        nextDamage = damageValues[levelIndex];
        nextInterval = intervals[levelIndex];
        nextSplash = radii[levelIndex] / MAP_SCALE;
    } else {
        const int damageValues[] = {10, 12};
        nextDamage = damageValues[levelIndex];
        if (choice == 1) {
            const float slowStrengths[] = {0.50f, 0.60f};
            const float slowDurations[] = {2.5f, 3.f};
            nextSlow = slowStrengths[levelIndex];
            nextSlowSeconds = slowDurations[levelIndex];
        } else {
            const float radii[] = {25.f, 45.f};
            nextSplash = radii[levelIndex] / MAP_SCALE;
            nextSlow = 0.35f;
        }
    }
    return true;
}

void Tower::updateCooldown(float dt) {
    poseTime -= dt;
    if (cooldown > 0.f) {
        cooldown -= dt * (fireInterval / getEffectiveInterval());
    }
}

int Tower::getPoseFrame() const {
    if (poseTime > 0.12f) {
        return 1;
    }
    if (poseTime > 0.f) {
        return 2;
    }
    return 0;
}

void Tower::drawPose(sf::RenderWindow& window, const Assets& assets) const {
    const float height = getPoseFrame() == 1 ? 97.f : 94.f;
    assets.unit(window, Assets::towerArt(type, tier), {position.getX(), position.getY()}, height);
}

bool Tower::canFire() const {
    return cooldown <= 0.f;
}

void Tower::resetCooldown() {
    cooldown = fireInterval;
    poseTime = 0.25f;
}

void Tower::readyForWave() {
    cooldown = 0.f;
    poseTime = 0.f;
}
