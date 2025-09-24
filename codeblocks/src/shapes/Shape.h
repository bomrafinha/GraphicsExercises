#ifndef SHAPE_H
#define SHAPE_H
#include <SDL2/SDL.h>

class Shape {
public:
    virtual ~Shape() {}
    virtual void draw(SDL_Renderer* sdl_renderer) = 0;
};

#endif
