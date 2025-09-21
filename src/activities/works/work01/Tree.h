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
    std::vector<CircleData> apples; // Manteremos as maçãs, pois faziam parte do modelo original

    Color trunkColor;
    Color canopyColor; // Apenas uma cor principal para as folhas
    Color appleColor;

public:
    // Construtor atualizado:
    // - position: Posição do tronco em pixels (canto inferior central).
    // - width/height: Dimensões da base do tronco e altura total da árvore em pixels.
    // - trunkColor, canopyColor: Cores recebidas do CSV.
    Tree(Point position, int baseWidth, int totalHeight, Color trunkC, Color canopyC);

    void draw(SDL_Renderer* renderer);
};

#endif