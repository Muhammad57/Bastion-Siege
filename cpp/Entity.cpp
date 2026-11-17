// Responsibility owner: Muhammad Al Kindi (assignment, not authorship).
#include "Entity.hpp"

Entity::Entity(Vec2 startPosition) : position(startPosition) {
}

Entity::~Entity() {
}

Vec2 Entity::getPosition() const {
    return position;
}
