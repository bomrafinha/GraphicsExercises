#ifndef APP_H
#define APP_H

#include <SDL2/SDL.h>
#include <string>
#include <memory>
#include "../algorithms/Renderer.h"
#include "../primitives/Color.h"

class App {
protected:
    SDL_Window* window;
    SDL_Renderer* renderer;
    bool running;
    std::string title;
    int width, height;
    Color backgroundColor;

    virtual void onInit() {}
    virtual void onHandleEvents(const SDL_Event& event) {}
    virtual void onUpdate() {}
    virtual void onRender() {}
    virtual void onCleanup() {}

public:
    App(const std::string& title, int w, int h, const Color& bgColor = Color::Black);
    virtual ~App();
    void run();
};

#endif
