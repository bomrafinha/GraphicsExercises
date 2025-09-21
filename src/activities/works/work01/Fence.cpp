#include "Fence.h"
#include "../../../algorithms/transformations/Transform.h"
#include "../../../algorithms/Renderer.h"

// Construtor que cria uma cerca completa com base nos parâmetros em PIXELS.
Fence::Fence(Point screenPosition, int numPosts, int postHeight, int postWidth, int railHeight, Color color, float rotationDegrees) {
    this->color = color;
    
    // As dimensões aqui JÁ SÃO EM PIXELS, prontas para uso.
    int currentPostX = 0; // Coordenada local X para o primeiro poste
    int postSpacing = postWidth + 20; // Espaçamento entre os postes

    // 1. Gera os polígonos dos postes verticais
    for (int i = 0; i < numPosts; ++i) {
        Polygon post;
        // Vertices para um poste individual (retângulo)
        post.vertices.push_back({currentPostX, 0});
        post.vertices.push_back({currentPostX + postWidth, 0});
        post.vertices.push_back({currentPostX + postWidth, postHeight});
        post.vertices.push_back({currentPostX, postHeight});
        parts.push_back(post);

        currentPostX += postSpacing;
    }

    // 2. Gera os polígonos dos corrimãos horizontais
    int totalFenceWidth = (numPosts - 1) * postSpacing + postWidth;
    
    // Corrimão de cima
    Polygon topRail;
    topRail.vertices.push_back({0, postHeight - railHeight * 2});
    topRail.vertices.push_back({totalFenceWidth, postHeight - railHeight * 2});
    topRail.vertices.push_back({totalFenceWidth, postHeight - railHeight});
    topRail.vertices.push_back({0, postHeight - railHeight});
    parts.push_back(topRail);

    // Corrimão de baixo
    Polygon bottomRail;
    bottomRail.vertices.push_back({0, railHeight});
    bottomRail.vertices.push_back({totalFenceWidth, railHeight});
    bottomRail.vertices.push_back({totalFenceWidth, railHeight * 2});
    bottomRail.vertices.push_back({0, railHeight * 2});
    parts.push_back(bottomRail);

    // 3. Aplica a rotação e translação final à cerca inteira
    // O pivô da rotação será a base do primeiro poste (0,0 em coordenadas locais da cerca)
    for (auto& part : parts) {
        Transform::rotate(part, {0,0}, rotationDegrees); // Rotação em torno do ponto de referência da cerca
        Transform::translate(part, screenPosition.x, screenPosition.y); // Translação para a posição final na tela
    }
}

void Fence::draw(SDL_Renderer* renderer) {
    Renderer& r = Renderer::getInstance();
    for (const auto& part : parts) {
        // Encontra o centro geométrico do polígono para a semente, se necessário.
        // Ou simplesmente use o primeiro vértice como semente inicial, que geralmente funciona para retângulos convexos.
        // Um ponto interior para a semente é crucial para o ScanFill.
        // Para retângulos, o centro é uma boa semente.
        Point seed = {
            (part.vertices[0].x + part.vertices[2].x) / 2,
            (part.vertices[0].y + part.vertices[2].y) / 2
        };
        r.fillPolygon(part, color, seed);
        r.drawPolygon(part, Color::Black);
    }
}