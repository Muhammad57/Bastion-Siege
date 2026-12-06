// Owner: Muhammad Asif
#include "InfoGui.hpp"
#include "HowToPlayState.hpp"
#include "Game.hpp"

HowToPlayState::HowToPlayState(Game& owner)
    : GameState(owner) {
}

void HowToPlayState::handleEvent(const sf::Event& event) {
    if (const auto* key = event.getIf<sf::Event::KeyPressed>()) {
        if (key->code == sf::Keyboard::Key::Escape) {
            game.requestState(STATE_MENU);
        } else if (key->code == sf::Keyboard::Key::Left) {
            tab = (tab + 3) % 4;
        } else if (key->code == sf::Keyboard::Key::Right) {
            tab = (tab + 1) % 4;
        }
    }
    if (const auto* click = event.getIf<sf::Event::MouseButtonPressed>()) {
        if (click->button != sf::Mouse::Button::Left) {
            return;
        }
        const int action = instructionTabAt(game.getWindow().mapPixelToCoords(click->position));
        if (action >= 0) {
            game.getAudio().play(SOUND_CLICK);
        }
        if (action >= 0 && action < 4) {
            tab = action;
        } else if (action == 4) {
            tab = (tab + 3) % 4;
        } else if (action == 5) {
            tab = (tab + 1) % 4;
        } else if (action == 6) {
            game.requestState(STATE_MENU);
        }
    }
}

void HowToPlayState::update(float) {
}

void HowToPlayState::draw(sf::RenderWindow& window) {
    drawInstructions(window, game.getAssets(), tab);
}
