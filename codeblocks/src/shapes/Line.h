#ifndef LINE_H
#define LINE_H

#include "Shape.h"
#include "../primitives/Point.h"
#include "../primitives/Color.h"
#include "../dto/DrawingContext.h"
#include "../dto/LineData.h"

class Line : public Shape {
private:
    DrawingContext context;

public:
    Line(const DrawingContext& context);

    void draw(SDL_Renderer* renderer, int x1, int y1, int x2, int y2);
    void draw(SDL_Renderer* renderer, int x1, int y1, int x2, int y2, int r, int g, int b);
    void draw(SDL_Renderer* renderer, int x1, int y1, int x2, int y2, const Color& color);
    void draw(SDL_Renderer* renderer, const LineData& data);
    void draw(SDL_Renderer* renderer, const LineData& data, int r, int g, int b);
    void draw(SDL_Renderer* renderer, const LineData& data, const Color& color);

    void draw(SDL_Renderer* sdl_renderer) override;
};
#endif
