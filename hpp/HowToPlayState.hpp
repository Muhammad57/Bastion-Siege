// Responsibility owner: Wasay Ali (assignment, not authorship).
#ifndef HOWTOPLAYSTATE_HPP
#define HOWTOPLAYSTATE_HPP
#include "GameState.hpp"
#include "Button.hpp"

class HowToPlayState : public GameState {
private:
    Button* buttons[4];
    int buttonCount;

public:
    explicit HowToPlayState(Game& owner);
    ~HowToPlayState() override;
    void handleEvent(const sf::Event& event) override;
    void update(float dt) override;
    void draw(sf::RenderWindow& window) override;
};
#endif
