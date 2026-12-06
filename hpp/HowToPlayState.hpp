// Owner: Muhammad Asif
#ifndef HOWTOPLAYSTATE_HPP
#define HOWTOPLAYSTATE_HPP
#include "GameState.hpp"

// Handles navigation between the four tutorial tabs.
class HowToPlayState : public GameState {
private:
    int tab = 0;

public:
    explicit HowToPlayState(Game& owner);
    void handleEvent(const sf::Event& event) override;
    void update(float dt) override;
    void draw(sf::RenderWindow& window) override;
};
#endif
