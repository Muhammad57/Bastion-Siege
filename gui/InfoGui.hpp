// Owner: Muhammad Asif
// Drawing functions borrow their parameters.
#ifndef INFOGUI_HPP
#define INFOGUI_HPP
#include "Assets.hpp"
#include "Button.hpp"

int instructionTabAt(sf::Vector2f point);
class Audio;

enum OptionAction : int {
    OPTION_NONE = -1, OPTION_BACK, OPTION_FULLSCREEN, OPTION_HEALTH_BARS,
    OPTION_MUSIC_DOWN, OPTION_MUSIC_UP, OPTION_MUSIC_MUTE,
    OPTION_EFFECTS_DOWN, OPTION_EFFECTS_UP, OPTION_EFFECTS_MUTE
};

OptionAction optionAt(sf::Vector2f point);
bool creditsBack(sf::Vector2f point);
void drawInstructions(sf::RenderWindow& window, const Assets& assets, int tab);
void drawOptions(sf::RenderWindow& window, const Assets& assets, bool fullscreen,
                 bool healthBars, const Audio& audio);
void drawCredits(sf::RenderWindow& window, const Assets& assets);

#endif
