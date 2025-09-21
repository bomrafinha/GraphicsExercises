#ifndef HOUSE_H
#define HOUSE_H

#include "../../../primitives/Polygon.h"
#include "../../../primitives/Color.h"
#include <vector>
#include <SDL2/SDL.h>

class House {
private:
    std::vector<Polygon> parts;
    std::vector<Color> partColors;

public:
    // Construtor com todos os parâmetros necessários, já em pixels.
    House(Point screenPosition, int screenWidth, int screenHeight,
          Color wallColor, Color roofColor, Color doorColor);

    void draw(SDL_Renderer* renderer);
};

#endif