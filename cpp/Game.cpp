// Responsibility owner: Muhammad Al Kindi (assignment, not authorship).
#include "Game.hpp"
#include "Level.hpp"
#include "MenuState.hpp"
#include "LevelSelectState.hpp"
#include "PlayState.hpp"
#include "HowToPlayState.hpp"

Game::Game(): window(sf::VideoMode({WINDOW_WIDTH, WINDOW_HEIGHT}), "Bastion Siege"), currentState(nullptr), pendingState(STATE_NONE){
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
        } else if (currentState != nullptr) {
            currentState->handleEvent(*event);
        }
    }
}

void Game::update(float dt) {
    if (currentState != nullptr) {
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

    Level* oldLevel = nullptr;
    if (id == STATE_PLAY) {
        oldLevel = level;
        level = new Level(selectedLevel);
        player.startLevel();
    }
    GameState* newState = createState(id);
    if (newState == nullptr) {
        return; // Keep the current screen for an unknown state.
    }

    delete currentState; // safe: we are not inside that screen's code now
    currentState = newState;
    // The old PlayState is gone, so its borrowed map can now be deleted.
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

void Game::selectLevel(int number) {
    if (number == 2) {
        selectedLevel = 2;
    } else {
        selectedLevel = 1;
    }
}

