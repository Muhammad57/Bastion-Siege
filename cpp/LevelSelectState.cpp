// Owner: Wasay Ali
#include "ScreenGui.hpp"
#include "LevelSelectState.hpp"
#include "Game.hpp"

LevelSelectState::LevelSelectState(Game& owner) : GameState(owner), buttons{}, buttonCount(3) {
    buttons[0] = new Button(183, 190, 446, 441);
    buttons[1] = new Button(652, 190, 446, 441);
    buttons[2] = new Button(18, 634, 190, 58);
}

LevelSelectState::~LevelSelectState() {
    for (int i = 0; i < buttonCount; i++) {
        delete buttons[i];
    }
}

void LevelSelectState::handleEvent(const sf::Event& event) {
    if (const auto* key = event.getIf<sf::Event::KeyPressed>()) {
        if (key->code == sf::Keyboard::Key::Escape) {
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
            game.getAudio().play(SOUND_CLICK);
            game.requestState(STATE_MENU);
        }
        for (int i = 0; i < 2; i++) {
            if (buttons[i]->contains(clickPosition)) {
                if (game.canSelectLevel(i + 1)) {
                    game.getAudio().play(SOUND_CLICK);
                    game.selectLevel(i + 1);
                    game.requestState(STATE_PLAY);
                } else {
                    game.getAudio().play(SOUND_INVALID);
                }
            }
        }
    }
}

void LevelSelectState::update(float) {
}

void LevelSelectState::draw(sf::RenderWindow& window) {
    drawLevelSelect(window, game.getAssets(), game.canSelectLevel(2), game.getHighScores(1)[0], game.getHighScores(2)[0]);
}
