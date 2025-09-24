#ifndef REGULAR_POLYGON_DATA_H
#define REGULAR_POLYGON_DATA_H

#include "../primitives/Point.h"

struct RegularPolygonData {
    Point center;
    int radius;
    int sides;

    RegularPolygonData(Point c = {0,0}, int r = 0, int s = 3)
        : center(c), radius(r), sides(s) {}
};

#endif
