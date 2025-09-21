#ifndef BRESENHAM_H
#define BRESENHAM_H

#include <SDL2/SDL.h>
#include "../../primitives/Point.h"
#include "../../primitives/Color.h"

// Classe estática com os algoritmos de Bresenham para linhas e círculos.
// Métodos estáticos são usados pois o algoritmo não precisa guardar estado.
class Bresenham {
public:
    // Desenha uma linha entre dois pontos.
    static void drawLine(SDL_Renderer* renderer, Point p1, Point p2, Color color);

    // Desenha a borda de um círculo a partir de um centro e raio.
    static void drawCircle(SDL_Renderer* renderer, Point center, int radius, Color color);
};

#endif