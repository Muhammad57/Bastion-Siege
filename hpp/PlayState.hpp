// Responsibility owner: Muhammad Al Kindi (assignment, not authorship).
#ifndef PLAYSTATE_HPP
#define PLAYSTATE_HPP
#include "GameState.hpp"
#include "Hud.hpp"
#include "TowerManager.hpp"
#include "Enemy.hpp"
#include "Projectile.hpp"

class Level;

class PlayState : public GameState {
private:
    Level& level;
    Player& player;
    Hud hud;
    TowerManager towers;
    Tower* selectedTower;
    static constexpr int MAX_ENEMIES = 16;
    static constexpr int MAX_ARROWS = 32;
    static constexpr int WAVE_COUNT = 2; // Regression demo.
    static constexpr int CAMPAIGN_WAVES = 4;
    enum AttemptResult { IN_PROGRESS, WON, LOST };
    const bool campaign;
    bool building = false;
    bool paused = false;
    bool bossKilled = false;
    AttemptResult result = IN_PROGRESS;
    int retriesLeft = 3;
    Player waveStartPlayer;
    // Store the starting layout by value. BuildSpot and Tower pointers can change during a wave.
    int waveTowerCount = 0;
    int wavePads[MAX_TOWERS]{};
    TowerType waveTypes[MAX_TOWERS]{};
    int waveHealth[MAX_TOWERS]{};
    int waveBranches[MAX_TOWERS]{};
    int waveTiers[MAX_TOWERS]{};
    TargetMode waveTargetModes[MAX_TOWERS]{};
    Enemy* enemies[MAX_ENEMIES]{}; // PlayState owns entries below enemyCount.
    Projectile arrows[MAX_ARROWS]{};
    int enemyCount = 0;
    int arrowCount = 0;
    int wave = 1;
    int spawned = 0;
    float spawnTimer = 8.f;
    std::string windowTitle;
    bool enemyTrial = false;
    int getWaveCount() const;
    int getWaveSize() const;
    Enemy* createCampaignEnemy() const;
    void startWave();
    void restartWave();
    void finishAttempt(AttemptResult outcome, const char* reason);
    void updateWave(float dt);
    void updateSummons(float dt);
    void updateArrows(float dt);
    void fireTowers(float dt);
    void updateEnemyAttacks(float dt);
    void handleTowerAction(HudAction action);
    void removeProjectile(int index);
    void removeEnemy(int index);
    void clearCombat();
    void drawCombat(sf::RenderWindow& window, const Assets& assets) const;
    TowerType selectedType = TOWER_NONE;
    bool debugGeometry = false;
    std::string message;

public:
    explicit PlayState(Game& owner);
    ~PlayState() override;
    void handleEvent(const sf::Event& event) override;
    void update(float dt) override;
    void draw(sf::RenderWindow& window) override;
};
#endif
