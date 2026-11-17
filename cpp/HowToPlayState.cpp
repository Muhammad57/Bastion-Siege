// Responsibility owner: Wasay Ali (assignment, not authorship).
#include "InfoGui.hpp"
#include "HowToPlayState.hpp"
#include "Game.hpp"

HowToPlayState::HowToPlayState(Game& owner) : GameState(owner), buttons{}, buttonCount(1) {
    buttons[0] = new Button(80, 565, 200, 56, "Back");
}

HowToPlayState::~HowToPlayState() {
    delete buttons[0];
}

void HowToPlayState::handleEvent(const sf::Event& event) {
    if (const auto* click = event.getIf<sf::Event::MouseButtonPressed>()) {
        if (click->button == sf::Mouse::Button::Left &&
            buttons[0]->contains(game.getWindow().mapPixelToCoords(click->position))) {
            game.requestState(STATE_MENU);
        }
    }
}

void HowToPlayState::update(float) {
}

void HowToPlayState::draw(sf::RenderWindow& window) {
    drawInstructions(window, game.getAssets(), *buttons[0]);
}
