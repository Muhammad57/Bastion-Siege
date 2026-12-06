// Owner: Muhammad Asif
#include "Player.hpp"
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <sstream>

Player::Player() : Player(STARTING_GOLD) {
}

Player::Player(int startingGold) : gold(startingGold), lives(STARTING_LIVES) {
}

void Player::startLevel(int startingGold) {
    *this = Player(startingGold);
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

// Award kill points for the released scoring formula. Gold and lives are tracked separately.
void Player::scoreKill(bool boss) {
    if (finalScore >= 0) {
        return;
    }
    if (boss) {
        killPoints += 100;
    } else {
        killPoints += 10;
    }
}

void Player::clearWave() {
    if (finalScore < 0) {
        ++wavesCleared;
    }
}

void Player::finishScore(bool victory) {
    if (finalScore < 0) {
        finalScore = getScore();
        if (victory) {
            finalScore += 250;
        }
    }
}

int Player::getScore() const {
    if (finalScore >= 0) {
        return finalScore;
    }
    return killPoints + 100 * wavesCleared + 10 * lives + gold;
}

int Player::getWavesCleared() const {
    return wavesCleared;
}

namespace {
std::filesystem::path highScoreFile() {
    const char* appData = std::getenv("LOCALAPPDATA");
    if (appData == nullptr || *appData == '\0') {
        return {};
    }
    std::filesystem::path folder(appData);
    if (!folder.is_absolute()) {
        return {};
    }
    return folder / "BastionSiege" / "highscores.txt";
}
}

bool Player::insertHighScore(int scores[MAX_HIGH_SCORES], int score) {
    for (int i = 0; i < MAX_HIGH_SCORES; ++i) {
        if (score > scores[i]) {
            for (int j = MAX_HIGH_SCORES - 1; j > i; --j) {
                scores[j] = scores[j - 1];
            }
            scores[i] = score;
            return true;
        }
    }
    return false;
}

// Read one score record at a time and skip rows with invalid or extra values.
void Player::loadHighScores(int scores[2][MAX_HIGH_SCORES]) {
    const auto path = highScoreFile();
    if (path.empty()) {
        return;
    }
    std::ifstream file(path);
    std::string line;
    while (std::getline(file, line)) {
        std::istringstream row(line);
        std::string level;
        int score;
        std::string extra;
        if (row >> level >> score && !(row >> extra) &&
            (level == "1" || level == "2") && score > 0) {
            const int map = level == "1" ? 0 : 1;
            insertHighScore(scores[map], score);
        }
    }
}

bool Player::saveHighScores(const int scores[2][MAX_HIGH_SCORES]) {
    const auto path = highScoreFile();
    if (path.empty()) {
        return false;
    }
    std::error_code error;
    std::filesystem::create_directories(path.parent_path(), error);
    if (error) {
        return false;
    }

    // Write a complete replacement before touching the previous score file.
    auto temporary = path;
    temporary += ".tmp";
    std::ofstream file(temporary);
    if (!file) {
        return false;
    }
    for (int level = 0; level < 2; ++level) {
        for (int i = 0; i < MAX_HIGH_SCORES && scores[level][i] > 0; ++i) {
            file << level + 1 << ' ' << scores[level][i] << '\n';
        }
    }
    file.close();
    if (file) {
        std::filesystem::rename(temporary, path, error);
        if (!error) {
            return true;
        }
    }
    std::filesystem::remove(temporary, error);
    return false;
}
