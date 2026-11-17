// Responsibility owner: Wasay Ali (assignment, not authorship).
#include "InfoGui.hpp"

// Display only the controls available in this interim version.
void drawInstructions(sf::RenderWindow& window, const Assets& assets, const Button& back) {
    assets.backdrop(window);
    assets.text(window, "THE ART OF DEFENCE", 310, 65, 48, sf::Color(212, 166, 74));
    const char* lines[] = {
        "Choose either map from the level selection screen.",
        "Each map opens with 150 gold and 10 displayed lives.",
        "Select Archer (50 gold), then click a free gold build pad.",
        "Click a placed tower to inspect its range and damage values.",
        "You cannot place a second tower on an occupied pad.",
        "Use Menu or Escape to leave the map.",
        "G: Goblin (fast, 40 health). O: Orc (slow, 120 health).",
        "Only one enemy at a time; wait until it reaches the castle.",
        "Arrival removes the enemy. No combat, waves or life loss.",
        "Opening a map again clears enemies and towers and resets gold."};
    for (int i = 0; i < 10; i++) {
        assets.text(window, lines[i], 90, 200.f + i * 34, 21);
    }
    back.draw(window, assets);
}
