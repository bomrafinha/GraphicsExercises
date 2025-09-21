#include "House.h"
#include "../../../algorithms/transformations/Transform.h"
#include "../../../algorithms/Renderer.h"

House::House(Point screenPosition, int screenWidth, int screenHeight,
             Color wallColor, Color roofColor, Color doorColor) {
    
    // Corpo da casa
    Polygon body;
    body.vertices.push_back({0, screenHeight}); // Inferior Esquerdo
    body.vertices.push_back({screenWidth, screenHeight}); // Inferior Direito
    body.vertices.push_back({screenWidth, 0}); // Superior Direito
    body.vertices.push_back({0, 0}); // Superior Esquerdo
    parts.push_back(body);
    partColors.push_back(wallColor);

    // Telhado
    Polygon roof;
    roof.vertices.push_back({0, 0}); // Base Esquerda (topo da parede)
    roof.vertices.push_back({screenWidth / 2, -screenWidth / 2}); // Pico (acima da parede)
    roof.vertices.push_back({screenWidth, 0}); // Base Direita (topo da parede)
    parts.push_back(roof);
    partColors.push_back(roofColor);

    // Porta
    int doorWidth = screenWidth / 4;
    int doorHeight = static_cast<int>(screenHeight * 0.6);
    Polygon door;
    door.vertices.push_back({screenWidth / 2 - doorWidth / 2, screenHeight}); // Base Inferior Esquerda
    door.vertices.push_back({screenWidth / 2 + doorWidth / 2, screenHeight}); // Base Inferior Direita
    door.vertices.push_back({screenWidth / 2 + doorWidth / 2, screenHeight - doorHeight}); // Superior Direita
    door.vertices.push_back({screenWidth / 2 - doorWidth / 2, screenHeight - doorHeight}); // Superior Esquerda
    parts.push_back(door);
    partColors.push_back(doorColor);

    for (auto& part : parts) {
        Transform::translate(part, screenPosition.x, screenPosition.y);
    }
}

void House::draw(SDL_Renderer* renderer) {
    Renderer& r = Renderer::getInstance();
    for (size_t i = 0; i < parts.size(); ++i) {
        Point seed = {
            (parts[i].vertices[0].x + parts[i].vertices[2].x) / 2, 
            (parts[i].vertices[0].y + parts[i].vertices[2].y) / 2
        };
        r.fillPolygon(parts[i], partColors[i], seed);
        r.drawPolygon(parts[i], Color::Black);
    }
}