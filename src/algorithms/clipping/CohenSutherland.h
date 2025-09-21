#ifndef COHEN_SUTHERLAND_H
#define COHEN_SUTHERLAND_H
#include "../../primitives/Point.h"

class CohenSutherland {
private:
    using OutCode = int;
    static const int INSIDE = 0, LEFT = 1, RIGHT = 2, BOTTOM = 4, TOP = 8;
    static OutCode computeOutCode(Point p, Point clipMin, Point clipMax);
public:
    // Assinatura corrigida para usar Pontos
    static bool clipLine(Point& p1, Point& p2, Point clipMin, Point clipMax);
};
#endif