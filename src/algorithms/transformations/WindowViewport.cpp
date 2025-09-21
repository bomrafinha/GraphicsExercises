#include "WindowViewport.h"

Point WindowViewport::transform(const Point& worldPoint, Point winMin, Point winMax, Point viewMin, Point viewMax) {
    // Extrai as coordenadas da Window (mundo) e Viewport (tela) a partir dos pontos
    float wx_min = winMin.x;
    float wy_min = winMin.y;
    float wx_max = winMax.x;
    float wy_max = winMax.y;

    float vx_min = viewMin.x;
    float vy_min = viewMin.y;
    float vx_max = viewMax.x;
    float vy_max = viewMax.y;

    // Aplica a fórmula de mapeamento
    int screenX = static_cast<int>(
        vx_min + (worldPoint.x - wx_min) * (vx_max - vx_min) / (wx_max - wx_min)
    );
    int screenY = static_cast<int>(
        vy_min + (wy_max - worldPoint.y) * (vy_max - vy_min) / (wy_max - wy_min)
    );

    return {screenX, screenY};
}