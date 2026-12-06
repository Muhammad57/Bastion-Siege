// Owner: Muhammad Al Kindi
#ifndef PLAYSTATE_HPP
#define PLAYSTATE_HPP
#include "GameState.hpp"
#include "Hud.hpp"
#include "TowerManager.hpp"
#include "Enemy.hpp"
#include "Projectile.hpp"

class Level;

// Runs a level attempt and owns its enemies, projectiles, tower manager and HUD.
class PlayState : public GameState {
private:
    Level& level;
    Player& player;
    Hud hud;
    TowerManager towers;
    Tower* selectedTower;
    static constexpr int MAX_ENEMIES = 16;
    static constexpr int MAX_ARROWS = 32;
    static constexpr int CAMPAIGN_WAVES = 4;
    enum AttemptResult { IN_PROGRESS, WON, LOST };
    bool building = true;
    bool paused = false;
    bool pauseOptions = false;
    bool faster = false;
    int upgradePath = 0;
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
    static constexpr int MAX_VISUALS = 48;
    // Pictures outlive the hit or enemy without borrowing a gameplay pointer.
    Vec2 visualPosition[MAX_VISUALS]{};
    ArtId visualActor[MAX_VISUALS]{};
    CombatEffect visualEffect[MAX_VISUALS]{};
    float visualLife[MAX_VISUALS]{};
    float visualDuration[MAX_VISUALS]{};
    float visualSize[MAX_VISUALS]{};
    int visualCount = 0;
    int wave = 1;
    int spawned = 0;
    float spawnTimer = 0.f;
    int getWaveSize() const;
    Enemy* createCampaignEnemy() const;
    void setPaused(bool value);
    void startWave();
    void restartWave();
    void finishAttempt(AttemptResult outcome, const char* reason);
    void updateCombat(float dt);
    void updateWave(float dt);
    void handleKey(sf::Keyboard::Key key);
    void handleClick(sf::Vector2i pixel);
    bool handleOverlayClick(sf::Vector2f point);
    void confirmUpgrade();
    void updateSummons(float dt);
    void updateArrows(float dt);
    void fireTowers(float dt);
    void updateEnemyAttacks(float dt);
    void handleTowerAction(HudAction action);
    void removeProjectile(int index);
    void removeEnemy(int index);
    void clearCombat();
    void addVisual(Vec2 position, CombatEffect effect, float duration, float size,
                   ArtId fallenActor = ART_COUNT);
    void updateVisuals(float dt);
    bool showsFinalFall() const;
    void drawCombat(sf::RenderWindow& window, const Assets& assets) const;
    void drawBattlefield(sf::RenderWindow& window, const Assets& assets) const;
    void drawBattleHud(sf::RenderWindow& window, const Assets& assets) const;
    TowerType selectedType = TOWER_NONE;
    std::string message;

public:
    explicit PlayState(Game& owner);
    ~PlayState() override;
    void handleEvent(const sf::Event& event) override;
    void update(float dt) override;
    void draw(sf::RenderWindow& window) override;
};
#endif
