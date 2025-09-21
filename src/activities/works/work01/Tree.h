#ifndef TREE_H
#define TREE_H

#include "../../../primitives/Polygon.h"
#include "../../../primitives/Color.h"
#include "../../../dto/CircleData.h"
#include <vector>
#include <SDL2/SDL.h>

class Tree {
private:
    Polygon trunk;
    std::vector<CircleData> canopyParts;
    std::vector<CircleData> apples;

    Color trunkColor;
    Color canopyColor;
    Color appleColor;

public:
    Tree(Point position, int baseWidth, int totalHeight, Color trunkC, Color canopyC);

    void draw(SDL_Renderer* renderer);
};

#endif
