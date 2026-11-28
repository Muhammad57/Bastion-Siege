// Responsibility owner: Muhammad Al Kindi (assignment, not authorship).
#include "Game.hpp"
#include "Level.hpp"
#include "MenuState.hpp"
#include "LevelSelectState.hpp"
#include "PlayState.hpp"
#include "HowToPlayState.hpp"
#include <iostream>

Game::Game(): window(sf::VideoMode({WINDOW_WIDTH, WINDOW_HEIGHT}), "Bastion Siege", sf::Style::Titlebar | sf::Style::Close), currentState(nullptr), pendingState(STATE_NONE){
    window.setKeyRepeatEnabled(false);
    window.setFramerateLimit(FRAME_RATE_LIMIT);
    if (!assets.isLoaded()) {
        window.close();
    }
    requestState(STATE_MENU);
    applyPendingState();
}

Game::~Game() {
    // Game owns the current screen, so Game deletes it.
    delete currentState;
    currentState = nullptr;
    delete level;
    level = nullptr;
}

void Game::run() {
    sf::Clock clock;

    while (window.isOpen()) {
        // dt = seconds since the previous frame
        float dt = clock.restart().asSeconds();
        if (dt > 0.05f) {
            dt = 0.05f; // avoid a huge jump if the window was dragged or paused
        }

        handleEvents();
        if (!window.isOpen()) {
            break;
        }

        update(dt);
        draw();
        applyPendingState();
    }
}

void Game::handleEvents() {
    while (const std::optional event = window.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            window.close();
        } else if (currentState != nullptr && pendingState == STATE_NONE) {
            currentState->handleEvent(*event);
        }
    }
}

void Game::update(float dt) {
    // Once the player asks to leave, the outgoing screen cannot advance combat.
    if (currentState != nullptr && pendingState == STATE_NONE) {
        currentState->update(dt);
    }
}

void Game::draw() {
    window.clear(sf::Color(20, 17, 15));

    if (currentState != nullptr) {
        currentState->draw(window);
    }

    window.display();
}

void Game::requestState(StateId id) {
    pendingState = id;
}

void Game::applyPendingState() {
    if (pendingState == STATE_NONE) {
        return;
    }

    StateId id = pendingState;
    pendingState = STATE_NONE;

    if (id == STATE_EXIT) {
        window.close();
        return;
    }

    Level* oldLevel = level;
    if (id == STATE_PLAY) {
        Level* nextLevel = new Level(selectedLevel);
        if (!nextLevel->isLoaded()) {
            std::cerr << "Cannot load approved map geometry.\n";
            delete nextLevel;
            return;
        }
        level = nextLevel;
        const int gold = playMode == CAMPAIGN && selectedLevel == 2 ? 240 : STARTING_GOLD;
        player.startLevel(gold);
    }
    GameState* newState = createState(id);
    if (newState == nullptr) {
        return; // Keep the current screen for an unknown state.
    }

    delete currentState; // safe: we are not inside that screen's code now
    currentState = newState;
    window.setTitle("Bastion Siege");
    // The old PlayState is gone, so its borrowed map can now be deleted.
    if (id != STATE_PLAY) {
        level = nullptr;
    }
    delete oldLevel;
}

GameState* Game::createState(StateId id) {
    // Game creates and owns each screen.
    switch (id) {
        case STATE_MENU:
            return new MenuState(*this);
        case STATE_LEVEL_SELECT:
            return new LevelSelectState(*this);
        case STATE_PLAY:
            return new PlayState(*this);
        case STATE_HOW_TO_PLAY:
            return new HowToPlayState(*this);
        default:
            return nullptr;
    }
}

sf::RenderWindow& Game::getWindow() {
    return window;
}

Assets& Game::getAssets() {
    return assets;
}

Player& Game::getPlayer() {
    return player;
}

Level& Game::getLevel() {
    return *level;
}

bool Game::canSelectLevel(int number, PlayMode mode) const {
    return number == 1 || (number == 2 && (stonePassUnlocked || mode != CAMPAIGN));
}

void Game::selectLevel(int number, PlayMode mode) {
    if (canSelectLevel(number, mode)) {
        selectedLevel = number;
        playMode = mode;
    }
}

PlayMode Game::getPlayMode() const {
    return playMode;
}

void Game::completeLevel(int number) {
    if (number == 1 && playMode == CAMPAIGN) {
        stonePassUnlocked = true;
    }
}

