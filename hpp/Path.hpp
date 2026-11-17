// Responsibility owner: Muhammad Asif (assignment, not authorship).
#ifndef PATH_HPP
#define PATH_HPP
#include "Vec2.hpp"
#include "Constants.hpp"

class Path {
private:
    Vec2* points;
    int count;

public:
    Path();
    ~Path();
    Path(const Path& other);
    Path& operator=(const Path& other);
    bool addPoint(Vec2 point);
    int getCount() const;
    Vec2 getPoint(int index) const;
};
#endif
