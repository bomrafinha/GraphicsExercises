#include "Bezier.h"

Point Bezier::getCubicBezierPoint(float t, Point p0, Point p1, Point p2, Point p3) {
    float u = 1.0f - t;
    float tt = t * t;
    float uu = u * u;
    float uuu = uu * u;
    float ttt = tt * t;

    float b0 = uuu;
    float b1 = 3 * uu * t;
    float b2 = 3 * u * tt;
    float b3 = ttt;

    int x = static_cast<int>(b0 * p0.x + b1 * p1.x + b2 * p2.x + b3 * p3.x);
    int y = static_cast<int>(b0 * p0.y + b1 * p1.y + b2 * p2.y + b3 * p3.y);

    return {x, y};
}

void Bezier::drawCurve(SDL_Renderer* renderer, Point p0, Point p1, Point p2, Point p3, Color color) {
    SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, color.a);
    
    Point lastPoint = p0;
    // Itera com um número de passos para desenhar segmentos de linha que aproximam a curva.
    for (int i = 1; i <= 1000; ++i) {
        float t = i / 1000.0f;
        Point newPoint = getCubicBezierPoint(t, p0, p1, p2, p3);
        SDL_RenderDrawLine(renderer, lastPoint.x, lastPoint.y, newPoint.x, newPoint.y);
        lastPoint = newPoint;
    }
}