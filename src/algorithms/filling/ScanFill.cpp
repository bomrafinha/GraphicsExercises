#include "ScanFill.h"
#include <vector>
#include <algorithm>
#include <limits>

void ScanFill::fillPolygon(SDL_Renderer* renderer, const Polygon& polygon, Color color) {
    if (polygon.vertices.size() < 3) {
        return; // Não é um polígono válido
    }

    SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, color.a);

    // Encontra os limites Y do polígono para saber por onde varrer
    int minY = std::numeric_limits<int>::max();
    int maxY = std::numeric_limits<int>::min();
    for (const auto& vertex : polygon.vertices) {
        if (vertex.y < minY) minY = vertex.y;
        if (vertex.y > maxY) maxY = vertex.y;
    }

    // Itera por cada linha de varredura (scan-line)
    for (int y = minY; y <= maxY; ++y) {
        std::vector<int> intersections;
        // Encontra todas as interseções da scan-line com as arestas do polígono
        for (size_t i = 0; i < polygon.vertices.size(); ++i) {
            Point p1 = polygon.vertices[i];
            Point p2 = polygon.vertices[(i + 1) % polygon.vertices.size()];

            // Garante que a aresta cruze a linha de varredura
            if ((p1.y <= y && p2.y > y) || (p2.y <= y && p1.y > y)) {
                // Calcula o ponto de interseção X usando a equação da reta
                float x = (float)(p1.x) + (float)(y - p1.y) / (float)(p2.y - p1.y) * (float)(p2.x - p1.x);
                intersections.push_back(static_cast<int>(x));
            }
        }

        // Ordena as interseções em X
        std::sort(intersections.begin(), intersections.end());

        // Desenha as linhas entre pares de interseções
        for (size_t i = 0; i < intersections.size(); i += 2) {
            if (i + 1 < intersections.size()) {
                SDL_RenderDrawLine(renderer, intersections[i], y, intersections[i+1], y);
            }
        }
    }
}