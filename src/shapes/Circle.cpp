#include "Circle.h"
#include "../algorithms/Renderer.h"
#include <cmath>

Circle::Circle(const DrawingContext& context) : context(context) {}

// --- MÉTODOS DE BORDA (não mudam) ---

void Circle::drawOutline(SDL_Renderer* renderer, int cx, int cy, int radius) {
    Renderer::getInstance().drawCircle({cx, cy}, radius, context.defaultColor);
}

void Circle::drawOutline(SDL_Renderer* renderer, const CircleData& data) {
    Renderer::getInstance().drawCircle(data.center, data.radius, context.defaultColor);
}

void Circle::drawOutline(SDL_Renderer* renderer, const CircleData& data, const Color& borderColor) {
    Renderer::getInstance().drawCircle(data.center, data.radius, borderColor);
}

// --- MÉTODOS DE PREENCHIMENTO (simplificados) ---

void Circle::drawFilled(SDL_Renderer* renderer, int cx, int cy, int radius, const Color& fillColor) {
    // Chama a implementação principal, usando a mesma cor para borda e preenchimento.
    drawFilled(renderer, {{cx, cy}, radius}, fillColor, fillColor);
}

void Circle::drawFilled(SDL_Renderer* renderer, const CircleData& data, const Color& fillColor) {
    // Chama a implementação principal, usando a mesma cor para borda e preenchimento.
    drawFilled(renderer, data, fillColor, fillColor);
}

// ESTA É A IMPLEMENTAÇÃO CORRIGIDA E ROBUSTA
void Circle::drawFilled(SDL_Renderer* renderer, const CircleData& data, const Color& borderColor, const Color& fillColor) {
    
    // 1. Preenche o interior do círculo desenhando linhas horizontais.
    // Este método é rápido e não depende de algoritmos de borda.
    SDL_SetRenderDrawColor(renderer, fillColor.r, fillColor.g, fillColor.b, fillColor.a);
    for (int y = -data.radius; y <= data.radius; y++) {
        int dx = static_cast<int>(std::sqrt(data.radius * data.radius - y * y));
        SDL_RenderDrawLine(renderer, data.center.x - dx, data.center.y + y, data.center.x + dx, data.center.y + y);
    }

    // 2. Desenha a borda por cima para garantir um contorno perfeito e nítido.
    // A cor da borda pode ser diferente da cor de preenchimento.
    Renderer::getInstance().drawCircle(data.center, data.radius, borderColor);
}