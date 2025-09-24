#include "../ActivityFactory.h"
#include "../../core/App.h"
#include "../../shapes/Rectangle.h"
#include "../../dto/DrawingContext.h"
#include "../../dto/RectangleData.h"
class Exercise02 : public App {
private:
    DrawingContext context;
    Rectangle rectTool;

public:
    Exercise02();
    void onRender() override;
};


Exercise02::Exercise02() 
    : App("Exercicio 02: Retangulos", 800, 600, Color(20, 40, 60)), 
      context(), 
      rectTool(context) 
{
    context.defaultColor = Color::White; 
}

void Exercise02::onRender() {
    rectTool.drawOutline(renderer, 50, 50, 150, 100);

    RectangleData rData1(250, 50, 150, 100);
    rectTool.drawOutline(renderer, rData1, Color::Blue);

    rectTool.drawFilled(renderer, 450, 50, 150, 100, Color::Green);

    RectangleData rData2(50, 200, 300, 200);
    Color borderColor(255, 255, 0); 
    Color fillColor(255, 0, 0);  
    rectTool.drawFilled(renderer, rData2, borderColor, fillColor);
}

std::unique_ptr<App> createExercise02() {
    return std::make_unique<Exercise02>();
}