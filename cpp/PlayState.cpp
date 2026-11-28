// Responsibility owner: Muhammad Al Kindi (assignment, not authorship).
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
#include <cmath>

namespace {
const sf::FloatRect campaignButton({998.f, 7.f}, {211.f, 42.f});

// Provisional counts from the simulator, in round-robin spawn order.
// Columns: Goblin, Orc, Shadow Runner, Shield Bearer, Summoner, local boss.
constexpr int campaignWaves[2][4][6] = {
    {{8, 0, 0, 0, 0, 0}, {6, 5, 0, 0, 0, 0}, {8, 6, 3, 2, 0, 0}, {0, 8, 4, 4, 0, 1}},
    {{0, 6, 5, 0, 0, 0}, {0, 5, 4, 5, 0, 0}, {0, 0, 5, 6, 3, 0}, {0, 0, 5, 6, 3, 1}}
};
}

PlayState::PlayState(Game& owner)
    : GameState(owner), level(owner.getLevel()), player(owner.getPlayer()),
      selectedTower(nullptr), campaign(owner.getPlayMode() == CAMPAIGN),
      building(campaign), enemyTrial(owner.getPlayMode() == ENEMY_TRIAL),
      message(campaign ? "Build your defense, then start wave 1."
                       : "Choose a tower and build before the first automatic wave.") {
}

PlayState::~PlayState() {
    clearCombat();
    // TowerManager deletes its towers while Game still keeps this Level alive.
}

void PlayState::handleEvent(const sf::Event& event) {
    if (const auto* key = event.getIf<sf::Event::KeyPressed>()) {
        if (key->code == sf::Keyboard::Key::F3) {
            debugGeometry = !debugGeometry;
            return;
        }
        if (!campaign && key->code == sf::Keyboard::Key::F4 && wave == 1 && spawned == 0 &&
            player.getLives() > 0) {
            enemyTrial = !enemyTrial;
            spawnTimer = 8.f;
            message = "Two-wave demo selected.";
            if (enemyTrial) {
                message = "Enemy trial selected. F4 returns to the demo before spawning.";
            }
            return;
        }
        if (key->code == sf::Keyboard::Key::Escape) {
            game.requestState(STATE_MENU);
            return;
        }
        if (key->code == sf::Keyboard::Key::T && selectedTower != nullptr &&
            result == IN_PROGRESS && !paused) {
            selectedTower->cycleTargetMode();
            return;
        }
        if (campaign) {
            if (key->code == sf::Keyboard::Key::Enter && building) {
                startWave();
            } else if (key->code == sf::Keyboard::Key::P && !building && result == IN_PROGRESS) {
                paused = !paused;
            } else if (key->code == sf::Keyboard::Key::R && (paused || result == LOST)) {
                restartWave();
            } else if (key->code == sf::Keyboard::Key::N && result == LOST) {
                game.requestState(STATE_PLAY);
            }
            return;
        }
    }

    const auto* click = event.getIf<sf::Event::MouseButtonPressed>();
    if (!click || click->button != sf::Mouse::Button::Left) {
        return;
    }
    sf::Vector2f position = game.getWindow().mapPixelToCoords(click->position);
    HudAction action = hud.handleClick(position, selectedTower != nullptr);
    if (action == HUD_MENU) {
        game.requestState(STATE_MENU);
        return;
    }
    if (campaign && result == IN_PROGRESS && campaignButton.contains(position)) {
        if (building) {
            startWave();
        } else {
            paused = !paused;
        }
        return;
    }
    if (result != IN_PROGRESS || paused) {
        return;
    }
    if (action == HUD_UPGRADE_ONE || action == HUD_UPGRADE_TWO ||
        action == HUD_REPAIR || action == HUD_SELL) {
        handleTowerAction(action);
        return;
    }
    TowerType clickedType = TOWER_NONE;
    switch (action) {
        case HUD_ARCHER: clickedType = TOWER_ARCHER; break;
        case HUD_CANNON: clickedType = TOWER_CANNON; break;
        case HUD_FROST: clickedType = TOWER_FROST; break;
        default: break;
    }
    if (clickedType != TOWER_NONE) {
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
        click->position, level.mapView(game.getWindow()));
    for (int i = 0; i < level.getSpotCount(); i++) {
        BuildSpot& spot = level.getSpot(i);
        if (spot.getPosition().distance(Vec2(world.x, world.y)) > 34) {
            continue;
        }
        if (spot.isOccupied()) {
            selectedTower = spot.getTower();
            selectedType = TOWER_NONE;
            message = std::string("Inspecting ") + TowerFactory::getName(selectedTower->getType()) + ".";
        } else if (selectedType != TOWER_NONE) {
            int cost = TowerFactory::getCost(selectedType);
            if (player.getGold() < cost) {
                message = "Not enough gold for the selected tower.";
            } else if (towers.place(selectedType, spot)) {
                player.spendGold(cost);
                selectedTower = spot.getTower();
                message = std::string(TowerFactory::getName(selectedType)) + " placed. Click a tower to inspect it.";
            } else {
                message = "Unable to build here.";
            }
        }
        return;
    }
    selectedTower = nullptr;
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
        }
        return;
    }
    if (action == HUD_REPAIR) {
        const int cost = tower.getRepairCost();
        if (cost < 0) {
            message = "Only damaged towers can be repaired.";
        } else if (player.spendGold(cost)) {
            tower.repair();
            message = "Tower repaired.";
        } else {
            message = "Not enough gold to repair.";
        }
        return;
    }
    const int choice = action == HUD_UPGRADE_ONE ? 1 : 2;
    const int cost = tower.getUpgradeCost(choice);
    if (cost < 0) {
        message = "That branch or tier is unavailable.";
    } else if (player.spendGold(cost)) {
        tower.upgrade(choice);
        message = std::string(tower.getUpgradeName(choice)) + " upgraded.";
    } else {
        message = "Not enough gold to upgrade.";
    }
}

void PlayState::updateEnemyAttacks(float dt) {
    for (int i = 0; i < enemyCount; ++i) {
        enemies[i]->attackTowers(dt, towers);
    }
    for (int i = 0; i < towers.getCount();) {
        Tower& tower = towers.getTower(i);
        if (tower.getHealth() == 0) {
            if (selectedTower == &tower) {
                selectedTower = nullptr;
            }
            towers.remove(&tower);
            message = "A tower was destroyed. Its platform is free.";
        } else {
            ++i;
        }
    }
}

void PlayState::update(float dt) {
    if (dt <= 0.f || building || paused || result != IN_PROGRESS) {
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
            const bool boss = enemies[i]->isBoss();
            int reward = enemies[i]->getReward();
            player.rewardGold(reward);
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
        enemies[i]->rallyNearby(dt, enemies, enemyCount);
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
            message = "Summoner called a Goblin.";
        }
    }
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

void PlayState::restartWave() {
    if (retriesLeft == 0) {
        return;
    }
    --retriesLeft;
    clearCombat();
    selectedTower = nullptr;
    selectedType = TOWER_NONE;
    while (towers.getCount() > 0) {
        towers.remove(&towers.getTower(0));
    }
    player = waveStartPlayer;
    for (int i = 0; i < waveTowerCount; ++i) {
        BuildSpot& pad = level.getSpot(wavePads[i]);
        if (towers.place(waveTypes[i], pad)) {
            Tower& tower = *pad.getTower();
            for (int tier = 1; tier < waveTiers[i]; ++tier) {
                tower.upgrade(waveBranches[i]);
            }
            tower.takeDamage(tower.getMaxHealth() - waveHealth[i]);
            tower.setTargetMode(waveTargetModes[i]);
        }
    }
    bossKilled = false;
    spawned = 0;
    result = IN_PROGRESS;
    paused = false;
    building = true;
    message = "Wave restored. Retries left: " + std::to_string(retriesLeft) + ".";
}

void PlayState::finishAttempt(AttemptResult outcome, const char* reason) {
    clearCombat();
    selectedTower = nullptr;
    selectedType = TOWER_NONE;
    result = outcome;
    message = reason;
    if (outcome == WON) {
        game.completeLevel(level.getNumber());
    }
}

int PlayState::getWaveCount() const {
    return campaign ? CAMPAIGN_WAVES : WAVE_COUNT;
}

int PlayState::getWaveSize() const {
    if (campaign) {
        int total = 0;
        for (int count : campaignWaves[level.getNumber() - 1][wave - 1]) {
            total += count;
        }
        return total;
    }
    if (enemyTrial) {
        return 5;
    }
    return wave == 1 ? 4 : 6;
}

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

void PlayState::updateWave(float dt) {
    if (wave > getWaveCount()) {
        return;
    }
    // Two demo waves: four Goblins, then three Goblins and three Orcs.
    const int waveSize = getWaveSize();
    if (spawned == waveSize) {
        if (enemyCount == 0) {
            if (campaign) {
                if (wave == CAMPAIGN_WAVES) {
                    if (bossKilled) {
                        finishAttempt(WON, level.getNumber() == 1 ? "Stone Pass unlocked." : "Campaign complete.");
                    } else {
                        finishAttempt(LOST, "Boss was still alive");
                    }
                } else {
                    ++wave;
                    spawned = 0;
                    building = true;
                    message = "Wave cleared. Build before starting the next wave.";
                }
                return;
            }
            if (enemyTrial) {
                wave = WAVE_COUNT + 1;
                message = "Enemy trial cleared. Return to the menu to replay.";
                return;
            }
            ++wave;
            spawned = 0;
            spawnTimer = 5.f;
            message = "Wave cleared. Prepare for the next wave.";
            if (wave > WAVE_COUNT) {
                message = "Both demo waves cleared. Return to the menu to replay.";
            }
        }
        return;
    }
    spawnTimer -= dt;
    if (spawnTimer <= 0.f && enemyCount < MAX_ENEMIES) {
        if (campaign) {
            enemies[enemyCount] = createCampaignEnemy();
        } else if (enemyTrial && spawned == 0) {
            enemies[enemyCount] = new ShadowRunner(level.getPath());
        } else if (enemyTrial && spawned == 1) {
            enemies[enemyCount] = new ShieldBearer(level.getPath());
        } else if (enemyTrial && spawned == 2) {
            enemies[enemyCount] = new Summoner(level.getPath());
        } else if ((enemyTrial && spawned == 4) || (!enemyTrial && wave == 2 && spawned % 2 == 1)) {
            enemies[enemyCount] = new Orc(level.getPath());
        } else {
            enemies[enemyCount] = new Goblin(level.getPath());
        }
        ++enemyCount;
        ++spawned;
        // Provisional campaign spawn pacing. Demo timing is unchanged.
        if (campaign) {
            spawnTimer = level.getNumber() == 1 ? 1.2f : 1.f;
        } else {
            spawnTimer += 1.6f;
        }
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
        }
    }
}

void PlayState::updateArrows(float dt) {
    for (int i = 0; i < arrowCount;) {
        if (arrows[i].update(dt, enemies, enemyCount)) {
            removeProjectile(i);
        } else {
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

void PlayState::drawCombat(sf::RenderWindow& window, const Assets& assets) const {
    for (int i = 0; i < enemyCount; ++i) {
        const Enemy& enemy = *enemies[i];
        enemy.draw(window, assets);
        if (enemy.isBoss() || enemy.getHealth() < enemy.getMaxHealth()) {
            const Vec2 feet = enemy.getPosition();
            const float fraction = float(enemy.getHealth()) / enemy.getMaxHealth();
            const float width = enemy.isBoss() ? 110.f : 40.f;
            const float height = enemy.isBoss() ? 133.f : 76.f;
            sf::RectangleShape healthBar({width * fraction, 5.f});
            healthBar.setPosition({feet.x - width / 2.f, feet.y - height});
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
    window.setView(level.mapView(window));
    assets.picture(window, level.getNumber() == 1 ? ART_GREEN : ART_STONE,
                   {0.f, 0.f}, {float(MAP_WIDTH), float(MAP_HEIGHT)});
    if (selectedTower) {
        float towerRange = selectedTower->getRange();
        Vec2 position = selectedTower->getPosition();
        sf::CircleShape circle(towerRange, 60);
        circle.setOrigin({towerRange, towerRange});
        circle.setPosition({position.x, position.y});
        circle.setFillColor(sf::Color(212, 166, 74, 20));
        circle.setOutlineThickness(1);
        circle.setOutlineColor(sf::Color(212, 166, 74, 130));
        window.draw(circle);
    }
    towers.draw(window, assets);
    drawCombat(window, assets);
    if (debugGeometry) {
        level.drawDebug(window);
    }
    window.setView(window.getDefaultView());
    std::string status = "Wave " + std::to_string(wave) + " / " + std::to_string(getWaveCount());
    if (result == LOST) {
        status = message;
    } else if (result == WON) {
        status = "Victory";
    } else if (wave > getWaveCount()) {
        status = enemyTrial ? "Enemy trial cleared" : "Demo waves cleared";
    } else if (enemyTrial) {
        status = "Enemy trial";
    }
    std::string countdown;
    if (building) {
        countdown = "Build phase";
    } else if (paused) {
        countdown = "Paused";
    } else if (result == IN_PROGRESS && wave <= getWaveCount()) {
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
    if (selectedTower && result == IN_PROGRESS) {
        inspection = hud.describeTower(*selectedTower);
    }
    hud.draw(window, assets, player, towers.getCount(), selectedType,
             status, countdown, inspection, message,
             result == IN_PROGRESS ? selectedTower : nullptr);
    if (campaign && result == IN_PROGRESS) {
        const char* label = building ? "Start Wave" : "Pause";
        if (paused) {
            label = "Resume";
        }
        drawButton(window, assets, campaignButton, label, true);
    }
    if (campaign && (paused || result != IN_PROGRESS)) {
        if (result == WON) {
            drawCampaignOverlay(window, assets, "Victory", message + "   Esc: menu");
        } else {
            std::string prompt = "Esc: menu";
            if (paused) {
                prompt = "P: resume   |   " + prompt;
            } else {
                prompt = "N: retry level   |   " + prompt;
            }
            if (retriesLeft > 0) {
                prompt += "   |   R: restart wave (" + std::to_string(retriesLeft) + ")";
            }
            drawCampaignOverlay(window, assets, paused ? "Paused" : "Defeat", prompt);
        }
    }
    if (!assets.hasApprovedFonts()) {
        std::string title = "Bastion Siege | " + status + " | Lives: " +
            std::to_string(player.getLives()) + " | Gold: " + std::to_string(player.getGold());
        if (!countdown.empty()) {
            title += " | " + countdown;
        }
        if (!inspection.empty()) {
            title += " | " + inspection;
        }
        if (title != windowTitle) {
            window.setTitle(title);
            windowTitle = title;
        }
    }
}
