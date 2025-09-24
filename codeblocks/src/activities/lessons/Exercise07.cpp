#include "../ActivityFactory.h"
#include "../../core/App.h"

class Exercise07 : public App
{
public:
    Exercise07();
    void onRender() override;
};

Exercise07::Exercise07()
    : App("Exercicio 07: Flood Fill Queue", 800, 600)
{
}

void Exercise07::onRender()
{
    Renderer &r = Renderer::getInstance();
    int midX = width / 2;
    int midY = height / 2;

    r.drawLine({midX, 0}, {midX, height}, Color::White);
    r.drawLine({0, midY}, {width, midY}, Color::White);

    r.floodFill({midX - 5, midY - 5}, Color::Blue);

    r.floodFill({midX + 5, midY - 5}, Color::Yellow);

    r.floodFill({midX - 5, midY + 5}, Color::Green);

    r.floodFill({midX + 5, midY + 5}, Color::Red);
}

std::unique_ptr<App> createExercise07()
{
    return std::make_unique<Exercise07>();
}