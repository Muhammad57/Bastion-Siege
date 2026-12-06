// Owner: Muhammad Al Kindi
#include "Entity.hpp"

Entity::Entity() : position() {
}

Entity::Entity(Vec2 startPosition) : position(startPosition) {
}

Entity::~Entity() {
}

Vec2 Entity::getPosition() const {
    return position;
}
