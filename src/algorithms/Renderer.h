#ifndef RENDERER_H
#define RENDERER_H

#include <SDL2/SDL.h>
#include "../primitives/Point.h"
#include "../primitives/Color.h"
#include "../primitives/Polygon.h"
#include "AlgorithmType.h"

class Renderer {
private:
    Algorithm::Drawing drawingAlgorithmChoice;
    Algorithm::Clipping clippingAlgorithmChoice;
    Algorithm::Filling fillingAlgorithmChoice;
    SDL_Renderer* sdl_renderer = nullptr;

    Renderer();
    Renderer(const Renderer&) = delete;
    void operator=(const Renderer&) = delete;

public:
    static Renderer& getInstance();
    void configure(SDL_Renderer* renderer,
                   Algorithm::Drawing drawAlgo = Algorithm::Drawing::BRESENHAM,
                   Algorithm::Clipping clipAlgo = Algorithm::Clipping::LIANG_BARSKY,
                   Algorithm::Filling fillAlgo = Algorithm::Filling::SCAN_FILL);

    void drawLine(Point p1, Point p2, Color color);
    void drawCircle(Point center, int radius, Color color);
    void drawPolygon(const Polygon& polygon, Color color);
    void drawClippedLine(Point p1, Point p2, Color color, Point minClip, Point maxClip);
    void floodFill(Point seed, Color color);
    void fillPolygon(const Polygon& polygon, Color color, Point seed);
};
#endif