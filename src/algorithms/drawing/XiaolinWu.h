#ifndef XIAOLIN_WU_H
#define XIAOLIN_WU_H

#include <SDL2/SDL.h>
#include "../../primitives/Point.h"
#include "../../primitives/Color.h"

// Algoritmo de Xiaolin Wu para desenhar linhas com anti-aliasing.
class XiaolinWu {
private:
    // Funções auxiliares internas para o cálculo
    static int iPartOfNumber(float x);
    static float fPartOfNumber(float x);
    static float rfPartOfNumber(float x);

public:
    // Desenha uma linha com anti-aliasing.
    static void drawLine(SDL_Renderer* renderer, Point p0, Point p1, Color color);
};

#endif