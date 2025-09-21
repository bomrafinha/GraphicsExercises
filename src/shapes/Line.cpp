#include "Line.h"
#include "../algorithms/Renderer.h"

Line::Line(const DrawingContext& context) : context(context) {}

void Line::draw(SDL_Renderer* renderer, int x1, int y1, int x2, int y2) {
    Renderer::getInstance().drawLine({x1, y1}, {x2, y2}, this->context.defaultColor);
}

void Line::draw(SDL_Renderer* renderer, int x1, int y1, int x2, int y2, int r, int g, int b) {
    Renderer::getInstance().drawLine({x1, y1}, {x2, y2}, Color(r, g, b));
}

void Line::draw(SDL_Renderer* renderer, int x1, int y1, int x2, int y2, const Color& color) {
    Renderer::getInstance().drawLine({x1, y1}, {x2, y2}, color);
}

void Line::draw(SDL_Renderer* renderer, const LineData& data) {
    Renderer::getInstance().drawLine({data.x1, data.y1}, {data.x2, data.y2}, this->context.defaultColor);
}

void Line::draw(SDL_Renderer* renderer, const LineData& data, int r, int g, int b) {
    Renderer::getInstance().drawLine({data.x1, data.y1}, {data.x2, data.y2}, Color(r, g, b));
}

void Line::draw(SDL_Renderer* renderer, const LineData& data, const Color& color) {
    Renderer::getInstance().drawLine({data.x1, data.y1}, {data.x2, data.y2}, color);
}

void Line::draw(SDL_Renderer* sdl_renderer) {
}
