// Owner: Wasay Ali
#include "Path.hpp"

Path::Path() : points(new Vec2[MAX_PATH_POINTS]), count(0) {
}

Path::Path(Vec2 firstPoint) : points(new Vec2[MAX_PATH_POINTS]), count(1) {
    points[0] = firstPoint;
}

Path::~Path() {
    delete[] points;
}

// Copy the waypoint values into a separately owned array.
Path::Path(const Path& other) : points(new Vec2[MAX_PATH_POINTS]), count(other.count) {
    for (int i = 0; i < count; i++) {
        points[i] = other.points[i];
    }
}

Path& Path::operator=(const Path& other) {
    if (this == &other) {
        return *this;
    }
    // Existing storage always has MAX_PATH_POINTS slots.
    for (int i = 0; i < other.count; i++) {
        points[i] = other.points[i];
    }
    count = other.count;
    return *this;
}

bool Path::addPoint(Vec2 point) {
    if (count >= MAX_PATH_POINTS) {
        return false;
    }
    points[count] = point;
    count++;
    return true;
}

int Path::getCount() const {
    return count;
}

Vec2 Path::getPoint(int index) const {
    if (index >= 0 && index < count) {
        return points[index];
    }
    return Vec2();
}
