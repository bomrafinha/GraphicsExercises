#include "../ActivityFactory.h"
#include "../../core/App.h"

class Lesson04 : public App {
public:
    Lesson04();
    void onRender() override;
};

Lesson04::Lesson04() 
    : App("Tema de Casa 04: Flood Fill Stack", 800, 600) 
{
}

void Lesson04::onRender() {
    Renderer& r = Renderer::getInstance();
    int midX = width / 2;
    int midY = height / 2;

    r.drawLine({midX, 0}, {midX, height}, Color::White); 
    r.drawLine({0, midY}, {width, midY}, Color::White);  
    
    r.floodFill({midX - 5, midY - 5}, Color::Blue);

    r.floodFill({midX + 5, midY - 5}, Color::Yellow);

    r.floodFill({midX - 5, midY + 5}, Color::Green);

    r.floodFill({midX + 5, midY + 5}, Color::Red);
}

std::unique_ptr<App> createLesson04() {
    return std::make_unique<Lesson04>();
}