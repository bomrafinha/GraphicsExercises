#ifndef BEZIER_H
#define BEZIER_H

#include <SDL2/SDL.h>
#include <vector>
#include "../../primitives/Point.h"
#include "../../primitives/Color.h"

// Desenha curvas de Bézier cúbicas.
class Bezier {
public:
    // Desenha a curva iterando t de 0 a 1.
    static void drawCurve(SDL_Renderer* renderer, Point p0, Point p1, Point p2, Point p3, Color color);
    
    // Gera um único ponto na curva para um valor de t (0 a 1).
    static Point getCubicBezierPoint(float t, Point p0, Point p1, Point p2, Point p3);
};

#endif