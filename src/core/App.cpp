#include "App.h"
#include <iostream>
#include <sstream>

App::App(const std::string& title, int w, int h, const Color& bgColor)
    : window(nullptr), renderer(nullptr), running(false), 
      title(title), width(w), height(h), backgroundColor(bgColor) {}

App::~App() {
    Renderer::getInstance().configure(nullptr);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
}

void App::run() {
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        std::cerr << "Falha ao inicializar SDL: " << SDL_GetError() << std::endl;
        return;
    }

    window = SDL_CreateWindow(title.c_str(), SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, width, height, SDL_WINDOW_RESIZABLE);
    if (!window) {
        std::cerr << "Falha ao criar janela: " << SDL_GetError() << std::endl;
        SDL_Quit();
        return;
    }

    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (!renderer) {
        std::cerr << "Falha ao criar renderer: " << SDL_GetError() << std::endl;
        SDL_DestroyWindow(window);
        SDL_Quit();
        return;
    }

    Renderer::getInstance().configure(
        this->renderer,
        Algorithm::Drawing::XIAOLIN_WU,
        Algorithm::Clipping::LIANG_BARSKY,
        Algorithm::Filling::SCAN_FILL
    );

    onInit();

    running = true;

    while (running) {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = false;
            }

            if (event.type == SDL_MOUSEMOTION) {
                std::stringstream ss;
                ss << this->title << " | X: " << event.motion.x << " Y: " << event.motion.y;
                SDL_SetWindowTitle(window, ss.str().c_str());
            }

            onHandleEvents(event);
        }

        onUpdate();

        SDL_SetRenderDrawColor(renderer, backgroundColor.r, backgroundColor.g, backgroundColor.b, backgroundColor.a);
        SDL_RenderClear(renderer);

        onRender();

        SDL_RenderPresent(renderer);
    }

    onCleanup();
}