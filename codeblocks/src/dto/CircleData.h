#ifndef CIRCLE_DATA_H
#define CIRCLE_DATA_H

#include "../primitives/Point.h"

struct CircleData {
    Point center;
    int radius;

    CircleData(Point c = {0,0}, int r = 0) : center(c), radius(r) {}
};

#endif
