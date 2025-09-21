#ifndef FENCE_H
#define FENCE_H

#include "../../../primitives/Polygon.h"
#include "../../../primitives/Color.h"
#include <vector>
#include <SDL2/SDL.h>

class Fence {
private:
    std::vector<Polygon> parts;
    Color color;

public:
    Fence(Point screenPosition, int totalFenceWidth, int postHeight, int railHeight, Color color, float rotationDegrees = 0.0f);
    void draw(SDL_Renderer* renderer);
};

#endif
