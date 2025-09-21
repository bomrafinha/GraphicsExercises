#include "Sun.h"
#include "../../../algorithms/transformations/Transform.h"
#include "../../../shapes/Circle.h"
#include "../../../dto/DrawingContext.h"
#include "../../../algorithms/Renderer.h" // Adicionado para usar o Renderer
#include <cmath>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

// O construtor recebe dados em PIXELS e constrói o objeto.
Sun::Sun(Point screenPosition, int screenRadius, Color color) {
    this->bodyColor = color;
    this->rayColor = color; // Cor dos raios é fixa
    
    // O corpo do sol é definido em coordenadas locais (em torno de 0,0)
    this->body = {{0, 0}, screenRadius};
    
    const int numRays = 12;
    float angleStep = 360.0f / numRays;

    // Os raios são definidos em relação ao corpo
    for (int i = 0; i < numRays; ++i) {
        float angle = i * angleStep;
        float angleRad = angle * M_PI / 180.0f;
        
        Point rayStart = { static_cast<int>(screenRadius * 1.2f * cos(angleRad)), static_cast<int>(screenRadius * 1.2f * sin(angleRad)) };        
        Point rayEnd;
        if (i % 2 == 0) {
            rayEnd = { static_cast<int>(screenRadius * 1.8f * cos(angleRad)), static_cast<int>(screenRadius * 1.8f * sin(angleRad)) };
        } else {
            rayEnd = { static_cast<int>(screenRadius * 1.5f * cos(angleRad)), static_cast<int>(screenRadius * 1.5f * sin(angleRad)) };
        }
        
        Polygon ray;
        ray.vertices.push_back(rayStart);
        ray.vertices.push_back(rayEnd);
        rays.push_back(ray);
    }
    
    // A única transformação inicial é mover o objeto para sua posição final na tela.
    this->translate(screenPosition.x, screenPosition.y);
}

void Sun::draw(SDL_Renderer* renderer) {
    DrawingContext context;
    Circle circleTool(context);
    
    circleTool.drawFilled(renderer, body, bodyColor);

    for (const auto& ray : rays) {
        Renderer::getInstance().drawLine(ray.vertices[0], ray.vertices[1], rayColor);
    }
}

void Sun::translate(int dx, int dy) {
    body.center.x += dx;
    body.center.y += dy;
    for (auto& ray : rays) {
        Transform::translate(ray, dx, dy);
    }
}