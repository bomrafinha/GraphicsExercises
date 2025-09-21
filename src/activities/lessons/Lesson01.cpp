#include "../ActivityFactory.h"
#include "../../core/App.h"
#include "../../shapes/Rectangle.h"
#include "../../shapes/Circle.h"
#include "../../shapes/Line.h"
#include "../../dto/DrawingContext.h"
#include "../../primitives/Polygon.h"

// --- DECLARAÇÃO E IMPLEMENTAÇÃO DO EXERCÍCIO ---

class Lesson01 : public App {
private:
    DrawingContext context;
    Rectangle rectTool;
    Circle circleTool;
    Line lineTool;

public:
    Lesson01();
    void onRender() override;
};

Lesson01::Lesson01() 
    : App("Tema de Casa 01: A Casinha", 800, 600, Color(245, 245, 220)), // Fundo Bege
      context(), 
      rectTool(context),
      circleTool(context),
      lineTool(context)
{
    context.defaultColor = Color::Black; // Cor de borda padrão para as ferramentas
}

void Lesson01::onRender() {
    // Cores que vamos usar
    Color houseBodyColor(255, 228, 181); // "Navajo White"
    Color roofColor(139, 69, 19);      // "Saddle Brown"
    Color doorColor(160, 82, 45);       // "Sienna"
    Color windowFrameColor(0, 0, 0);    // Preto
    Color chimneyColor(210, 105, 30);   // "Chocolate"
    Color doorknobColor(255, 215, 0);    // "Gold"
    
    // --- Desenho da Casa ---

    // 1. Corpo da casa (Retângulo preenchido)
    RectangleData houseBodyData(200, 300, 400, 250);
    rectTool.drawFilled(renderer, houseBodyData, context.defaultColor, houseBodyColor);
    
    // 2. Chaminé
    RectangleData chimneyData(520, 190, 40, 80);
    rectTool.drawFilled(renderer, chimneyData, context.defaultColor, chimneyColor);

    // 3. Telhado (Polígono preenchido)
    Polygon roofPoly;
    roofPoly.vertices.push_back({200, 300});
    roofPoly.vertices.push_back({400, 150});
    roofPoly.vertices.push_back({600, 300});
    Renderer::getInstance().fillPolygon(roofPoly, roofColor, {400, 250});
    Renderer::getInstance().drawPolygon(roofPoly, context.defaultColor); // Borda do telhado

    // 4. Porta
    RectangleData doorData(350, 400, 100, 150);
    rectTool.drawFilled(renderer, doorData, context.defaultColor, doorColor);
    
    // 5. Maçaneta 
    circleTool.drawFilled(renderer, {{430, 480}, 5}, Color::Black, doorknobColor);

    // 6. Janelas (3 retângulos com linhas)
    RectangleData window1Data(230, 350, 80, 80); // Esquerda
    RectangleData window2Data(490, 350, 80, 80); // Direita
    RectangleData window3Data(360, 210, 80, 60); // Sótão
    
    rectTool.drawFilled(renderer, window1Data, windowFrameColor, {173, 216, 230}); // Azul claro
    rectTool.drawFilled(renderer, window2Data, windowFrameColor, {173, 216, 230});
    rectTool.drawFilled(renderer, window3Data, windowFrameColor, {173, 216, 230});

    // Grades das janelas
    lineTool.draw(renderer, 270, 350, 270, 430, 0,0,0); // Vertical Esq
    lineTool.draw(renderer, 230, 390, 310, 390, 0,0,0); // Horizontal Esq

    lineTool.draw(renderer, 530, 350, 530, 430, 0,0,0); // Vertical Dir
    lineTool.draw(renderer, 490, 390, 570, 390, 0,0,0); // Horizontal Dir
    
    lineTool.draw(renderer, 400, 210, 400, 270, 0,0,0); // Vertical Sótão
    lineTool.draw(renderer, 360, 240, 440, 240, 0,0,0); // Horizontal Sótão
}


// --- A "FÁBRICA" ---
std::unique_ptr<App> createLesson01() {
    return std::make_unique<Lesson01>();
}