// Responsibility owner: Muhammad Al Kindi (assignment, not authorship).
#include "PlayState.hpp"
#include "Game.hpp"
#include "TowerFactory.hpp"
#include "Goblin.hpp"
#include "Orc.hpp"

PlayState::PlayState(Game& owner)
    : GameState(owner), level(owner.getLevel()), player(owner.getPlayer()),
      selectedTower(nullptr), enemy(nullptr), archerSelected(false),
      message("Select Archer, then choose a free build pad.") {
}

PlayState::~PlayState() {
    delete enemy;
    enemy = nullptr;
    selectedTower = nullptr;
    // TowerManager deletes its towers while Game still keeps this Level alive.
}

void PlayState::handleEvent(const sf::Event& event) {
    if (const auto* key = event.getIf<sf::Event::KeyPressed>()) {
        if (key->code == sf::Keyboard::Key::Escape) {
            game.requestState(STATE_MENU);
            return;
        }
        if (key->code == sf::Keyboard::Key::G || key->code == sf::Keyboard::Key::O) {
            if (enemy == nullptr) {
                if (key->code == sf::Keyboard::Key::G) {
                    enemy = new Goblin(level.getPath());
                } else {
                    enemy = new Orc(level.getPath());
                }
                message = "Enemy health " + std::to_string(enemy->getHealth()) +
                          " / speed " + std::to_string(int(enemy->getSpeed())) +
                          " / movement only, no combat";
            }
            return;
        }
    }

    const auto* click = event.getIf<sf::Event::MouseButtonPressed>();
    if (!click || click->button != sf::Mouse::Button::Left) {
        return;
    }
    sf::Vector2f position = game.getWindow().mapPixelToCoords(click->position);
    HudAction action = hud.handleClick(position);
    if (action == HUD_MENU) {
        game.requestState(STATE_MENU);
        return;
    }
    if (action == HUD_ARCHER) {
        archerSelected = !archerSelected;
        selectedTower = nullptr;
        if (archerSelected) {
            message = "Archer costs 50 gold. Choose a free pad.";
        } else {
            message = "Archer selection cancelled.";
        }
        return;
    }

    for (int i = 0; i < level.getSpotCount(); i++) {
        BuildSpot& spot = level.getSpot(i);
        if (spot.getPosition().distance(Vec2(position.x, position.y)) > 28) {
            continue;
        }
        if (spot.isOccupied()) {
            selectedTower = spot.getTower();
            archerSelected = false;
            message = "Archer / damage " + std::to_string(selectedTower->getDamage()) +
                      " / range " + std::to_string(int(selectedTower->getRange())) +
                      " / stats only";
        } else if (archerSelected) {
            int cost = TowerFactory::getCost(TOWER_ARCHER);
            if (player.getGold() < cost) {
                message = "Not enough gold: Archer costs 50.";
            } else if (towers.place(TOWER_ARCHER, spot)) {
                player.spendGold(cost);
                selectedTower = spot.getTower();
                message = "Archer placed. Click a tower to inspect its information.";
            } else {
                message = "Unable to build here.";
            }
        }
        return;
    }
    selectedTower = nullptr;
}

void PlayState::update(float dt) {
    if (enemy != nullptr) {
        enemy->update(dt);
        if (enemy->hasArrived()) {
            delete enemy;
            enemy = nullptr;
            message = "Enemy reached the castle. Lives unchanged. Press G or O again.";
        }
    }
}

void PlayState::draw(sf::RenderWindow& window) {
    level.draw(window);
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
    towers.draw(window);
    if (enemy != nullptr) {
        enemy->draw(window);
    }
    hud.draw(window, game.getAssets(), player, level, towers.getCount(), archerSelected, message);
}
