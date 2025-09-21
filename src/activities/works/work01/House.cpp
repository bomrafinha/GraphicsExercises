#include "House.h"
#include "../../../algorithms/transformations/Transform.h"
#include "../../../algorithms/Renderer.h"

House::House(Point screenPosition, int screenWidth, int screenHeight,
             Color wallColor, Color roofColor, Color doorColor) {
    
    Polygon body;
    body.vertices.push_back({0, screenHeight});
    body.vertices.push_back({screenWidth, screenHeight});
    body.vertices.push_back({screenWidth, 0});
    body.vertices.push_back({0, 0});
    parts.push_back(body);
    partColors.push_back(wallColor);

    Polygon roof;
    roof.vertices.push_back({0, 0});
    roof.vertices.push_back({screenWidth / 2, -screenWidth / 2});
    roof.vertices.push_back({screenWidth, 0});
    parts.push_back(roof);
    partColors.push_back(roofColor);

    int doorWidth = screenWidth / 4;
    int doorHeight = static_cast<int>(screenHeight * 0.6);
    Polygon door;
    door.vertices.push_back({screenWidth / 2 - doorWidth / 2, screenHeight});
    door.vertices.push_back({screenWidth / 2 + doorWidth / 2, screenHeight});
    door.vertices.push_back({screenWidth / 2 + doorWidth / 2, screenHeight - doorHeight});
    door.vertices.push_back({screenWidth / 2 - doorWidth / 2, screenHeight - doorHeight});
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
