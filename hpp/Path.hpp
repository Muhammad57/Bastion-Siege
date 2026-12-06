// Owner: Wasay Ali
#ifndef PATH_HPP
#define PATH_HPP
#include "Vec2.hpp"
#include "Constants.hpp"

// Owns a fixed-capacity array of map waypoints and copies it independently.
class Path {
private:
    Vec2* points;
    int count;

public:
    Path();
    explicit Path(Vec2 firstPoint);
    ~Path();
    Path(const Path& other);
    Path& operator=(const Path& other);
    bool addPoint(Vec2 point);
    int getCount() const;
    Vec2 getPoint(int index) const;
};
#endif
