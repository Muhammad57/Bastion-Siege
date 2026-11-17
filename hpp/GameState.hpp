// Responsibility owner: Muhammad Al Kindi (assignment, not authorship).
#ifndef GAMESTATE_HPP
#define GAMESTATE_HPP

#include <SFML/Graphics.hpp>

class Game; // forward declaration: we only need to know that Game exists

// GameState is an ABSTRACT class: it describes what every screen must be
// able to do, but it cannot be created by itself.
// MenuState, PlayState and the other screens inherit from it.
class GameState {
protected:
    Game& game; // the Game that owns this screen (borrowed, never deleted here)

public:
    explicit GameState(Game& owner);

    // Virtual destructor: when Game deletes a screen through a GameState
    // pointer, the destructor of the REAL screen type runs.
    virtual ~GameState();

    // "= 0" makes these pure virtual: every screen MUST provide them.
    virtual void handleEvent(const sf::Event& event) = 0;
    virtual void update(float dt) = 0;
    virtual void draw(sf::RenderWindow& window) = 0;

    // A screen cannot be copied (copying would be meaningless).
    GameState(const GameState&) = delete;
    GameState& operator=(const GameState&) = delete;
};

#endif
