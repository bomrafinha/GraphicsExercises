#include "WindowViewport.h"

Point WindowViewport::transform(const Point& worldPoint, Point winMin, Point winMax, Point viewMin, Point viewMax) {
    // Calcula as larguras e alturas dos dois sistemas de coordenadas
    float windowWidth = winMax.x - winMin.x;
    float windowHeight = winMax.y - winMin.y;
    float viewportWidth = viewMax.x - viewMin.x;
    float viewportHeight = viewMax.y - viewMin.y;

    // Calcula a posição X na tela
    int screenX = static_cast<int>(
        viewMin.x + (worldPoint.x - winMin.x) * (viewportWidth / windowWidth)
    );

    // Calcula a posição Y na tela, aplicando a inversão do eixo Y
    // A fórmula foi corrigida para mapear [winMin.y, winMax.y] para [viewMax.y, viewMin.y]
    int screenY = static_cast<int>(
        viewMin.y + (windowHeight - (worldPoint.y - winMin.y)) * (viewportHeight / windowHeight)
    );

    return {screenX, screenY};
}