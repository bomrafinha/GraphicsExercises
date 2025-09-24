#include "Circle.h"
#include "../algorithms/Renderer.h"
#include <cmath>

Circle::Circle(const DrawingContext& context) : context(context) {}

void Circle::drawOutline(SDL_Renderer* renderer, int cx, int cy, int radius) {
    Renderer::getInstance().drawCircle({cx, cy}, radius, context.defaultColor);
}

void Circle::drawOutline(SDL_Renderer* renderer, const CircleData& data) {
    Renderer::getInstance().drawCircle(data.center, data.radius, context.defaultColor);
}

void Circle::drawOutline(SDL_Renderer* renderer, const CircleData& data, const Color& borderColor) {
    Renderer::getInstance().drawCircle(data.center, data.radius, borderColor);
}

void Circle::drawFilled(SDL_Renderer* renderer, int cx, int cy, int radius, const Color& fillColor) {
    drawFilled(renderer, {{cx, cy}, radius}, fillColor, fillColor);
}

void Circle::drawFilled(SDL_Renderer* renderer, const CircleData& data, const Color& fillColor) {
    drawFilled(renderer, data, fillColor, fillColor);
}

void Circle::drawFilled(SDL_Renderer* renderer, const CircleData& data, const Color& borderColor, const Color& fillColor) {
    SDL_SetRenderDrawColor(renderer, fillColor.r, fillColor.g, fillColor.b, fillColor.a);
    for (int y = -data.radius; y <= data.radius; y++) {
        int dx = static_cast<int>(std::sqrt(data.radius * data.radius - y * y));
        SDL_RenderDrawLine(renderer, data.center.x - dx, data.center.y + y, data.center.x + dx, data.center.y + y);
    }
    Renderer::getInstance().drawCircle(data.center, data.radius, borderColor);
}
