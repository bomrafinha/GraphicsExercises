#include "Bresenham.h"
#include <cmath>

void Bresenham::drawLine(SDL_Renderer* renderer, Point p1, Point p2, Color color) {
    SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, color.a);
    
    int x1 = p1.x, y1 = p1.y;
    int x2 = p2.x, y2 = p2.y;

    int dx = abs(x2 - x1), sx = x1 < x2 ? 1 : -1;
    int dy = -abs(y2 - y1), sy = y1 < y2 ? 1 : -1;
    int err = dx + dy, e2;

    while (true) {
        SDL_RenderDrawPoint(renderer, x1, y1);
        if (x1 == x2 && y1 == y2) break;
        e2 = 2 * err;
        if (e2 >= dy) { err += dy; x1 += sx; }
        if (e2 <= dx) { err += dx; y1 += sy; }
    }
}

void Bresenham::drawCircle(SDL_Renderer* renderer, Point center, int radius, Color color) {
    SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, color.a);
    int x = 0, y = radius;
    int d = 3 - 2 * radius; // Parâmetro de decisão inicial
    
    // Função auxiliar para desenhar os 8 pontos simétricos (octantes)
    auto drawPoints = [&](int cx, int cy, int _x, int _y) {
        SDL_RenderDrawPoint(renderer, cx + _x, cy + _y);
        SDL_RenderDrawPoint(renderer, cx - _x, cy + _y);
        SDL_RenderDrawPoint(renderer, cx + _x, cy - _y);
        SDL_RenderDrawPoint(renderer, cx - _x, cy - _y);
        SDL_RenderDrawPoint(renderer, cx + _y, cy + _x);
        SDL_RenderDrawPoint(renderer, cx - _y, cy + _x);
        SDL_RenderDrawPoint(renderer, cx + _y, cy - _x);
        SDL_RenderDrawPoint(renderer, cx - _y, cy - _x);
    };

    drawPoints(center.x, center.y, x, y);
    while (y >= x) {
        x++; // Itera sobre o primeiro octante

        // Atualiza o parâmetro de decisão para escolher o próximo pixel
        if (d > 0) {
            y--;
            d = d + 4 * (x - y) + 10;
        } else {
            d = d + 4 * x + 6;
        }
        drawPoints(center.x, center.y, x, y);
    }
}