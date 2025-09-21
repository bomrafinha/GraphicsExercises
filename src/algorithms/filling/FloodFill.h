#ifndef FLOOD_FILL_H
#define FLOOD_FILL_H

#include <SDL2/SDL.h>
#include "../../primitives/Point.h"
#include "../../primitives/Color.h"

class FloodFill {
public:
    // O enum de método para escolher a estratégia de preenchimento.
    enum class Method { STACK, QUEUE };

    // A única função pública e estática para executar o algoritmo.
    static void run(SDL_Renderer* renderer, Point start, Color fillColor, Method method);

private:
    // Funções auxiliares privadas que implementam cada estratégia.
    // Elas precisam ser declaradas aqui.
    static void runWithStack(SDL_Renderer* renderer, Point start, Color fillColor, Color targetColor);
    static void runWithQueue(SDL_Renderer* renderer, Point start, Color fillColor, Color targetColor);
};

#endif