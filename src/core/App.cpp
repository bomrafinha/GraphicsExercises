#include "App.h"
#include <iostream>
#include <sstream>

// O construtor agora inicializa backgroundColor.
App::App(const std::string& title, int w, int h, const Color& bgColor)
    : window(nullptr), renderer(nullptr), running(false), 
      title(title), width(w), height(h), backgroundColor(bgColor) {}

App::~App() {
    // Limpeza final é feita no destrutor da classe base.
    Renderer::getInstance().configure(nullptr); // Desvincula o renderer
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
}

void App::run() {
    // --- INICIALIZAÇÃO ---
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

    // Configura a instância global do Renderer com o renderer do SDL
    // e com os algoritmos que você deseja usar como padrão.
    Renderer::getInstance().configure(
        this->renderer,
        Algorithm::Drawing::XIAOLIN_WU,
        Algorithm::Clipping::LIANG_BARSKY,
        Algorithm::Filling::SCAN_FILL
    );

    // Chama o método virtual de inicialização (para o exercício carregar o que precisar)
    onInit();

    running = true;

    // --- LOOP PRINCIPAL ---
    while (running) {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = false;
            }

            // Lógica para exibir coordenadas do mouse no título da janela
            if (event.type == SDL_MOUSEMOTION) {
                std::stringstream ss;
                ss << this->title << " | X: " << event.motion.x << " Y: " << event.motion.y;
                SDL_SetWindowTitle(window, ss.str().c_str());
            }

            // Passa o evento para a classe filha (exercício) tratar
            onHandleEvents(event);
        }

        // Chama a atualização da classe filha
        onUpdate();

        // Limpa a tela com a cor definida no membro da classe.
        SDL_SetRenderDrawColor(renderer, backgroundColor.r, backgroundColor.g, backgroundColor.b, backgroundColor.a);
        SDL_RenderClear(renderer);

        // Chama o desenho da classe filha
        onRender();

        // Apresenta na tela
        SDL_RenderPresent(renderer);
    }

    // Chama a limpeza da classe filha
    onCleanup();
}