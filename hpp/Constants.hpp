// Responsibility owner: Muhammad Al Kindi (assignment, not authorship).
#ifndef CONSTANTS_HPP
#define CONSTANTS_HPP

// Shared settings. 
constexpr unsigned int WINDOW_WIDTH = 1280;
constexpr unsigned int WINDOW_HEIGHT = 720;
constexpr unsigned int FRAME_RATE_LIMIT = 60;

constexpr int STARTING_GOLD = 150;
constexpr int STARTING_LIVES = 10;

// Fixed capacities for the manually managed arrays.
constexpr int MAX_TOWERS = 12;
constexpr int MAX_BUILD_SPOTS = 12;
constexpr int MAX_PATH_POINTS = 20;

enum TowerType { TOWER_ARCHER };

enum StateId {
    STATE_NONE,
    STATE_MENU,
    STATE_LEVEL_SELECT,
    STATE_PLAY,
    STATE_HOW_TO_PLAY,
    STATE_EXIT
};

#endif
