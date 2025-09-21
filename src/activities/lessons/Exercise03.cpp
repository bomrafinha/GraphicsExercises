#include "../ActivityFactory.h"
#include "../../core/App.h"
#include "../../shapes/Circle.h"
#include "../../dto/DrawingContext.h"
#include "../../dto/CircleData.h"

// --- DECLARAÇÃO E IMPLEMENTAÇÃO DO EXERCÍCIO ---

class Exercise03 : public App {
private:
    DrawingContext context;
    Circle circleTool;

public:
    Exercise03();
    void onRender() override;
};

Exercise03::Exercise03() 
    : App("Exercicio 03: Circulos", 800, 600, Color(40, 20, 20)), // Fundo marrom escuro
      context(), 
      circleTool(context) 
{
    context.defaultColor = Color::White; // Cor de borda padrão
}

void Exercise03::onRender() {
    // 1. Círculo de borda com cor padrão (Branco)
    circleTool.drawOutline(renderer, 150, 150, 100);

    // 2. Círculo de borda com cor específica (Amarelo) usando DTO
    CircleData cData1({450, 150}, 100);
    circleTool.drawOutline(renderer, cData1, Color(255, 255, 0));

    // 3. Círculo preenchido com uma cor (Azul)
    circleTool.drawFilled(renderer, 150, 400, 100, Color::Blue);
    
    // 4. Círculo preenchido (Verde) com borda de cor diferente (Vermelho) usando DTO
    CircleData cData2({450, 400}, 100);
    Color borderColor(255, 0, 0);   // Vermelho
    Color fillColor(0, 255, 0);   // Verde
    circleTool.drawFilled(renderer, cData2, borderColor, fillColor);
}

// --- A "FÁBRICA" ---
std::unique_ptr<App> createExercise03() {
    return std::make_unique<Exercise03>();
}