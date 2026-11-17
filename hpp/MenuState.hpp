// Responsibility owner: Muhammad Al Kindi (assignment, not authorship).
#ifndef MENUSTATE_HPP
#define MENUSTATE_HPP
#include "GameState.hpp"
#include "Button.hpp"

class MenuState : public GameState {
private:
    Button* buttons[3];
    int buttonCount;

public:
    explicit MenuState(Game& owner);
    ~MenuState() override;
    void handleEvent(const sf::Event& event) override;
    void update(float dt) override;
    void draw(sf::RenderWindow& window) override;
};
#endif
