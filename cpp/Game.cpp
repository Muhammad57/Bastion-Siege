// Owner: Wasay Ali
#include "Game.hpp"
#include "Level.hpp"
#include "MenuState.hpp"
#include "LevelSelectState.hpp"
#include "PlayState.hpp"
#include "HowToPlayState.hpp"
#include "InfoGui.hpp"
#include <algorithm>
#include <iostream>

Game::Game() : window(sf::VideoMode({WINDOW_WIDTH, WINDOW_HEIGHT}), "Bastion Siege", sf::Style::Titlebar | sf::Style::Close), currentState(nullptr), pendingState(STATE_NONE) {
    window.setKeyRepeatEnabled(false);
    window.setFramerateLimit(FRAME_RATE_LIMIT);
    if (!assets.isLoaded() || !assets.hasApprovedFonts()) {
        std::cerr << "Bastion Siege could not start. Run it from the game folder with the complete assets folder.\n";
        window.close();
        return;
    }
    Player::loadHighScores(highScores);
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
        applyWindowMode();
        update(dt);
        draw();
        applyPendingState();
    }
}

// Recreate the window only when a fullscreen change is pending.
void Game::applyWindowMode() {
    if (!pendingWindowMode) {
        return;
    }
    pendingWindowMode = false;
    if (fullscreen) {
        // A borderless desktop-sized window avoids switching the display mode.
        window.create(sf::VideoMode::getDesktopMode(), "Bastion Siege", sf::Style::None);
        window.setPosition({0, 0});
    } else {
        window.create(sf::VideoMode({WINDOW_WIDTH, WINDOW_HEIGHT}), "Bastion Siege",
                      sf::Style::Titlebar | sf::Style::Close);
    }
    window.setFramerateLimit(FRAME_RATE_LIMIT);
    window.setKeyRepeatEnabled(false);
    window.setView(uiView());
}

void Game::handleEvents() {
    while (const std::optional event = window.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            audio.stop();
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
    window.setView(uiView());
    window.clear(sf::Color(20, 17, 15));

    if (currentState != nullptr) {
        currentState->draw(window);
    }

    window.display();
}

void Game::requestState(StateId id) {
    pendingState = id;
}

// Replace the screen after its callbacks finish and release its old level afterwards.
void Game::applyPendingState() {
    if (pendingState == STATE_NONE) {
        return;
    }

    StateId id = pendingState;
    pendingState = STATE_NONE;

    if (id == STATE_EXIT) {
        audio.stop();
        window.close();
        return;
    }

    Level* oldLevel = level;
    if (id == STATE_PLAY) {
        Level* nextLevel = new Level(selectedLevel);
        if (!nextLevel->isLoaded()) {
            std::cerr << "Cannot load map coordinates: " << (selectedLevel == 2 ? "assets/stone-pass.txt" : "assets/green-valley.txt") << ". Restore the original coordinate file.\n";
            delete nextLevel;
            return;
        }
        level = nextLevel;
        const int gold = selectedLevel == 2 ? 240 : STARTING_GOLD;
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
    if (window.isOpen()) {
        audio.play(id == STATE_PLAY && selectedLevel == 2 ? MUSIC_STONE : MUSIC_MENU);
        audio.pauseMusic(false);
    }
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

// Fit the fixed UI dimensions while keeping the aspect ratio.
sf::View Game::uiView() const {
    sf::View view(sf::FloatRect({0.f, 0.f}, {float(WINDOW_WIDTH), float(WINDOW_HEIGHT)}));
    const sf::Vector2u size = window.getSize();
    if (size.x == 0 || size.y == 0) {
        return view;
    }
    const float scale = std::min(float(size.x) / WINDOW_WIDTH, float(size.y) / WINDOW_HEIGHT);
    const float width = WINDOW_WIDTH * scale / size.x;
    const float height = WINDOW_HEIGHT * scale / size.y;
    view.setViewport(sf::FloatRect({(1.f - width) / 2.f, (1.f - height) / 2.f}, {width, height}));
    return view;
}

bool Game::isFullscreen() const {
    return fullscreen;
}

bool Game::showsHealthBars() const {
    return healthBars;
}

void Game::toggleFullscreen() {
    fullscreen = !fullscreen;
    pendingWindowMode = !pendingWindowMode;
}

void Game::toggleHealthBars() {
    healthBars = !healthBars;
}

Audio& Game::getAudio() {
    return audio;
}

void Game::applyOption(OptionAction action) {
    switch (action) {
        case OPTION_FULLSCREEN:
            toggleFullscreen();
            break;
        case OPTION_HEALTH_BARS:
            toggleHealthBars();
            break;
        case OPTION_MUSIC_DOWN:
            audio.changeVolume(true, -5);
            break;
        case OPTION_MUSIC_UP:
            audio.changeVolume(true, 5);
            break;
        case OPTION_MUSIC_MUTE:
            audio.toggleMute(true);
            break;
        case OPTION_EFFECTS_DOWN:
            audio.changeVolume(false, -5);
            break;
        case OPTION_EFFECTS_UP:
            audio.changeVolume(false, 5);
            break;
        case OPTION_EFFECTS_MUTE:
            audio.toggleMute(false);
            break;
        default:
            return;
    }
    audio.play(SOUND_CLICK);
}

const Assets& Game::getAssets() const {
    return assets;
}

Player& Game::getPlayer() {
    return player;
}

Level& Game::getLevel() {
    return *level;
}

bool Game::canSelectLevel(int number) const {
    return number == 1 || (number == 2 && stonePassUnlocked);
}

void Game::selectLevel(int number) {
    if (canSelectLevel(number)) {
        selectedLevel = number;
    }
}

void Game::completeLevel(int number) {
    if (number == 1) {
        stonePassUnlocked = true;
    }
}

const int* Game::getHighScores(int levelNumber) const {
    return highScores[levelNumber - 1];
}

void Game::recordHighScore(int levelNumber, int score) {
    if (Player::insertHighScore(highScores[levelNumber - 1], score) &&
        !Player::saveHighScores(highScores)) {
        std::cerr << "Could not save Bastion Siege high scores. Scores remain available this session.\n";
    }
}

