#include "House.h"
#include "../../../algorithms/Renderer.h"          // Caminho corrigido
#include "../../../algorithms/transformations/Transform.h" // Caminho corrigido

House::House(Point position, float scale) {
    // A lógica interna do construtor permanece a mesma
    Polygon body;
    body.vertices.push_back({0, 0});
    body.vertices.push_back({200, 0});
    body.vertices.push_back({200, 125});
    body.vertices.push_back({0, 125});
    parts.push_back(body);
    partColors.push_back(Color(255, 228, 181));

    Polygon roof;
    roof.vertices.push_back({0, 125});
    roof.vertices.push_back({100, 200});
    roof.vertices.push_back({200, 125});
    parts.push_back(roof);
    partColors.push_back(Color(139, 69, 19));

    Polygon door;
    door.vertices.push_back({75, 0});
    door.vertices.push_back({125, 0});
    door.vertices.push_back({125, 100});
    door.vertices.push_back({75, 100});
    parts.push_back(door);
    partColors.push_back(Color(160, 82, 45));

    for (auto& part : parts) {
        Transform::scale(part, {0, 0}, scale, scale);
        Transform::translate(part, position.x, position.y);
    }
}

void House::draw(SDL_Renderer* renderer) {
    Renderer& r = Renderer::getInstance();
    for (size_t i = 0; i < parts.size(); ++i) {
        r.fillPolygon(parts[i], partColors[i], parts[i].vertices[0]);
        r.drawPolygon(parts[i], Color::Black);
    }
}

void House::translate(int dx, int dy) {
    for (auto& part : parts) {
        Transform::translate(part, dx, dy);
    }
}

void House::rotate(Point pivot, float angleDegrees) {
    for (auto& part : parts) {
        Transform::rotate(part, pivot, angleDegrees);
    }
}

void House::scale(Point pivot, float scaleX, float scaleY) {
    for (auto& part : parts) {
        Transform::scale(part, pivot, scaleX, scaleY);
    }
}