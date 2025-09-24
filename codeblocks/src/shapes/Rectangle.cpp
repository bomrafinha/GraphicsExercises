#include "Rectangle.h"
#include "../algorithms/Renderer.h"

Rectangle::Rectangle(const DrawingContext& context) : context(context) {}

void Rectangle::drawOutline(SDL_Renderer* renderer, int x, int y, int w, int h) {
    drawOutline(renderer, {x, y, w, h}, context.defaultColor);
}

void Rectangle::drawOutline(SDL_Renderer* renderer, const RectangleData& data) {
    drawOutline(renderer, data, context.defaultColor);
}

void Rectangle::drawOutline(SDL_Renderer* renderer, const RectangleData& data, const Color& borderColor) {
    Point p1 = {data.x, data.y};
    Point p2 = {data.x + data.width, data.y};
    Point p3 = {data.x + data.width, data.y + data.height};
    Point p4 = {data.x, data.y + data.height};
    
    Renderer::getInstance().drawLine(p1, p2, borderColor);
    Renderer::getInstance().drawLine(p2, p3, borderColor);
    Renderer::getInstance().drawLine(p3, p4, borderColor);
    Renderer::getInstance().drawLine(p4, p1, borderColor);
}

void Rectangle::drawFilled(SDL_Renderer* renderer, int x, int y, int w, int h, const Color& fillColor) {
    drawFilled(renderer, {x, y, w, h}, fillColor, fillColor);
}

void Rectangle::drawFilled(SDL_Renderer* renderer, const RectangleData& data, const Color& fillColor) {
    drawFilled(renderer, data, fillColor, fillColor);
}

void Rectangle::drawFilled(SDL_Renderer* renderer, const RectangleData& data, const Color& borderColor, const Color& fillColor) {
    SDL_Rect rect = { data.x, data.y, data.width, data.height };
    SDL_SetRenderDrawColor(renderer, fillColor.r, fillColor.g, fillColor.b, fillColor.a);
    SDL_RenderFillRect(renderer, &rect);
    
    if (borderColor.r != fillColor.r || borderColor.g != fillColor.g || borderColor.b != fillColor.b) {
        drawOutline(renderer, data, borderColor);
    }
}