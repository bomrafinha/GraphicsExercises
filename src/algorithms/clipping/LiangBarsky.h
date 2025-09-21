#ifndef LIANG_BARSKY_H
#define LIANG_BARSKY_H
#include "../../primitives/Point.h"

class LiangBarsky {
public:
    // Assinatura corrigida para usar Pontos
    static bool clipLine(Point& p1, Point& p2, Point clipMin, Point clipMax);
};
#endif