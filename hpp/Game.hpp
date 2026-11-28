// Responsibility owner: Muhammad Al Kindi (assignment, not authorship).
#ifndef GAME_HPP
#define GAME_HPP

#include <SFML/Graphics.hpp>
#include "Constants.hpp"
#include "GameState.hpp"
#include "Assets.hpp"
#include "Player.hpp"
class Level;

// Game owns the window and runs the main loop.
// It always has ONE current screen (a GameState) and passes events,
// updates and drawing to it.
class Game {
private:
    sf::RenderWindow window;
    Assets assets;
    Player player;
    Level* level = nullptr;
    int selectedLevel = 1;
    PlayMode playMode = CAMPAIGN;
    bool stonePassUnlocked = false;
    GameState* currentState; // OWNED by Game: created with new, deleted by Game
    StateId pendingState;    // screen requested for the end of this frame

    void handleEvents();
    void update(float dt);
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
    Assets& getAssets();
    Player& getPlayer();
    Level& getLevel();
    bool canSelectLevel(int number, PlayMode mode) const;
    void selectLevel(int number, PlayMode mode = CAMPAIGN);
    PlayMode getPlayMode() const;
    void completeLevel(int number);
};

#endif
