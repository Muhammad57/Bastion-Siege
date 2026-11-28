// Responsibility owner: Wasay Ali (assignment, not authorship).
#ifndef LEVELSELECTSTATE_HPP
#define LEVELSELECTSTATE_HPP
#include "GameState.hpp"
#include "Constants.hpp"
#include "Button.hpp"

class LevelSelectState : public GameState {
private:
    Button* buttons[3];
    int buttonCount;
    PlayMode mode = CAMPAIGN;

public:
    explicit LevelSelectState(Game& owner);
    ~LevelSelectState() override;
    void handleEvent(const sf::Event& event) override;
    void update(float dt) override;
    void draw(sf::RenderWindow& window) override;
};
#endif
