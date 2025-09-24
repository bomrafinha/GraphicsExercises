#ifndef TRANSFORM_H
#define TRANSFORM_H

#include "../../primitives/Polygon.h"
#include "../../primitives/Point.h"

class Transform {
public:
    static void translate(Polygon& polygon, int dx, int dy);

    static void scale(Polygon& polygon, Point pivot, float scaleX, float scaleY);

    static void rotate(Polygon& polygon, Point pivot, float angleDegrees);
};

#endif