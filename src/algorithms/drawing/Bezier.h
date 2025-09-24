#ifndef BEZIER_H
#define BEZIER_H

#include <SDL2/SDL.h>
#include <vector>
#include "../../primitives/Point.h"
#include "../../primitives/Color.h"

class Bezier {
public:
    static void drawCurve(SDL_Renderer* renderer, Point p0, Point p1, Point p2, Point p3, Color color);
    
    static Point getCubicBezierPoint(float t, Point p0, Point p1, Point p2, Point p3);
};

#endif