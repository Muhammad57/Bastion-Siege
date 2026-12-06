// Owner: Wasay Ali
#ifndef MENUSTATE_HPP
#define MENUSTATE_HPP
#include "GameState.hpp"
#include "Button.hpp"

// Owns the main menu buttons and switches between the menu panels.
class MenuState : public GameState {
private:
    Button* buttons[7];
    enum Page { MAIN, OPTIONS, CREDITS, HIGH_SCORES };
    Page page = MAIN;
    int buttonCount;

public:
    explicit MenuState(Game& owner);
    ~MenuState() override;
    void handleEvent(const sf::Event& event) override;
    void update(float dt) override;
    void draw(sf::RenderWindow& window) override;
};
#endif
