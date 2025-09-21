#ifndef HOUSE_H
#define HOUSE_H

#include "../../../primitives/Polygon.h" // Caminho corrigido
#include "../../../primitives/Color.h"   // Caminho corrigido
#include <vector>
#include <SDL2/SDL.h>

class House {
private:
    std::vector<Polygon> parts;
    std::vector<Color> partColors;

public:
    House(Point position, float scale = 1.0f);
    void translate(int dx, int dy);
    void rotate(Point pivot, float angleDegrees);
    void scale(Point pivot, float scaleX, float scaleY);
    void draw(SDL_Renderer* renderer);
};

#endif