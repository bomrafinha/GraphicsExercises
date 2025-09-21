#include "Tree.h"
#include "../../../algorithms/transformations/Transform.h"
#include "../../../shapes/Circle.h"
#include "../../../dto/DrawingContext.h"
#include "../../../algorithms/Renderer.h"
#include <cmath>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

// Construtor ajustado para os parâmetros do CSV (já em pixels).
// A position refere-se à base do tronco.
Tree::Tree(Point position, int baseWidth, int totalHeight, Color trunkC, Color canopyC) {
    this->trunkColor = trunkC;
    this->canopyColor = canopyC;
    this->appleColor = {255, 0, 0}; // Maçãs fixas vermelhas

    // --- 1. Definir a geometria base (o modelo) ---
    int trunkWidth = baseWidth / 2.5; // Largura do tronco
    int trunkHeight = static_cast<int>(totalHeight * 0.4); // Tronco ocupa 40% da altura total
    
    // Altura restante para a copa
    int canopyTotalHeight = totalHeight - trunkHeight; 
    
    // Tronco
    trunk.vertices.push_back({position.x - trunkWidth / 2, position.y});
    trunk.vertices.push_back({position.x + trunkWidth / 2, position.y});
    trunk.vertices.push_back({position.x + trunkWidth / 2, position.y - trunkHeight});
    trunk.vertices.push_back({position.x - trunkWidth / 2, position.y - trunkHeight});

    // --- Copa (Com 3 círculos tangenciando um ponto central) ---
    
    // Ponto central de referência para os círculos da copa
    Point centralCanopyPoint = {position.x, position.y - trunkHeight - canopyTotalHeight / 4}; 

    // Raio principal da copa (ajustado para caber na largura e altura)
    int mainCanopyRadius = static_cast<int>(canopyTotalHeight * 0.45); // Raio do círculo central
    if (mainCanopyRadius * 2 > baseWidth * 1.5) { // Limita para não ser maior que 1.5x a base da árvore
        mainCanopyRadius = static_cast<int>(baseWidth * 0.75);
    }

    // Círculo central (o maior)
    canopyParts.push_back({centralCanopyPoint, mainCanopyRadius});

    // Círculo esquerdo
    Point leftCircleCenter = {centralCanopyPoint.x - mainCanopyRadius / 2, centralCanopyPoint.y + mainCanopyRadius / 3};
    canopyParts.push_back({leftCircleCenter, static_cast<int>(mainCanopyRadius * 0.7)});

    // Círculo direito
    Point rightCircleCenter = {centralCanopyPoint.x + mainCanopyRadius / 2, centralCanopyPoint.y + mainCanopyRadius / 3};
    canopyParts.push_back({rightCircleCenter, static_cast<int>(mainCanopyRadius * 0.7)});

    // --- Maçãs (posicionamento relativo à copa) ---
    int appleRadius = static_cast<int>(mainCanopyRadius * 0.15); 
    if (appleRadius < 5) appleRadius = 5; // Garante um tamanho mínimo

    apples.push_back({{centralCanopyPoint.x + mainCanopyRadius / 2, centralCanopyPoint.y - mainCanopyRadius / 3}, appleRadius});
    apples.push_back({{centralCanopyPoint.x - mainCanopyRadius / 2, centralCanopyPoint.y - mainCanopyRadius / 4}, appleRadius});
    apples.push_back({{centralCanopyPoint.x, centralCanopyPoint.y + mainCanopyRadius / 2}, appleRadius});
    apples.push_back({{leftCircleCenter.x - appleRadius, leftCircleCenter.y + appleRadius}, appleRadius}); // Mais uma na parte esquerda
    apples.push_back({{rightCircleCenter.x + appleRadius, rightCircleCenter.y + appleRadius}, appleRadius}); // Mais uma na parte direita
}

void Tree::draw(SDL_Renderer* renderer) {
    DrawingContext context;
    Circle circleTool(context);
    
    // 1. Desenha o tronco (primeiro, para a copa sobrepor)
    Renderer::getInstance().fillPolygon(trunk, trunkColor, {trunk.vertices[0].x + 1, trunk.vertices[0].y - 1});
    Renderer::getInstance().drawPolygon(trunk, Color::Black);

    // 2. Desenha a copa (agora com múltiplos círculos)
    for(const auto& part : canopyParts) {
        circleTool.drawFilled(renderer, part, canopyColor);
    }

    // 3. Desenha as maçãs (por cima de tudo)
    for (const auto& apple : apples) {
        circleTool.drawFilled(renderer, apple, appleColor);
    }
}