#include "../ActivityFactory.h"
#include "../../core/App.h"

// --- DECLARAÇÃO E IMPLEMENTAÇÃO DO EXERCÍCIO ---

class Exercise07 : public App {
public:
    Exercise07();
    void onRender() override;
};

Exercise07::Exercise07() 
    : App("Exercicio 07: Flood Fill Queue", 800, 600) // Fundo padrão (preto)
{
}

void Exercise07::onRender() {
    Renderer& r = Renderer::getInstance();
    int midX = width / 2;
    int midY = height / 2;

    // 1. Desenha as bordas que dividirão a tela em quatro quadrantes.
    // O Flood Fill precisa dessas bordas para saber onde parar.
    r.drawLine({midX, 0}, {midX, height}, Color::White); // Linha vertical
    r.drawLine({0, midY}, {width, midY}, Color::White);  // Linha horizontal

    // 2. Pinta cada quadrante com uma cor diferente a partir de um "ponto semente".
    
    // Topo Esquerdo -> Azul
    r.floodFill({midX - 5, midY - 5}, Color::Blue);

    // Topo Direito -> Amarelo
    r.floodFill({midX + 5, midY - 5}, Color::Yellow);

    // Baixo Esquerdo -> Verde
    r.floodFill({midX - 5, midY + 5}, Color::Green);

    // Baixo Direito -> Vermelho
    r.floodFill({midX + 5, midY + 5}, Color::Red);
}


// --- A "FÁBRICA" ---
std::unique_ptr<App> createExercise07() {
    return std::make_unique<Exercise07>();
}