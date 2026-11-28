// Responsibility owner: Wasay Ali (assignment, not authorship).
#include "InfoGui.hpp"

// Explain campaign controls and the separate test modes.
void drawInstructions(sf::RenderWindow& window, const Assets& assets, const Button& back) {

    assets.text(window, "THE ART OF DEFENCE", 310, 65, 48, sf::Color(212, 166, 74), true);
    const char* lines[] = {
        "Win Green Valley to unlock Stone Pass. Both start with 10 lives.",
        "Build between waves. Click Start Wave or press Enter when ready.",
        "Select Archer, Cannon or Frost, then click a free build pad.",
        "Archer fires arrows, Cannon deals splash damage, Frost slows enemies.",
        "Click a tower for upgrades, repair or sale. Each tower can choose one branch.",
        "Use Menu or Escape to leave the map.",
        "Press P to pause. R restarts the wave (three retries per level).",
        "Select a placed tower and press T to cycle First, Last, Strongest and Weakest.",
        "The boss must die and all four waves must end. A boss escape means defeat.",
        "N retries a lost level. F2 and F4 in Level Select open separate test modes."};
    for (int i = 0; i < 10; i++) {
        assets.text(window, lines[i], 90, 200.f + i * 34, 21);
    }
    back.draw(window, assets);
    assets.picture(window, ART_HOME, back.getBounds().position + sf::Vector2f(5.f, 5.f),
                   {46.f, 46.f});
}
