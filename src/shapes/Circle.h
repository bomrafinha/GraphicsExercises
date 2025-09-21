#ifndef CIRCLE_H
#define CIRCLE_H

#include "../primitives/Color.h"
#include "../dto/DrawingContext.h"
#include "../dto/CircleData.h"
#include <SDL2/SDL.h>

// Classe "ferramenta" para desenhar círculos.
class Circle {
private:
    DrawingContext context;

public:
    Circle(const DrawingContext& context);

    // --- MÉTODOS PARA DESENHAR APENAS A BORDA ---
    void drawOutline(SDL_Renderer* renderer, int cx, int cy, int radius);
    void drawOutline(SDL_Renderer* renderer, const CircleData& data);
    void drawOutline(SDL_Renderer* renderer, const CircleData& data, const Color& borderColor);

    // --- MÉTODOS PARA DESENHAR PREENCHIDO ---
    void drawFilled(SDL_Renderer* renderer, int cx, int cy, int radius, const Color& fillColor);
    void drawFilled(SDL_Renderer* renderer, const CircleData& data, const Color& fillColor);
    void drawFilled(SDL_Renderer* renderer, const CircleData& data, const Color& borderColor, const Color& fillColor);
};

#endif