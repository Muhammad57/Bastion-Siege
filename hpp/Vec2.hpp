// Owner: Wasay Ali
#ifndef VEC2_HPP
#define VEC2_HPP

// A small value for positions and distances in map coordinates.
class Vec2 {
private:
    float x;
    float y;

public:
    Vec2();
    Vec2(float xValue, float yValue);
    float getX() const;
    float getY() const;
    Vec2 operator+(const Vec2& other) const;
    Vec2 operator-(const Vec2& other) const;
    Vec2 operator*(float scale) const;
    float length() const;
    float distance(const Vec2& other) const;
};
#endif
