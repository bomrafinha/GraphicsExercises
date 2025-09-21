#include "../ActivityFactory.h"
#include "../../core/App.h"
#include "../../shapes/Rectangle.h"
#include "../../shapes/Circle.h"
#include "../../dto/DrawingContext.h"

// --- DECLARAÇÃO E IMPLEMENTAÇÃO DO EXERCÍCIO ---

class Exercise08 : public App {
private:
    DrawingContext context;
    Rectangle rectTool;
    Circle circleTool;

public:
    Exercise08();
    void onRender() override;
};

Exercise08::Exercise08() 
    : App("Exercicio 08: Arvore", 800, 600, Color(135, 206, 250)), // Fundo azul claro (céu)
      context(), 
      rectTool(context),
      circleTool(context)
{
}

void Exercise08::onRender() {
    // --- Cores ---
    Color trunkColor(139, 69, 19);     // Marrom para o tronco
    Color leavesColor1(0, 100, 0);     // Verde escuro
    Color leavesColor2(34, 139, 34);    // Verde floresta
    Color leavesColor3(50, 205, 50);    // Verde limão
    Color appleColor(255, 0, 0);       // Vermelho para as maçãs

    // --- Desenho ---
    
    // 1. Tronco da árvore
    rectTool.drawFilled(renderer, {375, 350, 50, 150}, trunkColor);

    // 2. Copa da árvore (vários círculos sobrepostos)
    circleTool.drawFilled(renderer, {{400, 250}, 100}, leavesColor1);
    circleTool.drawFilled(renderer, {{320, 300}, 80}, leavesColor2);
    circleTool.drawFilled(renderer, {{480, 300}, 80}, leavesColor2);
    circleTool.drawFilled(renderer, {{400, 350}, 90}, leavesColor3);

    // 3. Maçãs (círculos pequenos)
    circleTool.drawFilled(renderer, {{450, 250}, 10}, appleColor);
    circleTool.drawFilled(renderer, {{350, 220}, 10}, appleColor);
    circleTool.drawFilled(renderer, {{400, 300}, 10}, appleColor);
    circleTool.drawFilled(renderer, {{490, 340}, 10}, appleColor);
}


// --- A "FÁBRICA" ---
std::unique_ptr<App> createExercise08() {
    return std::make_unique<Exercise08>();
}