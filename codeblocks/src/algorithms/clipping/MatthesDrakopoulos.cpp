#include "MatthesDrakopoulos.h"

bool MatthesDrakopoulos::clipLine(Point& p1, Point& p2, Point clipMin, Point clipMax) {
    if ((p1.x < clipMin.x && p2.x < clipMin.x) || (p1.x > clipMax.x && p2.x > clipMax.x) ||
        (p1.y < clipMin.y && p2.y < clipMin.y) || (p1.y > clipMax.y && p2.y > clipMax.y)) {
        return false;
    }

    Point points[2] = {p1, p2};
    for (int i = 0; i < 2; ++i) {
        if (points[i].x < clipMin.x) {
            points[i].y += (p2.y - p1.y) * (clipMin.x - points[i].x) / (p2.x - p1.x);
            points[i].x = clipMin.x;
        } else if (points[i].x > clipMax.x) {
            points[i].y += (p2.y - p1.y) * (clipMax.x - points[i].x) / (p2.x - p1.x);
            points[i].x = clipMax.x;
        }
        if (points[i].y < clipMin.y) {
            points[i].x += (p2.x - p1.x) * (clipMin.y - points[i].y) / (p2.y - p1.y);
            points[i].y = clipMin.y;
        } else if (points[i].y > clipMax.y) {
            points[i].x += (p2.x - p1.x) * (clipMax.y - points[i].y) / (p2.y - p1.y);
            points[i].y = clipMax.y;
        }
    }

    p1 = points[0];
    p2 = points[1];
    return true;
}