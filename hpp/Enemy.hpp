// Responsibility owner: Muhammad Asif (assignment, not authorship).
#ifndef ENEMY_HPP
#define ENEMY_HPP
#include "Entity.hpp"
#include "Path.hpp"

class Enemy : public Entity {
private:
    const Path& path; // Borrowed from Level; never deleted by Enemy.
    int nextPoint;
    float speed;
    int health;
    bool arrived;
    static int aliveCount;

public:
    Enemy(const Path& route, float movementSpeed, int startingHealth);
    ~Enemy() override;
    void update(float dt) override;
    bool hasArrived() const;
    float getSpeed() const;
    int getHealth() const;
    static int getAliveCount();
    Enemy(const Enemy&) = delete;
    Enemy& operator=(const Enemy&) = delete;
};
#endif
