#include "RegularPolygon.h"
#include "../algorithms/Renderer.h"
#include "../primitives/Polygon.h"
#include <cmath>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

RegularPolygon::RegularPolygon(const DrawingContext& context) : context(context) {}

// Função auxiliar interna para calcular os vértices de um polígono regular
Polygon calculateVertices(const RegularPolygonData& data) {
    Polygon poly;
    if (data.sides < 3) return poly; // Um polígono precisa de pelo menos 3 lados

    // Calcula o ângulo entre cada vértice
    float angleStep = 2.0f * M_PI / data.sides;

    for (int i = 0; i < data.sides; ++i) {
        float angle = i * angleStep;
        int x = data.center.x + static_cast<int>(data.radius * cos(angle));
        int y = data.center.y + static_cast<int>(data.radius * sin(angle));
        poly.vertices.push_back({x, y});
    }
    return poly;
}


// --- IMPLEMENTAÇÃO DOS MÉTODOS DE DESENHO ---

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
    // 1. Calcula os vértices do polígono.
    Polygon poly = calculateVertices(data);

    // 2. Preenche o polígono. O centro é um ponto "semente" seguro para o Flood Fill.
    Renderer::getInstance().fillPolygon(poly, fillColor, data.center);

    // 3. Desenha a borda por cima para um acabamento perfeito.
    Renderer::getInstance().drawPolygon(poly, borderColor);
}