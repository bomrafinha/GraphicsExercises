#ifndef SCAN_FILL_H
#define SCAN_FILL_H

#include <SDL2/SDL.h>
#include "../../primitives/Polygon.h"
#include "../../primitives/Color.h"

// Classe estática para o algoritmo de preenchimento por Scan-line (varredura).
class ScanFill {
public:
    // Preenche um polígono convexo.
    static void fillPolygon(SDL_Renderer* renderer, const Polygon& polygon, Color color);
};

#endif