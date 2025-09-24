#include "../ActivityFactory.h"
#include "../../core/App.h"
#include "../../shapes/Circle.h"
#include "../../shapes/Rectangle.h"
#include "../../dto/DrawingContext.h"
class Lesson02 : public App {
private:
    DrawingContext context;
    Circle circleTool;
    Rectangle rectTool; 

public:
    Lesson02();
    void onRender() override;
};

Lesson02::Lesson02() 
    : App("Tema de Casa 02: Yin Yang", 800, 600, Color(255, 255, 255)), // Fundo amarelo bebê
      context(), 
      circleTool(context),
      rectTool(context)
{
}

void Lesson02::onRender() {
    Point center(400, 300);
    int mainRadius = 200;
    int mediumRadius = mainRadius / 2;
    int smallRadius = mainRadius / 8;
    
    circleTool.drawFilled(renderer, {center, mainRadius}, Color::Black, Color::Black);

    RectangleData rightHalf(center.x, center.y - mainRadius, mainRadius, mainRadius * 2);
    rectTool.drawFilled(renderer, rightHalf, Color::White, Color::White);
    
    circleTool.drawFilled(renderer, {{center.x, center.y - mediumRadius}, mediumRadius}, Color::White, Color::White);
    
    circleTool.drawFilled(renderer, {{center.x, center.y + mediumRadius}, mediumRadius}, Color::Black, Color::Black);

    circleTool.drawFilled(renderer, {{center.x, center.y - mediumRadius}, smallRadius}, Color::Black, Color::Black);

    circleTool.drawFilled(renderer, {{center.x, center.y + mediumRadius}, smallRadius}, Color::White, Color::White);

    circleTool.drawOutline(renderer, {center, mainRadius}, Color::Black);
}

std::unique_ptr<App> createLesson02() {
    return std::make_unique<Lesson02>();
}