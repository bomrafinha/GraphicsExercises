#include "House.h"
#include "../../../algorithms/transformations/Transform.h"
#include "../../../algorithms/Renderer.h"
#include "../../../primitives/Color.h"

House::House(Point screenPosition, int screenWidth, int screenHeight,
             Color wallColor, Color roofColor, Color doorColor) {
    
    int wallHeight = static_cast<int>(screenHeight * 0.65f);
    int roofHeight = screenHeight - wallHeight;

    // --- Geometria em Coordenadas Locais (0,0 = canto INFERIOR esquerdo da parede) ---
    // O eixo Y cresce PARA CIMA neste sistema local.

    // Corpo da casa
    Polygon body;
    body.vertices.push_back({0, 0});
    body.vertices.push_back({screenWidth, 0});
    body.vertices.push_back({screenWidth, wallHeight});
    body.vertices.push_back({0, wallHeight});
    parts.push_back(body);
    partColors.push_back(wallColor);

    // Telhado
    Polygon roof;
    roof.vertices.push_back({0, wallHeight});
    roof.vertices.push_back({screenWidth / 2, wallHeight + roofHeight});
    roof.vertices.push_back({screenWidth, wallHeight});
    parts.push_back(roof);
    partColors.push_back(roofColor);

    // Porta
    int doorWidth = screenWidth / 4;
    int doorHeight = static_cast<int>(wallHeight * 0.8);
    Polygon door;
    door.vertices.push_back({screenWidth / 2 - doorWidth / 2, 0});
    door.vertices.push_back({screenWidth / 2 + doorWidth / 2, 0});
    door.vertices.push_back({screenWidth / 2 + doorWidth / 2, doorHeight});
    door.vertices.push_back({screenWidth / 2 - doorWidth / 2, doorHeight});
    parts.push_back(door);
    partColors.push_back(doorColor);

    // --- JANELAS (LÓGICA CORRIGIDA E EXPANDIDA) ---
    int windowSize = screenWidth / 6; // Tamanho proporcional
    int windowMarginX = screenWidth / 8; // Margem das laterais
    int windowMarginY = (wallHeight - windowSize) / 2; // Centraliza verticalmente na parede

    // Janela Esquerda
    Polygon windowLeftFrame;
    windowLeftFrame.vertices.push_back({windowMarginX, windowMarginY});
    windowLeftFrame.vertices.push_back({windowMarginX + windowSize, windowMarginY});
    windowLeftFrame.vertices.push_back({windowMarginX + windowSize, windowMarginY + windowSize});
    windowLeftFrame.vertices.push_back({windowMarginX, windowMarginY + windowSize});
    parts.push_back(windowLeftFrame);
    partColors.push_back(Color::White);

    // Janela Direita
    int windowRightX = screenWidth - windowMarginX - windowSize;
    Polygon windowRightFrame;
    windowRightFrame.vertices.push_back({windowRightX, windowMarginY});
    windowRightFrame.vertices.push_back({windowRightX + windowSize, windowMarginY});
    windowRightFrame.vertices.push_back({windowRightX + windowSize, windowMarginY + windowSize});
    windowRightFrame.vertices.push_back({windowRightX, windowMarginY + windowSize});
    parts.push_back(windowRightFrame);
    partColors.push_back(Color::White);
    
    // Janela do Sótão (no telhado)
    int atticWindowSize = windowSize / 2;
    int atticWindowX = screenWidth / 2 - atticWindowSize / 2;
    int atticWindowY = wallHeight + roofHeight / 4;
    Polygon atticWindowFrame;
    atticWindowFrame.vertices.push_back({atticWindowX, atticWindowY});
    atticWindowFrame.vertices.push_back({atticWindowX + atticWindowSize, atticWindowY});
    atticWindowFrame.vertices.push_back({atticWindowX + atticWindowSize, atticWindowY + atticWindowSize});
    atticWindowFrame.vertices.push_back({atticWindowX, atticWindowY + atticWindowSize});
    parts.push_back(atticWindowFrame);
    partColors.push_back(Color::White);

    // --- Transformação Final ---
    // Inverte o eixo Y do modelo local e o translada para a posição final na tela.
    for (auto& part : parts) {
        for (auto& vertex : part.vertices) {
            vertex.y = -vertex.y;
        }
        Transform::translate(part, screenPosition.x, screenPosition.y);
    }
}

void House::draw(SDL_Renderer* renderer) {
    Renderer& r = Renderer::getInstance();
    for (size_t i = 0; i < parts.size(); ++i) {
        Point seed = {(parts[i].vertices[0].x + parts[i].vertices[2].x) / 2, (parts[i].vertices[0].y + parts[i].vertices[2].y) / 2};
        r.fillPolygon(parts[i], partColors[i], seed);
        r.drawPolygon(parts[i], Color::Black);
    }
}