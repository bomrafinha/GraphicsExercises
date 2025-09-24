#ifndef BRESENHAM_H
#define BRESENHAM_H

#include <SDL2/SDL.h>
#include "../../primitives/Point.h"
#include "../../primitives/Color.h"

class Bresenham {
public:
    static void drawLine(SDL_Renderer* renderer, Point p1, Point p2, Color color);

    static void drawCircle(SDL_Renderer* renderer, Point center, int radius, Color color);
};

#endif