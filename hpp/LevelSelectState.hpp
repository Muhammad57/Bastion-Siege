// Owner: Wasay Ali
#ifndef LEVELSELECTSTATE_HPP
#define LEVELSELECTSTATE_HPP
#include "GameState.hpp"
#include "Button.hpp"

// Lets the player choose an unlocked map and return to the menu.
class LevelSelectState : public GameState {
private:
    Button* buttons[3];
    int buttonCount;

public:
    explicit LevelSelectState(Game& owner);
    ~LevelSelectState() override;
    void handleEvent(const sf::Event& event) override;
    void update(float dt) override;
    void draw(sf::RenderWindow& window) override;
};
#endif
