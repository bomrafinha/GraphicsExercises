#include "Tree.h"
#include "../../../algorithms/transformations/Transform.h"
#include "../../../shapes/Circle.h"
#include "../../../dto/DrawingContext.h"
#include "../../../algorithms/Renderer.h"
#include <cmath>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

Tree::Tree(Point position, int baseWidth, int totalHeight, Color trunkC, Color canopyC) {
    this->trunkColor = trunkC;
    this->canopyColor = canopyC;
    this->appleColor = {255, 0, 0};

    int trunkWidth = baseWidth / 2.5;
    int trunkHeight = static_cast<int>(totalHeight * 0.4);
    int canopyTotalHeight = totalHeight - trunkHeight; 
    
    trunk.vertices.push_back({position.x - trunkWidth / 2, position.y});
    trunk.vertices.push_back({position.x + trunkWidth / 2, position.y});
    trunk.vertices.push_back({position.x + trunkWidth / 2, position.y - trunkHeight});
    trunk.vertices.push_back({position.x - trunkWidth / 2, position.y - trunkHeight});

    Point centralCanopyPoint = {position.x, position.y - trunkHeight - canopyTotalHeight / 4}; 
    int mainCanopyRadius = static_cast<int>(canopyTotalHeight * 0.45);
    if (mainCanopyRadius * 2 > baseWidth * 1.5) {
        mainCanopyRadius = static_cast<int>(baseWidth * 0.75);
    }

    canopyParts.push_back({centralCanopyPoint, mainCanopyRadius});
    Point leftCircleCenter = {centralCanopyPoint.x - mainCanopyRadius / 2, centralCanopyPoint.y + mainCanopyRadius / 3};
    canopyParts.push_back({leftCircleCenter, static_cast<int>(mainCanopyRadius * 0.7)});
    Point rightCircleCenter = {centralCanopyPoint.x + mainCanopyRadius / 2, centralCanopyPoint.y + mainCanopyRadius / 3};
    canopyParts.push_back({rightCircleCenter, static_cast<int>(mainCanopyRadius * 0.7)});

    int appleRadius = static_cast<int>(mainCanopyRadius * 0.15); 
    if (appleRadius < 5) appleRadius = 5;

    apples.push_back({{centralCanopyPoint.x + mainCanopyRadius / 2, centralCanopyPoint.y - mainCanopyRadius / 3}, appleRadius});
    apples.push_back({{centralCanopyPoint.x - mainCanopyRadius / 2, centralCanopyPoint.y - mainCanopyRadius / 4}, appleRadius});
    apples.push_back({{centralCanopyPoint.x, centralCanopyPoint.y + mainCanopyRadius / 2}, appleRadius});
    apples.push_back({{leftCircleCenter.x - appleRadius, leftCircleCenter.y + appleRadius}, appleRadius});
    apples.push_back({{rightCircleCenter.x + appleRadius, rightCircleCenter.y + appleRadius}, appleRadius});
}

void Tree::draw(SDL_Renderer* renderer) {
    DrawingContext context;
    Circle circleTool(context);
    
    Renderer::getInstance().fillPolygon(trunk, trunkColor, {trunk.vertices[0].x + 1, trunk.vertices[0].y - 1});
    Renderer::getInstance().drawPolygon(trunk, Color::Black);

    for(const auto& part : canopyParts) {
        circleTool.drawFilled(renderer, part, canopyColor);
    }

    for (const auto& apple : apples) {
        circleTool.drawFilled(renderer, apple, appleColor);
    }
}
