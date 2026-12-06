// Owner: Muhammad Al Kindi
#ifndef ENEMY_HPP
#define ENEMY_HPP
#include "Entity.hpp"
#include "Path.hpp"
#include "Assets.hpp"

class TowerManager;

// Follows a borrowed path and handles the damage and timing shared by enemies.
class Enemy : public Entity {
private:
    const Path& path; // Borrowed from Level; never deleted by Enemy.
    int nextPoint;
    float speed;
    int health;
    int maxHealth;
    int reward;
    float progress = 0.f;
    float slowTime = 0.f;
    float slowFraction = 0.f;
    int towerDamage;
    float attackInterval;
    float attackTimer = 1.f;
    bool arrived;
    float physicalResistance = 0.f;
    float rallyRange = 0.f;
    float rallyInterval = 0.f;
    float rallyTimer = 7.f;
    float boostTime = 0.f;
    ArtId visualArt = ART_COUNT;
    float visualHeight = 0.f;
    float poseTime = 0.f;
    bool castingPose = false;

protected:
    void setVisual(ArtId art, float height);
    void startCastPose();
    void drawPose(sf::RenderWindow& window, const Assets& assets) const;
    void configureBoss(float resistance, float range, float interval);
    const Path& getPath() const;
    void placeSummonOnRoad(Enemy& summon) const;

public:
    Enemy(const Path& route, float movementSpeed, int startingHealth, int goldReward,
          int attackDamage = 0, float attackSeconds = 0.f);
    ~Enemy() override;
    void update(float dt) override;
    bool hasArrived() const;
    bool isBoss() const;
    bool rallyNearby(float dt, Enemy* const enemies[], int count);
    ArtId getVisualArt() const;
    float getVisualHeight() const;
    int getPoseFrame() const;
    int getHealth() const;
    int getMaxHealth() const;
    int getReward() const;
    float getProgress() const;
    virtual void takeDamage(int amount, TowerType source = TOWER_ARCHER);
    virtual Enemy* trySummon(float dt, bool roomAvailable);
    void refreshFrostSlow(float fraction = FROST_SLOW_FRACTION, float seconds = FROST_SLOW_SECONDS);
    bool attackTowers(float dt, TowerManager& towers);
    Enemy(const Enemy&) = delete;
    Enemy& operator=(const Enemy&) = delete;
};
#endif
