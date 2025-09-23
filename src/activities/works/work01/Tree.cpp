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
    
    // --- AJUSTE DE POSICIONAMENTO ---
    // Deslocamento horizontal para alinhar o retângulo delimitador
    float offsetX = baseWidth / 2.0f;
    
    // Define o tronco (cálculo original com ajuste de posição)
    trunk.vertices.push_back({position.x + offsetX - trunkWidth / 2, position.y});
    trunk.vertices.push_back({position.x + offsetX + trunkWidth / 2, position.y});
    trunk.vertices.push_back({position.x + offsetX + trunkWidth / 2, position.y - trunkHeight});
    trunk.vertices.push_back({position.x + offsetX - trunkWidth / 2, position.y - trunkHeight});

    // Copa (cálculo original com ajuste de posição)
    int mainCanopyRadius = std::min(
        static_cast<int>(canopyTotalHeight * 0.8),
        static_cast<int>(baseWidth * 0.5)
    );

    Point centralCanopyPoint = {
        position.x + offsetX, // Centralizado no retângulo delimitador
        position.y - trunkHeight - mainCanopyRadius
    };

    // --- DAQUI PARA BAIXO O CÓDIGO É IDÊNTICO AO ORIGINAL ---
    canopyParts.push_back({centralCanopyPoint, mainCanopyRadius});

    int sideCanopyRadius = static_cast<int>(mainCanopyRadius * 0.7);
    Point leftCircleCenter = {
        centralCanopyPoint.x - sideCanopyRadius,
        centralCanopyPoint.y + sideCanopyRadius / 2
    };
    Point rightCircleCenter = {
        centralCanopyPoint.x + sideCanopyRadius,
        centralCanopyPoint.y + sideCanopyRadius / 2
    };

    canopyParts.push_back({leftCircleCenter, sideCanopyRadius});
    canopyParts.push_back({rightCircleCenter, sideCanopyRadius});

    int appleRadius = std::max(static_cast<int>(mainCanopyRadius * 0.1), 3);
    apples.push_back({{centralCanopyPoint.x + mainCanopyRadius / 2, centralCanopyPoint.y - mainCanopyRadius / 3}, appleRadius});
    apples.push_back({{centralCanopyPoint.x - mainCanopyRadius / 2, centralCanopyPoint.y - mainCanopyRadius / 4}, appleRadius});
    apples.push_back({{centralCanopyPoint.x, centralCanopyPoint.y + mainCanopyRadius / 2}, appleRadius});
    apples.push_back({{leftCircleCenter.x - appleRadius, leftCircleCenter.y + appleRadius}, appleRadius});
    apples.push_back({{rightCircleCenter.x + appleRadius, rightCircleCenter.y + appleRadius}, appleRadius});

    int deslocX = sideCanopyRadius * 5;
    int deslocY = sideCanopyRadius;

    // for (auto& vertex : this->trunk.vertices) {
    //     vertex.y -= deslocY;
    //     // vertex.x += deslocX;
    // }
    
    // for (auto& circle : this->canopyParts) {
    //     circle.center.y -= deslocY; 
    //     // circle.center.x += deslocX;
    // }

    // for (auto& apple : this->apples) {
    //     apple.center.y -= deslocY;
    //     // apple.center.x += deslocX;
    // }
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
