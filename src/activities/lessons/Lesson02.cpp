#include "../ActivityFactory.h"
#include "../../core/App.h"
#include "../../shapes/Circle.h"
#include "../../shapes/Rectangle.h"
#include "../../dto/DrawingContext.h"

// --- DECLARAÇÃO E IMPLEMENTAÇÃO DO EXERCÍCIO ---

class Lesson02 : public App {
private:
    DrawingContext context;
    Circle circleTool;
    Rectangle rectTool; // Usaremos para "recortar" o círculo principal

public:
    Lesson02();
    void onRender() override;
};

Lesson02::Lesson02() 
    : App("Tema de Casa 02: Yin Yang", 800, 600, Color(255, 255, 255)), // Fundo "amarelo bebê"
      context(), 
      circleTool(context),
      rectTool(context)
{
}

void Lesson02::onRender() {
    // --- Definições do Yin Yang ---
    Point center(400, 300);
    int mainRadius = 200;
    int mediumRadius = mainRadius / 2;
    int smallRadius = mainRadius / 8;
    
    // --- Desenho em Camadas (Algoritmo do Pintor) ---

    // 1. Desenha a metade esquerda (preta) do círculo principal
    circleTool.drawFilled(renderer, {center, mainRadius}, Color::Black, Color::Black);

    // 2. Desenha a metade direita (branca) "recortando" a parte preta
    RectangleData rightHalf(center.x, center.y - mainRadius, mainRadius, mainRadius * 2);
    rectTool.drawFilled(renderer, rightHalf, Color::White, Color::White);
    
    // 3. Desenha o círculo médio branco na parte de cima para formar a curva "S"
    circleTool.drawFilled(renderer, {{center.x, center.y - mediumRadius}, mediumRadius}, Color::White, Color::White);
    
    // 4. Desenha o círculo médio preto na parte de baixo
    circleTool.drawFilled(renderer, {{center.x, center.y + mediumRadius}, mediumRadius}, Color::Black, Color::Black);

    // 5. Desenha o "olho" preto pequeno dentro da área branca
    circleTool.drawFilled(renderer, {{center.x, center.y - mediumRadius}, smallRadius}, Color::Black, Color::Black);

    // 6. Desenha o "olho" branco pequeno dentro da área preta
    circleTool.drawFilled(renderer, {{center.x, center.y + mediumRadius}, smallRadius}, Color::White, Color::White);

    // 7. Desenha o contorno preto final por cima de tudo para dar acabamento
    circleTool.drawOutline(renderer, {center, mainRadius}, Color::Black);
}


// --- A "FÁBRICA" ---
std::unique_ptr<App> createLesson02() {
    return std::make_unique<Lesson02>();
}