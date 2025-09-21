#ifndef TREE_H
#define TREE_H

#include "../../../primitives/Polygon.h"
#include "../../../primitives/Color.h"
#include "../../../dto/CircleData.h"
#include <vector>
#include <SDL2/SDL.h>

// A classe Tree representa um objeto "árvore" em nossa cena.
class Tree {
private:
    // O "modelo" da árvore: um polígono para o tronco e vetores de DTOs para a copa e frutos.
    Polygon trunk;
    std::vector<CircleData> canopyParts;
    std::vector<CircleData> apples;

    // Cores
    Color trunkColor;
    std::vector<Color> canopyColors;
    Color appleColor;

public:
    // O construtor cria o modelo da árvore em uma posição e escala específicas.
    Tree(Point position, float scale = 1.0f);

    // Métodos para aplicar transformações ao objeto inteiro.
    void translate(int dx, int dy);
    void rotate(Point pivot, float angleDegrees);
    void scale(Point pivot, float scaleX, float scaleY);

    // O método que desenha a árvore na tela.
    void draw(SDL_Renderer* renderer);
};

#endif