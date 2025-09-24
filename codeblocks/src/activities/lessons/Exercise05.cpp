#include "../ActivityFactory.h"
#include "../../core/App.h"
#include "../../algorithms/drawing/Bezier.h"

class Exercise05 : public App {
public:
    Exercise05();
    void onRender() override;
};

Exercise05::Exercise05() 
    : App("Exercicio 05: Curvas de Bezier", 800, 600, Color(255, 255, 255)) 
{
}

void Exercise05::onRender() {
    Point p0 = {100, 500};
    Point p1 = {250, 50};  
    Point p2 = {550, 50}; 
    Point p3 = {700, 500};

    Bezier::drawCurve(renderer, p0, p1, p2, p3, Color::Red);

    Renderer::getInstance().drawLine(p0, p1, Color(200, 200, 200));
    Renderer::getInstance().drawLine(p3, p2, Color(200, 200, 200)); 
    Renderer::getInstance().drawCircle(p1, 5, Color::Blue); 
    Renderer::getInstance().drawCircle(p2, 5, Color::Blue); 
}

std::unique_ptr<App> createExercise05() {
    return std::make_unique<Exercise05>();
}