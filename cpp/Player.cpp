// Responsibility owner: Muhammad Al Kindi (assignment, not authorship).
#include "Player.hpp"

Player::Player() : gold(STARTING_GOLD), lives(STARTING_LIVES) {
}

void Player::startLevel() {
    gold = STARTING_GOLD;
    lives = STARTING_LIVES;
}

bool Player::spendGold(int amount) {
    if (amount < 0 || gold < amount) {
        return false;
    }
    gold -= amount;
    return true;
}

int Player::getGold() const {
    return gold;
}

int Player::getLives() const {
    return lives;
}
