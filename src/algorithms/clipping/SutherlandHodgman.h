#ifndef SUTHERLAND_HODGMAN_H
#define SUTHERLAND_HODGMAN_H

#include "../../primitives/Polygon.h"
#include "../../primitives/Point.h"

class SutherlandHodgman {
public:
    static Polygon clipPolygon(const Polygon& subjectPolygon, Point clipMin, Point clipMax);
};

#endif