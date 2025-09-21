#ifndef TRANSFORM_H
#define TRANSFORM_H

#include "../../primitives/Polygon.h"
#include "../../primitives/Point.h"

// Classe de alto nível para aplicar transformações a polígonos.
class Transform {
public:
    // Translada um polígono por (dx, dy)
    static void translate(Polygon& polygon, int dx, int dy);

    // Redimensiona um polígono em torno de um ponto pivô
    static void scale(Polygon& polygon, Point pivot, float scaleX, float scaleY);

    // Rotaciona um polígono em torno de um ponto pivô
    static void rotate(Polygon& polygon, Point pivot, float angleDegrees);
};

#endif