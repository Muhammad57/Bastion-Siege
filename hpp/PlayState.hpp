// Responsibility owner: Muhammad Al Kindi (assignment, not authorship).
#ifndef PLAYSTATE_HPP
#define PLAYSTATE_HPP
#include "GameState.hpp"
#include "Hud.hpp"
#include "TowerManager.hpp"
#include "Enemy.hpp"

class PlayState : public GameState {
private:
    Level& level;
    Player& player;
    Hud hud;
    TowerManager towers;
    Tower* selectedTower;
    Enemy* enemy; // Owned by this screen; only one enemy can exist at a time.
    bool archerSelected;
    std::string message;

public:
    explicit PlayState(Game& owner);
    ~PlayState() override;
    void handleEvent(const sf::Event& event) override;
    void update(float dt) override;
    void draw(sf::RenderWindow& window) override;
};
#endif
