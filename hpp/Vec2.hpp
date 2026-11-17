// Responsibility owner: Muhammad Asif (assignment, not authorship).
#ifndef VEC2_HPP
#define VEC2_HPP

class Vec2 {
public:
    float x;
    float y;
    Vec2(float xValue = 0, float yValue = 0);
    Vec2 operator+(const Vec2& other) const;
    Vec2 operator-(const Vec2& other) const;
    Vec2 operator*(float scale) const;
    float length() const;
    float distance(const Vec2& other) const;
};
#endif
