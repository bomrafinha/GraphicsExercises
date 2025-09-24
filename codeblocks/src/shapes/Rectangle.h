#ifndef RECTANGLE_H
#define RECTANGLE_H

#include "../primitives/Color.h"
#include "../dto/DrawingContext.h"
#include "../dto/RectangleData.h"
#include <SDL2/SDL.h>

class Rectangle {
private:
    DrawingContext context;

public:
    Rectangle(const DrawingContext& context);

    void drawOutline(SDL_Renderer* renderer, int x, int y, int w, int h);
    void drawOutline(SDL_Renderer* renderer, const RectangleData& data);
    void drawOutline(SDL_Renderer* renderer, const RectangleData& data, const Color& borderColor);

    void drawFilled(SDL_Renderer* renderer, int x, int y, int w, int h, const Color& fillColor);
    void drawFilled(SDL_Renderer* renderer, const RectangleData& data, const Color& fillColor);
    void drawFilled(SDL_Renderer* renderer, const RectangleData& data, const Color& borderColor, const Color& fillColor);
};

#endif