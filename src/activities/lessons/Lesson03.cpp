#include "../ActivityFactory.h"
#include "../../core/App.h"
#include "../../algorithms/drawing/Bezier.h"

// --- DECLARAÇÃO E IMPLEMENTAÇÃO DO EXERCÍCIO ---

class Lesson03 : public App {
private:
    // Os 4 pares de coordenadas são informados aqui, como membros privados.
    Point p0, p1, p2, p3;

public:
    Lesson03();
    void onRender() override;
};

// O construtor define o título/cor da janela e inicializa os pontos de controle.
Lesson03::Lesson03() 
    : App("Tema de Casa 03: Curva de Bezier", 800, 600, Color(50, 20, 50)) // Fundo Roxo Escuro
{
    // Inicializa os 4 pontos que definem a curva.
    p0 = {100, 300}; // Ponto inicial
    p1 = {250, 100}; // Ponto de controle 1
    p2 = {550, 500}; // Ponto de controle 2
    p3 = {700, 300}; // Ponto final
}

void Lesson03::onRender() {
    // Chama o algoritmo de Bézier para desenhar a curva usando os pontos da classe.
    Bezier::drawCurve(renderer, p0, p1, p2, p3, Color::Green);

    // Opcional: desenha os pontos de controle e as "alças" para visualização
    Renderer::getInstance().drawLine(p0, p1, Color(100, 100, 100));
    Renderer::getInstance().drawLine(p3, p2, Color(100, 100, 100));
    Renderer::getInstance().drawCircle(p1, 5, Color::White);
    Renderer::getInstance().drawCircle(p2, 5, Color::White);
}


// --- A "FÁBRICA" ---
std::unique_ptr<App> createLesson03() {
    return std::make_unique<Lesson03>();
}