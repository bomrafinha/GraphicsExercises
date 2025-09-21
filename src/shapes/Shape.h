#ifndef SHAPE_H
#define SHAPE_H
#include <SDL2/SDL.h>

class Shape {
public:
    virtual ~Shape() {}
    // O método draw agora só precisa do renderer do SDL.
    virtual void draw(SDL_Renderer* sdl_renderer) = 0;
};

#endif