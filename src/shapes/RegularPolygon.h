#ifndef REGULAR_POLYGON_H
#define REGULAR_POLYGON_H

#include "../primitives/Color.h"
#include "../dto/DrawingContext.h"
#include "../dto/RegularPolygonData.h"
#include <SDL2/SDL.h>

// Classe "ferramenta" para desenhar polígonos regulares.
class RegularPolygon {
private:
    DrawingContext context;

public:
    RegularPolygon(const DrawingContext& context);

    // --- MÉTODOS DE DESENHO ---
    void drawOutline(SDL_Renderer* renderer, const RegularPolygonData& data);
    void drawOutline(SDL_Renderer* renderer, const RegularPolygonData& data, const Color& borderColor);
    
    void drawFilled(SDL_Renderer* renderer, const RegularPolygonData& data, const Color& fillColor);
    void drawFilled(SDL_Renderer* renderer, const RegularPolygonData& data, const Color& borderColor, const Color& fillColor);
};

#endif