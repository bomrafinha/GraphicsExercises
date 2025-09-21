#include "../ActivityFactory.h"
#include "../../core/App.h"
#include "../../algorithms/drawing/Bezier.h"

// --- DECLARAÇÃO E IMPLEMENTAÇÃO DO EXERCÍCIO ---

class Exercise05 : public App {
public:
    Exercise05();
    void onRender() override;
};

Exercise05::Exercise05() 
    : App("Exercicio 05: Curvas de Bezier", 800, 600, Color(255, 255, 255)) // Fundo Branco
{
}

void Exercise05::onRender() {
    // Para recriar o arco da imagem, definimos 4 pontos:
    // P0: Ponto inicial (canto inferior esquerdo)
    // P3: Ponto final (canto inferior direito)
    // P1 e P2: Pontos de controle que "puxam" a curva para cima.
    Point p0 = {100, 500};
    Point p1 = {250, 50};  // Ponto de controle 1
    Point p2 = {550, 50};  // Ponto de controle 2
    Point p3 = {700, 500};

    // Chama o nosso algoritmo para desenhar a curva
    Bezier::drawCurve(renderer, p0, p1, p2, p3, Color::Red);

    // Opcional: desenha os pontos de controle e as "alças" para visualização
    Renderer::getInstance().drawLine(p0, p1, Color(200, 200, 200)); // Alça 1 em cinza
    Renderer::getInstance().drawLine(p3, p2, Color(200, 200, 200)); // Alça 2 em cinza
    Renderer::getInstance().drawCircle(p1, 5, Color::Blue); // Ponto de controle 1
    Renderer::getInstance().drawCircle(p2, 5, Color::Blue); // Ponto de controle 2
}


// --- A "FÁBRICA" ---
std::unique_ptr<App> createExercise05() {
    return std::make_unique<Exercise05>();
}