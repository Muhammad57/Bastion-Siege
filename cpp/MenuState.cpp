// Owner: Wasay Ali
#include "ScreenGui.hpp"
#include "MenuState.hpp"
#include "Game.hpp"
#include "InfoGui.hpp"

MenuState::MenuState(Game& owner) : GameState(owner), buttons{}, buttonCount(7) {
    for (int i = 0; i < 5; i++) {
        buttons[i] = new Button(44.f, 218.f + 80.f * i, 274.f, 72.f);
    }
    buttons[5] = new Button(1140, 646, 114, 46);
    buttons[6] = new Button(946, 646, 181, 46);
}

MenuState::~MenuState() {
    for (int i = 0; i < buttonCount; i++) {
        delete buttons[i];
    }
}

void MenuState::handleEvent(const sf::Event& event) {
    if (const auto* key = event.getIf<sf::Event::KeyPressed>()) {
        if (key->code == sf::Keyboard::Key::Escape && page != MAIN) {
            page = MAIN;
        }
    }
    if (const auto* click = event.getIf<sf::Event::MouseButtonPressed>()) {
        if (click->button != sf::Mouse::Button::Left) {
            return;
        }
        sf::Vector2f point = game.getWindow().mapPixelToCoords(click->position);
        if (page == OPTIONS) {
            const OptionAction action = optionAt(point);
            if (action == OPTION_BACK) {
                game.getAudio().play(SOUND_CLICK);
                page = MAIN;
            } else {
                game.applyOption(action);
            }
            return;
        }
        if (page == CREDITS) {
            if (creditsBack(point)) {
                game.getAudio().play(SOUND_CLICK);
                page = MAIN;
            }
            return;
        }
        if (page == HIGH_SCORES) {
            if (highScoresBack().contains(point)) {
                game.getAudio().play(SOUND_CLICK);
                page = MAIN;
            }
            return;
        }
        for (int i = 0; i < buttonCount; ++i) {
            if (buttons[i]->contains(point)) {
                game.getAudio().play(SOUND_CLICK);
                break;
            }
        }
        if (buttons[0]->contains(point) || buttons[1]->contains(point)) {
            game.requestState(STATE_LEVEL_SELECT);
        } else if (buttons[2]->contains(point)) {
            game.requestState(STATE_HOW_TO_PLAY);
        } else if (buttons[3]->contains(point)) {
            page = OPTIONS;
        } else if (buttons[4]->contains(point)) {
            page = CREDITS;
        } else if (buttons[5]->contains(point)) {
            game.requestState(STATE_EXIT);
        } else if (buttons[6]->contains(point)) {
            page = HIGH_SCORES;
        }
    }
}

void MenuState::update(float) {
}

void MenuState::draw(sf::RenderWindow& window) {
    if (page == OPTIONS) {
        drawOptions(window, game.getAssets(), game.isFullscreen(), game.showsHealthBars(), game.getAudio());
    } else if (page == CREDITS) {
        drawCredits(window, game.getAssets());
    } else if (page == HIGH_SCORES) {
        drawMenu(window, game.getAssets(), buttons, buttonCount);
        drawHighScores(window, game.getAssets(), game.getHighScores(1), game.getHighScores(2));
    } else {
        drawMenu(window, game.getAssets(), buttons, buttonCount);
    }
}
