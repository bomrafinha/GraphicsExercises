#include "../ActivityFactory.h"
#include "../../core/App.h"
#include "../../shapes/Circle.h"
#include "../../dto/DrawingContext.h"
#include "../../dto/CircleData.h"

class Exercise03 : public App {
private:
    DrawingContext context;
    Circle circleTool;

public:
    Exercise03();
    void onRender() override;
};

Exercise03::Exercise03() 
    : App("Exercicio 03: Circulos", 800, 600, Color(40, 20, 20)), 
      context(), 
      circleTool(context) 
{
    context.defaultColor = Color::White; 
}

void Exercise03::onRender() {
    circleTool.drawOutline(renderer, 150, 150, 100);

    CircleData cData1({450, 150}, 100);
    circleTool.drawOutline(renderer, cData1, Color(255, 255, 0));

    circleTool.drawFilled(renderer, 150, 400, 100, Color::Blue);
    
    CircleData cData2({450, 400}, 100);
    Color borderColor(255, 0, 0);  
    Color fillColor(0, 255, 0);  
    circleTool.drawFilled(renderer, cData2, borderColor, fillColor);
}

std::unique_ptr<App> createExercise03() {
    return std::make_unique<Exercise03>();
}