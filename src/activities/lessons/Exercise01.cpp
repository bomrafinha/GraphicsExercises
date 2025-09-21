#include "../ActivityFactory.h"
#include "../../core/App.h"       // Caminho corrigido
#include "../../shapes/Line.h"   // Caminho corrigido
#include "../../dto/DrawingContext.h"
#include "../../dto/LineData.h"

// --- DECLARAÇÃO DA CLASSE (Nome simplificado) ---
class Exercise01 : public App {
private:
    DrawingContext context;
    Line lineTool;

public:
    Exercise01();
    void onRender() override;
};

// --- IMPLEMENTAÇÃO DA CLASSE ---
Exercise01::Exercise01() 
    : App("Exercicio 01: Linhas", 800, 600, Color(40, 40, 40)),
      context(), 
      lineTool(context) 
{
    context.defaultColor = Color::White;
}

void Exercise01::onRender() {
    lineTool.draw(renderer, 50, 50, 200, 200);
    lineTool.draw(renderer, 70, 50, 220, 200, 100, 100, 255);
    Color color2(100, 255, 100);
    lineTool.draw(renderer, 90, 50, 240, 200, color2);
    LineData coord1(300, 300, 450, 450);
    lineTool.draw(renderer, coord1);
    LineData coord2(200, 300, 500, 380);
    lineTool.draw(renderer, coord2, 255, 100, 100);
    LineData coord3(150, 300, 330, 410);
    Color color3(100, 100, 100);
    lineTool.draw(renderer, coord3, color3);
}

// --- A "FÁBRICA" (Nome simplificado) ---
std::unique_ptr<App> createExercise01() {
    return std::make_unique<Exercise01>();
}