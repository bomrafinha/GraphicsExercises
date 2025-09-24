#include "../ActivityFactory.h"
#include "../../core/App.h"
#include "../../shapes/Circle.h"
#include "../../primitives/Polygon.h"
#include "../../dto/DrawingContext.h"
#include "../../algorithms/drawing/Bezier.h"
#include <vector>
#include <algorithm>

class Lesson05 : public App {
private:
    DrawingContext context;
    Circle circleTool;

public:
    Lesson05();
    void onRender() override;
};

Lesson05::Lesson05() 
    : App("Tema de Casa 05: Coracao de Bezier", 800, 600, Color(0, 156, 59)),
      context(), 
      circleTool(context)
{
    Renderer::getInstance().configure(
        renderer,
        Algorithm::Drawing::BRESENHAM,
        Algorithm::Clipping::LIANG_BARSKY,
        Algorithm::Filling::SCAN_FILL
    );
}

void Lesson05::onRender() {
    Color brazilYellow(255, 223, 0);
    Color ferrariRed(255, 28, 0);
    Point center(width / 2, height / 2);
    int circleRadius = static_cast<int>((std::min(width, height) * 0.85) / 2.0);
    int heartScale = static_cast<int>(circleRadius * 0.75);

    circleTool.drawFilled(renderer, {center, circleRadius}, brazilYellow);
    
    std::vector<Point> leftCurvePoints;
    
    Point bottomTip     = {center.x, static_cast<int>(center.y) + heartScale};
    Point topMidLeft    = {center.x, static_cast<int>(center.y - heartScale * 0.75f)};
    Point farLeft       = {center.x - static_cast<int>(heartScale), center.y - static_cast<int>(heartScale * 0.2)};
    Point c1_top_left_1 = {center.x - static_cast<int>(heartScale * 0.25), center.y - static_cast<int>(heartScale * 1.1)};
    Point c1_top_left_2 = {center.x - static_cast<int>(heartScale * 1.1),  center.y - static_cast<int>(heartScale * 0.6)};
    Point c2_bottom_left_1 = {center.x - static_cast<int>(heartScale * 1.0), center.y + static_cast<int>(heartScale * 0.5)};
    Point c2_bottom_left_2 = {center.x - static_cast<int>(heartScale * 0.25), center.y + static_cast<int>(heartScale * 0.95)};

    const int steps = 30;
    
    for (int i = 0; i <= steps; ++i) {
        float t = static_cast<float>(i) / steps;
        leftCurvePoints.push_back(Bezier::getCubicBezierPoint(t, topMidLeft, c1_top_left_1, c1_top_left_2, farLeft));
    }
    
    for (int i = 1; i <= steps; ++i) {
        float t = static_cast<float>(i) / steps;
        leftCurvePoints.push_back(Bezier::getCubicBezierPoint(t, farLeft, c2_bottom_left_1, c2_bottom_left_2, bottomTip));
    }

    std::vector<Point> rightCurvePoints;
    for (const auto& p : leftCurvePoints) {
        int mirroredX = center.x + (center.x - p.x);
        rightCurvePoints.push_back({mirroredX, p.y});
    }
    std::reverse(rightCurvePoints.begin(), rightCurvePoints.end());

    Polygon heartPoly;
    heartPoly.vertices.insert(heartPoly.vertices.end(), leftCurvePoints.begin(), leftCurvePoints.end());
    heartPoly.vertices.insert(heartPoly.vertices.end(), rightCurvePoints.begin(), rightCurvePoints.end() - 1);
    heartPoly.vertices.push_back(topMidLeft);

    Renderer::getInstance().fillPolygon(heartPoly, ferrariRed, center);
    Renderer::getInstance().drawPolygon(heartPoly, Color::Black);
}

std::unique_ptr<App> createLesson05() {
    return std::make_unique<Lesson05>();
}
