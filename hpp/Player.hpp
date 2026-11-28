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
    void startLevel(int startingGold = STARTING_GOLD);
    bool spendGold(int amount);
    void rewardGold(int amount);
    void loseLife();
    int getGold() const;
    int getLives() const;
};
#endif
