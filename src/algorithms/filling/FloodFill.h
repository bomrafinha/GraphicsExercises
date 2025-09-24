#ifndef FLOOD_FILL_H
#define FLOOD_FILL_H

#include <SDL2/SDL.h>
#include "../../primitives/Point.h"
#include "../../primitives/Color.h"

class FloodFill {
public:
    enum class Method { STACK, QUEUE };

    static void run(SDL_Renderer* renderer, Point start, Color fillColor, Method method);

private:
    static void runWithStack(SDL_Renderer* renderer, Point start, Color fillColor, Color targetColor);
    static void runWithQueue(SDL_Renderer* renderer, Point start, Color fillColor, Color targetColor);
};

#endif