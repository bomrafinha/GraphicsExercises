#include "../ActivityFactory.h"
#include "../../core/App.h"
#include "../../shapes/Rectangle.h"
#include "../../dto/DrawingContext.h"
#include "../../dto/RectangleData.h"

// --- DECLARAÇÃO DA CLASSE (no mesmo arquivo .cpp) ---
class Exercise02 : public App {
private:
    DrawingContext context;
    Rectangle rectTool;

public:
    Exercise02();
    void onRender() override;
};


// --- IMPLEMENTAÇÃO DA CLASSE ---
Exercise02::Exercise02() 
    : App("Exercicio 02: Retangulos", 800, 600, Color(20, 40, 60)), // Fundo azul escuro
      context(), 
      rectTool(context) 
{
    context.defaultColor = Color::White; // Cor de borda padrão
}

void Exercise02::onRender() {
    // 1. Retângulo de borda com cor padrão (Branco)
    rectTool.drawOutline(renderer, 50, 50, 150, 100);

    // 2. Retângulo de borda com cor específica (Azul) usando DTO
    RectangleData rData1(250, 50, 150, 100);
    rectTool.drawOutline(renderer, rData1, Color::Blue);

    // 3. Retângulo preenchido com uma cor (Verde)
    rectTool.drawFilled(renderer, 450, 50, 150, 100, Color::Green);

    // 4. Retângulo preenchido (Vermelho) com borda de cor diferente (Amarelo) usando DTO
    RectangleData rData2(50, 200, 300, 200);
    Color borderColor(255, 255, 0); // Amarelo
    Color fillColor(255, 0, 0);   // Vermelho
    rectTool.drawFilled(renderer, rData2, borderColor, fillColor);
}


// --- A "FÁBRICA" (com nome simplificado) ---
std::unique_ptr<App> createExercise02() {
    return std::make_unique<Exercise02>();
}