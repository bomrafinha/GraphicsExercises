#include "LiangBarsky.h"
#include <algorithm>

bool LiangBarsky::clipLine(Point& p1, Point& p2, Point clipMin, Point clipMax) {
    float t0 = 0.0f;
    float t1 = 1.0f;
    float dx = p2.x - p1.x;
    float dy = p2.y - p1.y;

    float p[4], q[4];
    p[0] = -dx; q[0] = p1.x - clipMin.x;
    p[1] = dx;  q[1] = clipMax.x - p1.x;
    p[2] = -dy; q[2] = p1.y - clipMin.y;
    p[3] = dy;  q[3] = clipMax.y - p1.y;

    for (int i = 0; i < 4; i++) {
        if (p[i] == 0) {
            if (q[i] < 0) return false;
        } else {
            float t = q[i] / p[i];
            if (p[i] < 0) t0 = std::max(t0, t);
            else t1 = std::min(t1, t);
        }
    }

    if (t0 > t1) return false;

    Point new_p1 = { (int)(p1.x + t0 * dx), (int)(p1.y + t0 * dy) };
    Point new_p2 = { (int)(p1.x + t1 * dx), (int)(p1.y + t1 * dy) };
    
    p1 = new_p1;
    p2 = new_p2;
    return true;
}