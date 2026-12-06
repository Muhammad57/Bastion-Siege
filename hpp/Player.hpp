// Owner: Muhammad Asif
#ifndef PLAYER_HPP
#define PLAYER_HPP
#include "Constants.hpp"

// Tracks the current attempt and reads and writes the per-map high-score lists.
class Player {
private:
    int gold;
    int lives;
    int killPoints = 0;
    int wavesCleared = 0;
    int finalScore = -1;

public:
    Player();
    explicit Player(int startingGold);
    void startLevel(int startingGold = STARTING_GOLD);
    bool spendGold(int amount);
    void rewardGold(int amount);
    void loseLife();
    int getGold() const;
    int getLives() const;
    void scoreKill(bool boss);
    void clearWave();
    void finishScore(bool victory);
    int getScore() const;
    int getWavesCleared() const;

    static constexpr int MAX_HIGH_SCORES = 5;
    static bool insertHighScore(int scores[MAX_HIGH_SCORES], int score);
    static void loadHighScores(int scores[2][MAX_HIGH_SCORES]);
    static bool saveHighScores(const int scores[2][MAX_HIGH_SCORES]);
};
#endif
