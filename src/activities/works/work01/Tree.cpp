#include "Tree.h"
#include "../../../algorithms/transformations/Transform.h"
#include "../../../shapes/Circle.h"
#include "../../../dto/DrawingContext.h"
#include "../../../algorithms/Renderer.h"  
#include <cmath>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

// Construtor define a geometria da árvore em coordenadas locais e depois a posiciona no mundo.
Tree::Tree(Point position, float scale) {
    // --- 1. Definir a geometria base (o modelo) e as cores ---
    trunkColor = {139, 69, 19};
    appleColor = {255, 0, 0};
    canopyColors.push_back({0, 100, 0});
    canopyColors.push_back({34, 139, 34});
    canopyColors.push_back({50, 205, 50});

    // Tronco
    trunk.vertices.push_back({-25, 100});
    trunk.vertices.push_back({25, 100});
    trunk.vertices.push_back({25, 250});
    trunk.vertices.push_back({-25, 250});

    // Copa
    canopyParts.push_back({{0, 50}, 100});
    canopyParts.push_back({{-80, 100}, 80});
    canopyParts.push_back({{80, 100}, 80});
    canopyParts.push_back({{0, 150}, 90});

    // Maçãs
    apples.push_back({{50, 50}, 10});
    apples.push_back({{-50, 20}, 10});
    apples.push_back({{0, 100}, 10});
    apples.push_back({{90, 140}, 10});
    
    // --- 2. Aplicar transformações iniciais (escala e posição) ---
    // CORRIGIDO: Usando 'this->' para chamar os métodos da própria classe.
    this->scale({0,0}, scale, scale);
    this->translate(position.x, position.y);
}

// O método de desenho usa as ferramentas Circle e o Renderer para desenhar cada parte.
void Tree::draw(SDL_Renderer* renderer) {
    DrawingContext context;
    Circle circleTool(context);
    
    // 1. Desenha a copa
    for(size_t i = 0; i < canopyParts.size(); ++i) {
        circleTool.drawFilled(renderer, canopyParts[i], canopyColors[i % canopyColors.size()]);
    }

    // 2. Desenha o tronco por cima da copa
    Renderer::getInstance().fillPolygon(trunk, trunkColor, {trunk.vertices[0].x, trunk.vertices[0].y + 1});
    Renderer::getInstance().drawPolygon(trunk, Color::Black);

    // 3. Desenha as maçãs por cima de tudo
    for (const auto& apple : apples) {
        circleTool.drawFilled(renderer, apple, appleColor);
    }
}

// --- MÉTODOS DE TRANSFORMAÇÃO ---
void Tree::translate(int dx, int dy) {
    Transform::translate(trunk, dx, dy);
    for (auto& part : canopyParts) {
        part.center.x += dx;
        part.center.y += dy;
    }
    for (auto& apple : apples) {
        apple.center.x += dx;
        apple.center.y += dy;
    }
}

void Tree::rotate(Point pivot, float angleDegrees) {
    Transform::rotate(trunk, pivot, angleDegrees);
    
    float angleRad = angleDegrees * M_PI / 180.0f;
    float cosA = cos(angleRad);
    float sinA = sin(angleRad);

    auto rotate_point = [&](Point& p) {
        int tempX = p.x - pivot.x;
        int tempY = p.y - pivot.y;
        p.x = pivot.x + static_cast<int>(tempX * cosA - tempY * sinA);
        p.y = pivot.y + static_cast<int>(tempX * sinA + tempY * cosA);
    };

    for (auto& part : canopyParts) { rotate_point(part.center); }
    for (auto& apple : apples) { rotate_point(apple.center); }
}

void Tree::scale(Point pivot, float scaleX, float scaleY) {
    Transform::scale(trunk, pivot, scaleX, scaleY);
    
    auto scale_circle = [&](CircleData& c) {
        c.center.x = static_cast<int>(pivot.x + (c.center.x - pivot.x) * scaleX);
        c.center.y = static_cast<int>(pivot.y + (c.center.y - pivot.y) * scaleY);
        c.radius = static_cast<int>(c.radius * ((scaleX + scaleY) / 2.0));
    };

    for (auto& part : canopyParts) { scale_circle(part); }
    for (auto& apple : apples) { scale_circle(apple); }
}