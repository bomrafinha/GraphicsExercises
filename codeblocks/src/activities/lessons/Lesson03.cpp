#include "../ActivityFactory.h"
#include "../../core/App.h"
#include "../../algorithms/drawing/Bezier.h"

class Lesson03 : public App {
private:
    Point p0, p1, p2, p3;

public:
    Lesson03();
    void onRender() override;
};

Lesson03::Lesson03() 
    : App("Tema de Casa 03: Curva de Bezier", 800, 600, Color(50, 20, 50)) // Fundo Roxo Escuro
{
    p0 = {100, 300}; 
    p1 = {250, 100}; 
    p2 = {550, 500}; 
    p3 = {700, 300}; 
}

void Lesson03::onRender() {
    Bezier::drawCurve(renderer, p0, p1, p2, p3, Color::Green);

    Renderer::getInstance().drawLine(p0, p1, Color(100, 100, 100));
    Renderer::getInstance().drawLine(p3, p2, Color(100, 100, 100));
    Renderer::getInstance().drawCircle(p1, 5, Color::White);
    Renderer::getInstance().drawCircle(p2, 5, Color::White);
}

std::unique_ptr<App> createLesson03() {
    return std::make_unique<Lesson03>();
}