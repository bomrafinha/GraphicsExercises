#include "RegularPolygon.h"
#include "../algorithms/Renderer.h"
#include "../primitives/Polygon.h"
#include <cmath>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

RegularPolygon::RegularPolygon(const DrawingContext& context) : context(context) {}

Polygon calculateVertices(const RegularPolygonData& data) {
    Polygon poly;
    if (data.sides < 3) return poly;

    float angleStep = 2.0f * M_PI / data.sides;

    for (int i = 0; i < data.sides; ++i) {
        float angle = i * angleStep;
        int x = data.center.x + static_cast<int>(data.radius * cos(angle));
        int y = data.center.y + static_cast<int>(data.radius * sin(angle));
        poly.vertices.push_back({x, y});
    }
    return poly;
}

void RegularPolygon::drawOutline(SDL_Renderer* renderer, const RegularPolygonData& data) {
    drawOutline(renderer, data, context.defaultColor);
}

void RegularPolygon::drawOutline(SDL_Renderer* renderer, const RegularPolygonData& data, const Color& borderColor) {
    Polygon poly = calculateVertices(data);
    Renderer::getInstance().drawPolygon(poly, borderColor);
}

void RegularPolygon::drawFilled(SDL_Renderer* renderer, const RegularPolygonData& data, const Color& fillColor) {
    drawFilled(renderer, data, fillColor, fillColor);
}

void RegularPolygon::drawFilled(SDL_Renderer* renderer, const RegularPolygonData& data, const Color& borderColor, const Color& fillColor) {
    Polygon poly = calculateVertices(data);
    Renderer::getInstance().fillPolygon(poly, fillColor, data.center);
    Renderer::getInstance().drawPolygon(poly, borderColor);
}
