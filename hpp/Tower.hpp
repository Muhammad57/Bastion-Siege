// Responsibility owner: Muhammad Asif (assignment, not authorship).
#ifndef TOWER_HPP
#define TOWER_HPP
#include <SFML/Graphics.hpp>
#include "Vec2.hpp"
#include "Constants.hpp"

class Assets;
class Enemy;

enum TargetMode { TARGET_FIRST, TARGET_LAST, TARGET_STRONGEST, TARGET_WEAKEST };

class Tower {
protected:
    Vec2 position;

private:
    float range;
    int damage;
    int health;
    float fireInterval;
    float cooldown = 0.f;
    static int aliveCount;
    TowerType type;
    int maxHealth;
    int investedGold = 0;
    int branch = 0;
    int tier = 1;
    float splashRange = 0.f;
    float slowFraction = 0.f;
    float slowSeconds = 0.f;

    TargetMode targetMode = TARGET_FIRST;

public:
    Tower(Vec2 location, float attackRange, int baseDamage, int maxHealth, float interval,
          TowerType towerType);
    TowerType getType() const;
    virtual ~Tower();
    Vec2 getPosition() const;
    float getRange() const;
    TargetMode getTargetMode() const;
    void setTargetMode(TargetMode mode);
    void cycleTargetMode();
    const char* getTargetModeName() const;
    bool prefers(const Enemy& candidate, const Enemy& current) const;
    int getDamage() const;
    int getHealth() const;
    float getFireInterval() const;
    float getEffectiveInterval() const;
    int getMaxHealth() const;
    int getTier() const;
    int getBranch() const;
    float getSplashRange() const;
    float getSlowFraction() const;
    float getSlowSeconds() const;
    void recordPurchase(int cost);
    int getSellRefund() const;
    int getRepairCost() const;
    void repair();
    void takeDamage(int amount);
    const char* getUpgradeName(int choice) const;
    int getUpgradeCost(int choice) const;
    void upgrade(int choice);
    void updateCooldown(float dt);
    bool canFire() const;
    void resetCooldown();
    void readyForWave();
    static int getAliveCount();
    virtual void draw(sf::RenderWindow& window, const Assets& assets) const = 0;
    Tower(const Tower&) = delete;
    Tower& operator=(const Tower&) = delete;
};
#endif
