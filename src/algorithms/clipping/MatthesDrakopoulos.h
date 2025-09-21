#ifndef MATTHES_DRAKOPOULOS_H
#define MATTHES_DRAKOPOULOS_H

#include "../../primitives/Point.h"

class MatthesDrakopoulos {
public:
    // Assinatura corrigida para usar Pontos.
    static bool clipLine(Point& p1, Point& p2, Point clipMin, Point clipMax);
};

#endif