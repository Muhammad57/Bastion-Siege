// Owner: Muhammad Al Kindi
#include "PlayState.hpp"
#include "Game.hpp"
#include "Level.hpp"
#include "TowerFactory.hpp"
#include "Goblin.hpp"
#include "Orc.hpp"
#include "ShadowRunner.hpp"
#include "ShieldBearer.hpp"
#include "Summoner.hpp"
#include "OrcWarlord.hpp"
#include "ShadowCommander.hpp"
#include "ScreenGui.hpp"
#include "InfoGui.hpp"
#include <cmath>

namespace {
const sf::FloatRect campaignButton({998.f, 7.f}, {141.f, 42.f});
const sf::FloatRect speedButton({1143.f, 7.f}, {66.f, 42.f});

// Provisional counts from the simulator, in round-robin spawn order.
// Columns: Goblin, Orc, Shadow Runner, Shield Bearer, Summoner, local boss.
constexpr int campaignWaves[2][4][6] = {
    {{8, 0, 0, 0, 0, 0}, {6, 5, 0, 0, 0, 0}, {8, 6, 3, 2, 0, 0}, {0, 8, 4, 4, 0, 1}},
    {{0, 6, 5, 0, 0, 0}, {0, 5, 4, 5, 0, 0}, {0, 0, 5, 6, 3, 0}, {0, 0, 5, 6, 3, 1}}
};
}

PlayState::PlayState(Game& owner)
    : GameState(owner), level(owner.getLevel()), player(owner.getPlayer()),
      towers(level.getSpotCount()), selectedTower(nullptr),
      message("Build your defense, then start wave 1.") {
}

PlayState::~PlayState() {
    clearCombat();
    // TowerManager deletes its towers while Game still keeps this Level alive.
}

void PlayState::handleEvent(const sf::Event& event) {
    if (const auto* key = event.getIf<sf::Event::KeyPressed>()) {
        handleKey(key->code);
        return;
    }

    const auto* click = event.getIf<sf::Event::MouseButtonPressed>();
    if (click && click->button == sf::Mouse::Button::Left) {
        handleClick(click->position);
    }
}

// An open overlay consumes keys before the normal campaign controls.
void PlayState::handleKey(sf::Keyboard::Key key) {
    if (pauseOptions) {
        if (key == sf::Keyboard::Key::Escape) {
            pauseOptions = false;
        }
        return;
    }
    if (upgradePath != 0) {
        if (key == sf::Keyboard::Key::Escape || key == sf::Keyboard::Key::U) {
            upgradePath = 0;
        } else if (key == sf::Keyboard::Key::Enter) {
            confirmUpgrade();
        } else if (key == sf::Keyboard::Key::Left) {
            upgradePath = 1;
        } else if (key == sf::Keyboard::Key::Right) {
            upgradePath = 2;
        }
        return;
    }
    if (key == sf::Keyboard::Key::U && selectedTower != nullptr &&
        result == IN_PROGRESS && !paused) {
        upgradePath = selectedTower->getBranch() == 2 ? 2 : 1;
        return;
    }
    if (key == sf::Keyboard::Key::Escape) {
        game.requestState(STATE_MENU);
        return;
    }
    if (key == sf::Keyboard::Key::T && selectedTower != nullptr &&
        result == IN_PROGRESS && !paused) {
        selectedTower->cycleTargetMode();
        return;
    }
    if (key == sf::Keyboard::Key::Enter && building) {
        startWave();
    } else if (key == sf::Keyboard::Key::P && !building && result == IN_PROGRESS) {
        setPaused(!paused);
    } else if (key == sf::Keyboard::Key::R && (paused || result == LOST)) {
        restartWave();
    } else if (key == sf::Keyboard::Key::N && result == LOST) {
        game.requestState(STATE_PLAY);
    }
}

// Process overlay actions before mapping the same click into the battlefield.
void PlayState::handleClick(sf::Vector2i pixel) {
    sf::Vector2f position = game.getWindow().mapPixelToCoords(pixel);
    if (handleOverlayClick(position)) {
        return;
    }
    HudAction action = hud.handleClick(position, selectedTower != nullptr);
    if (action == HUD_MENU) {
        game.getAudio().play(SOUND_CLICK);
        game.requestState(STATE_MENU);
        return;
    }
    if (result == IN_PROGRESS && speedButton.contains(position)) {
        game.getAudio().play(SOUND_CLICK);
        faster = !faster;
        return;
    }
    if (result == IN_PROGRESS && campaignButton.contains(position)) {
        game.getAudio().play(SOUND_CLICK);
        if (building) {
            startWave();
        } else {
            setPaused(!paused);
        }
        return;
    }
    if (result != IN_PROGRESS || paused) {
        return;
    }
    if (action == HUD_OPEN_UPGRADES && selectedTower != nullptr) {
        game.getAudio().play(SOUND_CLICK);
        upgradePath = selectedTower->getBranch() == 2 ? 2 : 1;
        return;
    }
    if (action == HUD_TARGET && selectedTower != nullptr) {
        game.getAudio().play(SOUND_CLICK);
        selectedTower->cycleTargetMode();
        return;
    }
    if (action == HUD_UPGRADE_ONE || action == HUD_UPGRADE_TWO ||
        action == HUD_REPAIR || action == HUD_SELL) {
        handleTowerAction(action);
        return;
    }
    TowerType clickedType = TOWER_NONE;
    switch (action) {
        case HUD_ARCHER:
            clickedType = TOWER_ARCHER;
            break;
        case HUD_CANNON:
            clickedType = TOWER_CANNON;
            break;
        case HUD_FROST:
            clickedType = TOWER_FROST;
            break;
        default: break;
    }
    if (clickedType != TOWER_NONE) {
        game.getAudio().play(SOUND_CLICK);
        selectedTower = nullptr;
        if (selectedType == clickedType) {
            selectedType = TOWER_NONE;
            message = "Tower selection cancelled.";
        } else {
            selectedType = clickedType;
            message = std::string(TowerFactory::getName(clickedType)) + " selected. Choose a free pad.";
        }
        return;
    }

    const sf::Vector2f world = game.getWindow().mapPixelToCoords(
        pixel, level.mapView(game.getWindow()));
    BuildSpot* spot = level.getSpot(Vec2(world.x, world.y));
    if (spot == nullptr) {
        selectedTower = nullptr;
        return;
    }
    if (spot->isOccupied()) {
        game.getAudio().play(SOUND_CLICK);
        selectedTower = spot->getTower();
        selectedType = TOWER_NONE;
        message = std::string("Inspecting ") + TowerFactory::getName(selectedTower->getType()) + ".";
    } else if (selectedType != TOWER_NONE) {
        int cost = TowerFactory::getCost(selectedType);
        if (player.getGold() < cost) {
            message = "Not enough gold for the selected tower.";
            game.getAudio().play(SOUND_INVALID);
        } else if (towers.place(selectedType, *spot)) {
            player.spendGold(cost);
            game.getAudio().play(SOUND_PLACE);
            selectedTower = spot->getTower();
            message = std::string(TowerFactory::getName(selectedType)) + " placed. Click a tower to inspect it.";
        } else {
            message = "Unable to build here.";
            game.getAudio().play(SOUND_INVALID);
        }
    }
}

bool PlayState::handleOverlayClick(sf::Vector2f point) {
    if (pauseOptions) {
        const OptionAction action = optionAt(point);
        if (action == OPTION_BACK) {
            game.getAudio().play(SOUND_CLICK);
            pauseOptions = false;
        } else {
            game.applyOption(action);
        }
        return true;
    }
    if (upgradePath != 0) {
        if (upgradeChoice(1).contains(point)) {
            game.getAudio().play(SOUND_CLICK);
            upgradePath = 1;
        } else if (upgradeChoice(2).contains(point)) {
            game.getAudio().play(SOUND_CLICK);
            upgradePath = 2;
        } else if (upgradeClose().contains(point)) {
            game.getAudio().play(SOUND_CLICK);
            upgradePath = 0;
        } else if (upgradeConfirm().contains(point)) {
            confirmUpgrade();
        }
        return true;
    }
    if (paused) {
        if (pauseButton(0).contains(point) || campaignButton.contains(point)) {
            game.getAudio().play(SOUND_CLICK);
            setPaused(false);
        } else if (speedButton.contains(point)) {
            game.getAudio().play(SOUND_CLICK);
            faster = !faster;
        } else if (pauseButton(1).contains(point)) {
            restartWave();
        } else if (pauseButton(2).contains(point)) {
            game.getAudio().play(SOUND_CLICK);
            pauseOptions = true;
        } else if (pauseButton(3).contains(point)) {
            game.getAudio().play(SOUND_CLICK);
            game.requestState(STATE_MENU);
        }
        return true;
    }
    if (result != IN_PROGRESS) {
        if (showsFinalFall()) {
            if (hud.handleClick(point, false) == HUD_MENU) {
                game.requestState(STATE_MENU);
            }
            return true;
        }
        if (resultButton(2).contains(point) || hud.handleClick(point, false) == HUD_MENU) {
            game.getAudio().play(SOUND_CLICK);
            game.requestState(STATE_MENU);
        } else if (resultButton(1).contains(point)) {
            game.getAudio().play(SOUND_CLICK);
            game.requestState(STATE_PLAY);
        } else if (resultButton(0).contains(point)) {
            if (result == WON && level.getNumber() == 1) {
                game.getAudio().play(SOUND_CLICK);
                game.selectLevel(2);
                game.requestState(STATE_PLAY);
            } else if (result == LOST) {
                restartWave();
            }
        }
        return true;
    }
    return false;
}

void PlayState::confirmUpgrade() {
    if (selectedTower == nullptr) {
        upgradePath = 0;
        return;
    }
    const int cost = selectedTower->getUpgradeCost(upgradePath);
    if (cost >= 0 && player.getGold() >= cost) {
        handleTowerAction(upgradePath == 1 ? HUD_UPGRADE_ONE : HUD_UPGRADE_TWO);
        upgradePath = 0;
    } else {
        game.getAudio().play(SOUND_INVALID);
    }
}

void PlayState::handleTowerAction(HudAction action) {
    if (selectedTower == nullptr || player.getLives() == 0) {
        return;
    }
    Tower& tower = *selectedTower;
    if (action == HUD_SELL) {
        const int refund = tower.getSellRefund();
        if (towers.remove(selectedTower)) {
            selectedTower = nullptr;
            player.rewardGold(refund);
            message = "Tower sold. The platform is free.";
            game.getAudio().play(SOUND_SELL);
        }
        return;
    }
    if (action == HUD_REPAIR) {
        const int cost = tower.getRepairCost();
        if (cost < 0) {
            message = "Only damaged towers can be repaired.";
            game.getAudio().play(SOUND_INVALID);
        } else if (player.spendGold(cost)) {
            tower.repair();
            addVisual(tower.getPosition() + Vec2(0.f, -28.f), EFFECT_REPAIR, 0.38f, 65.f);
            message = "Tower repaired.";
            game.getAudio().play(SOUND_REPAIR);
        } else {
            message = "Not enough gold to repair.";
            game.getAudio().play(SOUND_INVALID);
        }
        return;
    }
    const int choice = action == HUD_UPGRADE_ONE ? 1 : 2;
    const int cost = tower.getUpgradeCost(choice);
    if (cost < 0) {
        message = "That branch or tier is unavailable.";
        game.getAudio().play(SOUND_INVALID);
    } else if (player.spendGold(cost)) {
        tower.upgrade(choice);
        message = std::string(tower.getUpgradeName(choice)) + " upgraded.";
        game.getAudio().play(SOUND_UPGRADE);
    } else {
        message = "Not enough gold to upgrade.";
        game.getAudio().play(SOUND_INVALID);
    }
}

void PlayState::updateEnemyAttacks(float dt) {
    for (int i = 0; i < enemyCount; ++i) {
        if (enemies[i]->attackTowers(dt, towers) && enemies[i]->isBoss()) {
            game.getAudio().play(SOUND_BOSS_ACTION);
        }
    }
    for (int i = 0; i < towers.getCount();) {
        Tower& tower = towers.getTower(i);
        if (tower.getHealth() == 0) {
            if (selectedTower == &tower) {
                selectedTower = nullptr;
            }
            addVisual(tower.getPosition() + Vec2(0.f, -16.f), EFFECT_DEBRIS, 0.42f, 96.f);
            towers.remove(&tower);
            message = "A tower was destroyed. Its platform is free.";
            game.getAudio().play(SOUND_DESTROY);
        } else {
            ++i;
        }
    }
}

void PlayState::update(float dt) {
    if (dt > 0.f && !paused && upgradePath == 0) {
        updateVisuals(dt);
    }
    updateCombat(dt);
    if (faster) {
        updateCombat(dt);
    }
}

// Resolve arrivals, damage and kills before spawning summoned enemies and firing again.
void PlayState::updateCombat(float dt) {
    if (dt <= 0.f || building || paused || upgradePath != 0 || result != IN_PROGRESS) {
        return;
    }
    updateWave(dt);
    if (building || result != IN_PROGRESS) {
        return;
    }
    for (int i = 0; i < enemyCount;) {
        enemies[i]->update(dt);
        if (enemies[i]->hasArrived()) {
            if (enemies[i]->isBoss()) {
                finishAttempt(LOST, "Boss reached the castle");
                return;
            }
            player.loseLife();
            removeEnemy(i);
            message = "An enemy reached the castle. One life lost.";
            if (player.getLives() == 0) {
                finishAttempt(LOST, "Castle has no lives left");
                return;
            }
        } else {
            ++i;
        }
    }
    updateArrows(dt);
    for (int i = 0; i < enemyCount;) {
        if (enemies[i]->getHealth() == 0) {
            const Enemy& fallen = *enemies[i];
            const bool boss = fallen.isBoss();
            SoundCue cue = SOUND_ENEMY_DIES;
            if (boss) {
                cue = SOUND_BOSS_DIES;
            } else if (fallen.getVisualArt() == ART_GOBLIN) {
                cue = SOUND_GOBLIN_DIES;
            } else if (fallen.getVisualArt() == ART_ORC) {
                cue = SOUND_ORC_DIES;
            }
            game.getAudio().play(cue);
            addVisual(fallen.getPosition(), EFFECT_ARROW_HIT, boss ? 0.54f : 0.38f,
                      fallen.getVisualHeight(), fallen.getVisualArt());
            int reward = fallen.getReward();
            player.rewardGold(reward);
            // Score in the removal loop so simultaneous hits count only once.
            if (boss && !bossKilled) {
                player.scoreKill(true);
            } else if (!boss && reward > 0) {
                player.scoreKill(false);
            }
            removeEnemy(i);
            if (boss) {
                bossKilled = true;
                message = "Boss defeated. Finish clearing the wave.";
            } else if (reward > 0) {
                message = "Enemy defeated. Gold added.";
            } else {
                message = "Summoned Goblin defeated.";
            }
        } else {
            ++i;
        }
    }
    updateSummons(dt);
    for (int i = 0; i < enemyCount; ++i) {
        if (enemies[i]->rallyNearby(dt, enemies, enemyCount)) {
            game.getAudio().play(SOUND_BOSS_ACTION);
        }
    }
    updateEnemyAttacks(dt);
    fireTowers(dt);
}

void PlayState::updateSummons(float dt) {
    const int enemiesBeforeSummoning = enemyCount;
    for (int i = 0; i < enemiesBeforeSummoning; ++i) {
        Enemy* summon = enemies[i]->trySummon(dt, enemyCount < MAX_ENEMIES);
        if (summon != nullptr) {
            enemies[enemyCount++] = summon;
            addVisual(summon->getPosition() + Vec2(0.f, -8.f), EFFECT_SUMMON, 0.44f, 86.f);
            message = "Summoner called a Goblin.";
            game.getAudio().play(SOUND_SUMMON);
        }
    }
}

void PlayState::setPaused(bool value) {
    paused = value;
    game.getAudio().pauseMusic(paused);
}

void PlayState::startWave() {
    waveStartPlayer = player;
    waveTowerCount = 0;
    // Keep firing order as well as positions, since simultaneous hits depend on it.
    for (int i = 0; i < towers.getCount(); ++i) {
        Tower& tower = towers.getTower(i);
        for (int pad = 0; pad < level.getSpotCount(); ++pad) {
            if (level.getSpot(pad).getTower() != &tower) {
                continue;
            }
            const int slot = waveTowerCount++;
            wavePads[slot] = pad;
            waveTypes[slot] = tower.getType();
            waveHealth[slot] = tower.getHealth();
            waveBranches[slot] = tower.getBranch();
            waveTiers[slot] = tower.getTier();
            waveTargetModes[slot] = tower.getTargetMode();
            tower.readyForWave();
            break;
        }
    }
    building = false;
    spawnTimer = 0.f;
    message = "Wave " + std::to_string(wave) + " started.";
}

// Discard the current fight, then restore the player and towers saved at the wave start.
void PlayState::restartWave() {
    if (retriesLeft == 0) {
        game.getAudio().play(SOUND_INVALID);
        return;
    }
    game.getAudio().play(SOUND_CLICK);
    --retriesLeft;
    visualCount = 0;
    clearCombat();
    selectedTower = nullptr;
    selectedType = TOWER_NONE;
    while (towers.getCount() > 0) {
        towers.remove(&towers.getTower(0));
    }
    player = waveStartPlayer;
    for (int i = 0; i < waveTowerCount; ++i) {
        towers.place(waveTypes[i], level.getSpot(wavePads[i]), waveBranches[i],
                     waveTiers[i], waveHealth[i], waveTargetModes[i]);
    }
    bossKilled = false;
    spawned = 0;
    result = IN_PROGRESS;
    game.getAudio().play(level.getNumber() == 2 ? MUSIC_STONE : MUSIC_MENU);
    setPaused(false);
    building = true;
    message = "Wave restored. Retries left: " + std::to_string(retriesLeft) + ".";
}

void PlayState::finishAttempt(AttemptResult outcome, const char* reason) {
    if (result != IN_PROGRESS) {
        return;
    }
    player.finishScore(outcome == WON);
    clearCombat();
    selectedTower = nullptr;
    selectedType = TOWER_NONE;
    result = outcome;
    game.getAudio().play(outcome == WON ? MUSIC_VICTORY : MUSIC_DEFEAT);
    message = reason;
    if (outcome == WON) {
        game.completeLevel(level.getNumber());
        game.recordHighScore(level.getNumber(), player.getScore());
    }
}

int PlayState::getWaveSize() const {
    int total = 0;
    for (int count : campaignWaves[level.getNumber() - 1][wave - 1]) {
        total += count;
    }
    return total;
}

// Interleave the regular types in the roster, then create the map boss if required.
Enemy* PlayState::createCampaignEnemy() const {
    const int* counts = campaignWaves[level.getNumber() - 1][wave - 1];
    const Path& path = level.getPath();
    int remaining = spawned;
    // Interleave regular types while their counts last. The boss comes last.
    for (int round = 0; round < getWaveSize(); ++round) {
        for (int type = 0; type < 5; ++type) {
            if (round >= counts[type]) {
                continue;
            }
            if (remaining == 0) {
                switch (type) {
                    case 0: return new Goblin(path);
                    case 1: return new Orc(path);
                    case 2: return new ShadowRunner(path);
                    case 3: return new ShieldBearer(path);
                    case 4: return new Summoner(path);
                }
            }
            --remaining;
        }
    }
    if (level.getNumber() == 1) {
        return new OrcWarlord(path);
    }
    return new ShadowCommander(path);
}

// Wait for every enemy to clear the road before offering the next build phase.
void PlayState::updateWave(float dt) {
    if (spawned == getWaveSize()) {
        if (enemyCount != 0) {
            return;
        }
        if (wave == CAMPAIGN_WAVES && !bossKilled) {
            finishAttempt(LOST, "Boss was still alive");
            return;
        }
        player.clearWave();
        game.getAudio().play(SOUND_WAVE_CLEAR);
        if (wave == CAMPAIGN_WAVES) {
            finishAttempt(WON, level.getNumber() == 1 ? "Stone Pass unlocked." : "Campaign complete.");
        } else {
            ++wave;
            spawned = 0;
            building = true;
            message = "Wave cleared. Build before starting the next wave.";
        }
        return;
    }

    spawnTimer -= dt;
    if (spawnTimer <= 0.f && enemyCount < MAX_ENEMIES) {
        enemies[enemyCount] = createCampaignEnemy();
        ++enemyCount;
        ++spawned;
        spawnTimer = level.getNumber() == 1 ? 1.2f : 1.f;
    }
}

void PlayState::fireTowers(float dt) {
    for (int i = 0; i < towers.getCount(); ++i) {
        Tower& tower = towers.getTower(i);
        tower.updateCooldown(dt);
        if (!tower.canFire() || arrowCount == MAX_ARROWS) {
            continue;
        }
        Enemy* target = nullptr;
        for (int j = 0; j < enemyCount; ++j) {
            Enemy* candidate = enemies[j];
            if (tower.getPosition().distance(candidate->getPosition()) <= tower.getRange() &&
                (target == nullptr || tower.prefers(*candidate, *target))) {
                target = candidate;
            }
        }
        if (target != nullptr) {
            Vec2 bow = tower.getPosition() + Vec2(0.f, -67.f);
            Projectile& projectile = arrows[arrowCount++];
            projectile = Projectile(bow, *target, tower.getDamage(), tower.getType());
            projectile.setEffects(tower.getSplashRange(), tower.getSlowFraction(), tower.getSlowSeconds());
            tower.resetCooldown();
            SoundCue cue = SOUND_ARCHER;
            if (tower.getType() == TOWER_CANNON) {
                cue = SOUND_CANNON;
            } else if (tower.getType() == TOWER_FROST) {
                cue = SOUND_FROST;
            }
            game.getAudio().play(cue);
        }
    }
}

void PlayState::updateArrows(float dt) {
    for (int i = 0; i < arrowCount;) {
        const bool wasImpact = arrows[i].isShowingImpact();
        if (arrows[i].update(dt, enemies, enemyCount)) {
            if (arrows[i].didArrowHit()) {
                addVisual(arrows[i].getVisualPosition(), EFFECT_ARROW_HIT, 0.16f, 31.f);
                game.getAudio().play(SOUND_ARROW_HIT);
            }
            removeProjectile(i);
        } else {
            if (!wasImpact && arrows[i].isShowingImpact()) {
                game.getAudio().play(arrows[i].getType() == TOWER_CANNON
                                     ? SOUND_EXPLOSION : SOUND_FROST_HIT);
            }
            ++i;
        }
    }
}

void PlayState::removeProjectile(int index) {
    --arrowCount;
    arrows[index] = arrows[arrowCount];
    arrows[arrowCount] = Projectile();
}

void PlayState::removeEnemy(int index) {
    Enemy* removed = enemies[index];
    // Arrows targeting an enemy must be removed before its memory is freed.
    for (int i = 0; i < arrowCount;) {
        if (arrows[i].targets(removed)) {
            removeProjectile(i);
        } else {
            ++i;
        }
    }
    enemies[index] = enemies[--enemyCount];
    enemies[enemyCount] = nullptr;
    delete removed;
}

void PlayState::clearCombat() {
    while (enemyCount > 0) {
        removeEnemy(enemyCount - 1);
    }
    while (arrowCount > 0) {
        removeProjectile(arrowCount - 1);
    }
}

void PlayState::addVisual(Vec2 position, CombatEffect effect, float duration, float size,
                          ArtId fallenActor) {
    if (visualCount == MAX_VISUALS) {
        return;
    }
    visualPosition[visualCount] = position;
    visualActor[visualCount] = fallenActor;
    visualEffect[visualCount] = effect;
    visualLife[visualCount] = duration;
    visualDuration[visualCount] = duration;
    visualSize[visualCount] = size;
    ++visualCount;
}

void PlayState::updateVisuals(float dt) {
    for (int i = 0; i < visualCount;) {
        visualLife[i] -= dt;
        if (visualLife[i] > 0.f) {
            ++i;
            continue;
        }
        --visualCount;
        visualPosition[i] = visualPosition[visualCount];
        visualActor[i] = visualActor[visualCount];
        visualEffect[i] = visualEffect[visualCount];
        visualLife[i] = visualLife[visualCount];
        visualDuration[i] = visualDuration[visualCount];
        visualSize[i] = visualSize[visualCount];
    }
}

bool PlayState::showsFinalFall() const {
    if (result == WON) {
        for (int i = 0; i < visualCount; ++i) {
            if (visualActor[i] != ART_COUNT) {
                return true;
            }
        }
    }
    return false;
}

void PlayState::drawCombat(sf::RenderWindow& window, const Assets& assets) const {
    for (int i = 0; i < visualCount; ++i) {
        const Vec2 position = visualPosition[i];
        const float progress = 1.f - visualLife[i] / visualDuration[i];
        const ArtId art = visualActor[i];
        if (art == ART_COUNT) {
            assets.effect(window, visualEffect[i], progress, {position.getX(), position.getY()}, visualSize[i]);
        } else {
            int frame = 6;
            if (art != ART_GOBLIN && art != ART_ORC && progress < 0.47f) {
                frame = 5;
            }
            assets.pose(window, art, frame, {position.getX(), position.getY()}, visualSize[i]);
        }
    }
    for (int i = 0; i < enemyCount; ++i) {
        const Enemy& enemy = *enemies[i];
        enemy.draw(window, assets);
        if (game.showsHealthBars() && (enemy.isBoss() || enemy.getHealth() < enemy.getMaxHealth())) {
            const Vec2 feet = enemy.getPosition();
            const float fraction = float(enemy.getHealth()) / enemy.getMaxHealth();
            const float width = enemy.isBoss() ? 110.f : 40.f;
            const float height = enemy.isBoss() ? 133.f : 76.f;
            sf::RectangleShape healthBar({width * fraction, 5.f});
            healthBar.setPosition({feet.getX() - width / 2.f, feet.getY() - height});
            healthBar.setFillColor(sf::Color(210, 47, 51));
            window.draw(healthBar);
        }
    }
    for (int i = 0; i < arrowCount; ++i) {
        arrows[i].draw(window, assets);
    }
}

void PlayState::draw(sf::RenderWindow& window) {
    const Assets& assets = game.getAssets();
    if (pauseOptions) {
        window.setView(game.uiView());
        drawOptions(window, assets, game.isFullscreen(), game.showsHealthBars(), game.getAudio());
        return;
    }
    if (result != IN_PROGRESS && !showsFinalFall()) {
        window.setView(game.uiView());
        drawResult(window, assets, result == WON, level.getNumber(), message, player,
                   retriesLeft, game.getHighScores(level.getNumber())[0]);
        return;
    }
    drawBattlefield(window, assets);
    drawBattleHud(window, assets);
}

// Draw everything in map coordinates before switching to the fixed UI view.
void PlayState::drawBattlefield(sf::RenderWindow& window, const Assets& assets) const {
    window.setView(level.mapView(window));
    assets.picture(window, level.getNumber() == 1 ? ART_GREEN : ART_STONE,
                   {0.f, 0.f}, {float(MAP_WIDTH), float(MAP_HEIGHT)});
    if (selectedTower) {
        float towerRange = selectedTower->getRange();
        Vec2 position = selectedTower->getPosition();
        sf::CircleShape circle(towerRange, 60);
        circle.setOrigin({towerRange, towerRange});
        circle.setPosition({position.getX(), position.getY()});
        circle.setFillColor(sf::Color(212, 166, 74, 20));
        circle.setOutlineThickness(1);
        circle.setOutlineColor(sf::Color(212, 166, 74, 130));
        window.draw(circle);
    }
    towers.draw(window, assets, game.showsHealthBars());
    drawCombat(window, assets);
}

// Switch to UI coordinates for the HUD and its pause or upgrade overlays.
void PlayState::drawBattleHud(sf::RenderWindow& window, const Assets& assets) const {
    window.setView(game.uiView());
    const sf::FloatRect mapTitle({10.f, 8.f}, {275.f, 42.f});
    assets.frame(window, ART_BUTTON, mapTitle);
    assets.centeredText(window, level.getNumber() == 1 ? "Green Valley" : "Stone Pass",
                        mapTitle, 24, sf::Color(255, 237, 194), true);
    std::string status = "Wave " + std::to_string(wave) + " / " + std::to_string(CAMPAIGN_WAVES);
    if (result == WON) {
        status = "Victory";
    }
    std::string countdown;
    if (building) {
        countdown = "Build phase";
    } else if (paused) {
        countdown = "Paused";
    } else {
        const int waveSize = getWaveSize();
        if (spawned < waveSize) {
            const int seconds = spawnTimer > 0.f ? int(std::ceil(spawnTimer)) : 0;
            countdown = spawned == 0 ? "Wave starts in " : "Next enemy in ";
            countdown += std::to_string(seconds) + " s";
        } else {
            countdown = "Clear the road";
        }
    }

    std::string inspection;
    if (selectedTower) {
        inspection = hud.describeTower(*selectedTower);
    }
    hud.draw(window, assets, player, towers.getCount(), selectedType,
             status, countdown, inspection, message, selectedTower);
    if (result == IN_PROGRESS) {
        const char* label = building ? "Start Wave" : "Pause";
        if (paused) {
            label = "Resume";
        }
        drawPanelButton(window, assets, campaignButton, label);
    }
    if (result == IN_PROGRESS) {
        assets.frame(window, ART_BUTTON, speedButton);
        assets.fit(window, ART_SPEED, {{1149.f, 16.f}, {23.f, 23.f}});
        assets.centeredText(window, faster ? "2x" : "1x", {{1171.f, 7.f}, {32.f, 42.f}},
                            19, sf::Color(255, 237, 194));
    }
    if (paused) {
        drawPause(window, assets, retriesLeft);
    } else if (upgradePath != 0 && selectedTower != nullptr) {
        drawUpgrade(window, assets, *selectedTower, upgradePath, player, inspection);
    }
}
