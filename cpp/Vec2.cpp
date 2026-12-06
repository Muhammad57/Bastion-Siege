// Owner: Wasay Ali
#include "Vec2.hpp"
#include <cmath>

Vec2::Vec2() : Vec2(0.f, 0.f) {
}

Vec2::Vec2(float xValue, float yValue) : x(xValue), y(yValue) {
}

float Vec2::getX() const {
    return x;
}

float Vec2::getY() const {
    return y;
}

Vec2 Vec2::operator+(const Vec2& other) const {
    return Vec2(x + other.x, y + other.y);
}

Vec2 Vec2::operator-(const Vec2& other) const {
    return Vec2(x - other.x, y - other.y);
}

Vec2 Vec2::operator*(float scale) const {
    return Vec2(x * scale, y * scale);
}

float Vec2::length() const {
    return std::sqrt(x * x + y * y);
}

float Vec2::distance(const Vec2& other) const {
    return (*this - other).length();
}
