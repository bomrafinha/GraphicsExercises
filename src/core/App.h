#ifndef APP_H
#define APP_H

#include <SDL2/SDL.h>
#include <string>
#include <memory>
#include "../algorithms/Renderer.h"
#include "../primitives/Color.h" // Incluído para usar a classe Color

// App agora é uma classe base para qualquer aplicação gráfica.
class App {
protected:
    // O renderer e a janela agora são "protected"
    // para que as classes filhas (exercícios) possam acessá-los.
    SDL_Window* window;
    SDL_Renderer* renderer;
    bool running;
    std::string title;
    int width, height;
    
    // Membro para guardar a cor de fundo
    Color backgroundColor;

    // --- MÉTODOS VIRTUAIS ---
    // Estes métodos são feitos para serem sobrescritos pelas classes filhas.
    // Damos a eles uma implementação padrão (vazia) para que os exercícios
    // só precisem implementar o que realmente usam.
    virtual void onInit() {}
    virtual void onHandleEvents(const SDL_Event& event) {}
    virtual void onUpdate() {}
    virtual void onRender() {}
    virtual void onCleanup() {}

public:
    // Construtor agora aceita uma cor de fundo opcional.
    App(const std::string& title, int w, int h, const Color& bgColor = Color::Black);
    virtual ~App();
    
    // O método run é final e controla o loop principal.
    void run();
};

#endif