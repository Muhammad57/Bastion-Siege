// Responsibility owner: Muhammad Al Kindi (assignment, not authorship).
#include "ScreenGui.hpp"
#include "MenuState.hpp"
#include "Game.hpp"

MenuState::MenuState(Game& owner) : GameState(owner), buttons{}, buttonCount(3) {
    const char* labels[] = {"Play", "How to Play", "Exit"};
    for (int i = 0; i < buttonCount; i++) {
        buttons[i] = new Button(480, 260.f + i * 80, 320, 56, labels[i]);
    }
}

MenuState::~MenuState() {
    for (int i = 0; i < buttonCount; i++) {
        delete buttons[i];
    }
}

void MenuState::handleEvent(const sf::Event& event) {
    if (const auto* click = event.getIf<sf::Event::MouseButtonPressed>()) {
        if (click->button != sf::Mouse::Button::Left) {
            return;
        }
        sf::Vector2f point = game.getWindow().mapPixelToCoords(click->position);
        StateId destinations[] = {STATE_LEVEL_SELECT, STATE_HOW_TO_PLAY, STATE_EXIT};
        for (int i = 0; i < buttonCount; i++) {
            if (buttons[i]->contains(point)) {
                game.requestState(destinations[i]);
            }
        }
    }
}

void MenuState::update(float) {
}

void MenuState::draw(sf::RenderWindow& window) {
    drawMenu(window, game.getAssets(), buttons, buttonCount);
}
