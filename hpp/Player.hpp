// Responsibility owner: Muhammad Al Kindi (assignment, not authorship).
#ifndef PLAYER_HPP
#define PLAYER_HPP
#include "Constants.hpp"

class Player {
private:
    int gold;
    int lives;

public:
    Player();
    void startLevel();
    bool spendGold(int amount);
    int getGold() const;
    int getLives() const;
};
#endif
