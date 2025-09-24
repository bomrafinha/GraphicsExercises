#include "WindowViewport.h"

Point WindowViewport::transform(const Point& worldPoint, Point winMin, Point winMax, Point viewMin, Point viewMax) {
    float windowWidth = winMax.x - winMin.x;
    float windowHeight = winMax.y - winMin.y;
    float viewportWidth = viewMax.x - viewMin.x;
    float viewportHeight = viewMax.y - viewMin.y;

    int screenX = static_cast<int>(
        viewMin.x + (worldPoint.x - winMin.x) * (viewportWidth / windowWidth)
    );

    int screenY = static_cast<int>(
        viewMin.y + (windowHeight - (worldPoint.y - winMin.y)) * (viewportHeight / windowHeight)
    );

    return {screenX, screenY};
}