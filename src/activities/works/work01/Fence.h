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
    // Construtor que recebe os parâmetros em pixels
    Fence(Point screenPosition, int numPosts, int postHeight, int postWidth, int railHeight, Color color, float rotationDegrees = 0.0f);
    void draw(SDL_Renderer* renderer);
    // Métodos de transformação podem ser adicionados se precisarmos rotacionar a cerca inteira depois.
    // void rotate(Point pivot, float angleDegrees);
};

#endif