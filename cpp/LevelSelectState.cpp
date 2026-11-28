// Responsibility owner: Wasay Ali (assignment, not authorship).
#include "ScreenGui.hpp"
#include "LevelSelectState.hpp"
#include "Game.hpp"

LevelSelectState::LevelSelectState(Game& owner) : GameState(owner), buttons{}, buttonCount(3) {
    buttons[0] = new Button(160, 390, 420, 64, "Enter Green Valley");
    buttons[1] = new Button(700, 390, 420, 64, "Enter Stone Pass");
    buttons[2] = new Button(80, 565, 200, 56, "Back");
}

LevelSelectState::~LevelSelectState() {
    for (int i = 0; i < buttonCount; i++) {
        delete buttons[i];
    }
}

void LevelSelectState::handleEvent(const sf::Event& event) {
    if (const auto* key = event.getIf<sf::Event::KeyPressed>()) {
        if (key->code == sf::Keyboard::Key::F1) {
            mode = CAMPAIGN;
        } else if (key->code == sf::Keyboard::Key::F2) {
            mode = TWO_WAVE_DEMO;
        } else if (key->code == sf::Keyboard::Key::F4) {
            mode = ENEMY_TRIAL;
        } else if (key->code == sf::Keyboard::Key::Escape) {
            game.requestState(STATE_MENU);
        }
        return;
    }
    if (const auto* click = event.getIf<sf::Event::MouseButtonPressed>()) {
        if (click->button != sf::Mouse::Button::Left) {
            return;
        }
        sf::Vector2f clickPosition = game.getWindow().mapPixelToCoords(click->position);
        if (buttons[2]->contains(clickPosition)) {
            game.requestState(STATE_MENU);
        }
        for (int i = 0; i < 2; i++) {
            if (buttons[i]->contains(clickPosition) && game.canSelectLevel(i + 1, mode)) {
                game.selectLevel(i + 1, mode);
                game.requestState(STATE_PLAY);
            }
        }
    }
}

void LevelSelectState::update(float) {
}

void LevelSelectState::draw(sf::RenderWindow& window) {
    drawLevelSelect(window, game.getAssets(), buttons, mode, game.canSelectLevel(2, mode));
}
