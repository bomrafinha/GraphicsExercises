#ifndef REGULAR_POLYGON_DATA_H
#define REGULAR_POLYGON_DATA_H

#include "../primitives/Point.h"

// DTO: Contêiner para os dados que definem um polígono regular.
struct RegularPolygonData {
    Point center;
    int radius;
    int sides; // Número de lados

    RegularPolygonData(Point c = {0,0}, int r = 0, int s = 3)
        : center(c), radius(r), sides(s) {}
};

#endif