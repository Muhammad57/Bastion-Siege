// Responsibility owner: Muhammad Al Kindi (assignment, not authorship).
#include "Player.hpp"

Player::Player() : gold(STARTING_GOLD), lives(STARTING_LIVES) {
}

void Player::startLevel(int startingGold) {
    gold = startingGold;
    lives = STARTING_LIVES;
}

bool Player::spendGold(int amount) {
    if (amount < 0 || gold < amount) {
        return false;
    }
    gold -= amount;
    return true;
}

void Player::rewardGold(int amount) {
    gold += amount;
}

void Player::loseLife() {
    if (lives > 0) {
        --lives;
    }
}

int Player::getGold() const {
    return gold;
}

int Player::getLives() const {
    return lives;
}
