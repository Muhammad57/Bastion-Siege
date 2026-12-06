// Owner: Wasay Ali
#include "BuildSpot.hpp"

BuildSpot::BuildSpot() : BuildSpot(Vec2()) {
}

BuildSpot::BuildSpot(const Vec2& center) : position(center), tower(nullptr) {
}

void BuildSpot::setPosition(Vec2 value) {
    position = value;
}

Vec2 BuildSpot::getPosition() const {
    return position;
}

bool BuildSpot::isOccupied() const {
    return tower != nullptr;
}

Tower* BuildSpot::getTower() const {
    return tower;
}

void BuildSpot::setTower(Tower* value) {
    tower = value;
}
