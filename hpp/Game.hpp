// Owner: Wasay Ali
#ifndef GAME_HPP
#define GAME_HPP

#include <SFML/Graphics.hpp>
#include "Constants.hpp"
#include "GameState.hpp"
#include "Assets.hpp"
#include "Player.hpp"
#include "Audio.hpp"
enum OptionAction : int;
class Level;

// Game owns the window and runs the main loop.
// It always has ONE current screen (a GameState) and passes events,
// updates and drawing to it.
class Game {
private:
    sf::RenderWindow window;
    Assets assets;
    Audio audio;
    Player player;
    int highScores[2][Player::MAX_HIGH_SCORES]{};
    Level* level = nullptr;
    int selectedLevel = 1;
    bool stonePassUnlocked = false;
    bool fullscreen = false;
    bool healthBars = true;
    bool pendingWindowMode = false;
    GameState* currentState; // OWNED by Game: created with new, deleted by Game
    StateId pendingState;    // screen requested for the end of this frame

    void handleEvents();
    void update(float dt);
    void applyWindowMode();
    void draw();
    void applyPendingState();
    GameState* createState(StateId id); // returns a new screen, or nullptr

public:
    Game();
    ~Game();

    // The Game owns a raw pointer, so copying a Game is not allowed.
    Game(const Game&) = delete;
    Game& operator=(const Game&) = delete;

    void run(); // the main loop

    // Screens call this to ask for a different screen. The switch happens
    // at the end of the frame, never in the middle of a screen's own code.
    void requestState(StateId id);

    sf::RenderWindow& getWindow();
    sf::View uiView() const;
    bool isFullscreen() const;
    bool showsHealthBars() const;
    void toggleFullscreen();
    void toggleHealthBars();
    const Assets& getAssets() const;
    Audio& getAudio();
    void applyOption(OptionAction action);
    Player& getPlayer();
    Level& getLevel();
    bool canSelectLevel(int number) const;
    void selectLevel(int number);
    void completeLevel(int number);
    const int* getHighScores(int levelNumber) const;
    void recordHighScore(int levelNumber, int score);
};

#endif
