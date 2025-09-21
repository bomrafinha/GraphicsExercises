#include "XiaolinWu.h"
#include <cmath>
#include <algorithm>

// Helpers (funções auxiliares)
int XiaolinWu::iPartOfNumber(float x) { return floor(x); }
float XiaolinWu::fPartOfNumber(float x) { return x - floor(x); }
float XiaolinWu::rfPartOfNumber(float x) { return 1.0f - fPartOfNumber(x); }

void XiaolinWu::drawLine(SDL_Renderer* renderer, Point p0, Point p1, Color color) {
    int x0 = p0.x, y0 = p0.y;
    int x1 = p1.x, y1 = p1.y;

    bool steep = abs(y1 - y0) > abs(x1 - x0);

    if (steep) {
        std::swap(x0, y0);
        std::swap(x1, y1);
    }
    if (x0 > x1) {
        std::swap(x0, x1);
        std::swap(y0, y1);
    }

    float dx = x1 - x0;
    float dy = y1 - y0;
    float gradient = (dx == 0) ? 1.0 : dy / dx;

    // Lida com o primeiro ponto
    int xend = round(x0);
    float yend = y0 + gradient * (xend - x0);
    float xgap = rfPartOfNumber(x0 + 0.5);
    int xpxl1 = xend;
    int ypxl1 = iPartOfNumber(yend);
    
    if (steep) {
        SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, static_cast<uint8_t>(rfPartOfNumber(yend) * xgap * 255));
        SDL_RenderDrawPoint(renderer, ypxl1, xpxl1);
        SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, static_cast<uint8_t>(fPartOfNumber(yend) * xgap * 255));
        SDL_RenderDrawPoint(renderer, ypxl1 + 1, xpxl1);
    } else {
        SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, static_cast<uint8_t>(rfPartOfNumber(yend) * xgap * 255));
        SDL_RenderDrawPoint(renderer, xpxl1, ypxl1);
        SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, static_cast<uint8_t>(fPartOfNumber(yend) * xgap * 255));
        SDL_RenderDrawPoint(renderer, xpxl1, ypxl1 + 1);
    }
    float intery = yend + gradient;

    // Lida com o último ponto
    xend = round(x1);
    yend = y1 + gradient * (xend - x1);
    xgap = fPartOfNumber(x1 + 0.5);
    int xpxl2 = xend;
    int ypxl2 = iPartOfNumber(yend);

    if (steep) {
        SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, static_cast<uint8_t>(rfPartOfNumber(yend) * xgap * 255));
        SDL_RenderDrawPoint(renderer, ypxl2, xpxl2);
        SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, static_cast<uint8_t>(fPartOfNumber(yend) * xgap * 255));
        SDL_RenderDrawPoint(renderer, ypxl2 + 1, xpxl2);
    } else {
        SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, static_cast<uint8_t>(rfPartOfNumber(yend) * xgap * 255));
        SDL_RenderDrawPoint(renderer, xpxl2, ypxl2);
        SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, static_cast<uint8_t>(fPartOfNumber(yend) * xgap * 255));
        SDL_RenderDrawPoint(renderer, xpxl2, ypxl2 + 1);
    }

    // Loop principal
    if (steep) {
        for (int x = xpxl1 + 1; x < xpxl2; x++) {
            SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, static_cast<uint8_t>(rfPartOfNumber(intery) * 255));
            SDL_RenderDrawPoint(renderer, iPartOfNumber(intery), x);
            SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, static_cast<uint8_t>(fPartOfNumber(intery) * 255));
            SDL_RenderDrawPoint(renderer, iPartOfNumber(intery) + 1, x);
            intery += gradient;
        }
    } else {
        for (int x = xpxl1 + 1; x < xpxl2; x++) {
            SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, static_cast<uint8_t>(rfPartOfNumber(intery) * 255));
            SDL_RenderDrawPoint(renderer, x, iPartOfNumber(intery));
            SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, static_cast<uint8_t>(fPartOfNumber(intery) * 255));
            SDL_RenderDrawPoint(renderer, x, iPartOfNumber(intery) + 1);
            intery += gradient;
        }
    }
}