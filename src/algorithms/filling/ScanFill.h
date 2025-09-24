#ifndef SCAN_FILL_H
#define SCAN_FILL_H

#include <SDL2/SDL.h>
#include "../../primitives/Polygon.h"
#include "../../primitives/Color.h"
class ScanFill {
public:
    static void fillPolygon(SDL_Renderer* renderer, const Polygon& polygon, Color color);
};

#endif