#ifndef SUN_H
#define SUN_H

#include "../../../primitives/Polygon.h"
#include "../../../primitives/Color.h"
#include "../../../dto/CircleData.h"
#include <vector>
#include <SDL2/SDL.h>

class Sun {
private:
    CircleData body;
    std::vector<Polygon> rays;
    Color bodyColor;
    Color rayColor;

public:
    Sun(Point screenPosition, int screenRadius, Color color);
    void translate(int dx, int dy);
    void draw(SDL_Renderer* renderer);
};

#endif
