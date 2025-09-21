#include "CohenSutherland.h"

CohenSutherland::OutCode CohenSutherland::computeOutCode(Point p, Point clipMin, Point clipMax) {
    OutCode code = INSIDE;
    if (p.x < clipMin.x) code |= LEFT;
    else if (p.x > clipMax.x) code |= RIGHT;
    if (p.y < clipMin.y) code |= BOTTOM;
    else if (p.y > clipMax.y) code |= TOP;
    return code;
}

bool CohenSutherland::clipLine(Point& p1, Point& p2, Point clipMin, Point clipMax) {
    OutCode outcode1 = computeOutCode(p1, clipMin, clipMax);
    OutCode outcode2 = computeOutCode(p2, clipMin, clipMax);
    bool accept = false;

    while (true) {
        if (!(outcode1 | outcode2)) { // Aceitação trivial
            accept = true;
            break;
        } else if (outcode1 & outcode2) { // Rejeição trivial
            break;
        } else {
            int x = 0, y = 0;
            OutCode outcodeOut = outcode1 ? outcode1 : outcode2;
            
            if (outcodeOut & TOP) {
                x = p1.x + (p2.x - p1.x) * (clipMax.y - p1.y) / (p2.y - p1.y);
                y = clipMax.y;
            } else if (outcodeOut & BOTTOM) {
                x = p1.x + (p2.x - p1.x) * (clipMin.y - p1.y) / (p2.y - p1.y);
                y = clipMin.y;
            } else if (outcodeOut & RIGHT) {
                y = p1.y + (p2.y - p1.y) * (clipMax.x - p1.x) / (p2.x - p1.x);
                x = clipMax.x;
            } else if (outcodeOut & LEFT) {
                y = p1.y + (p2.y - p1.y) * (clipMin.x - p1.x) / (p2.x - p1.x);
                x = clipMin.x;
            }

            if (outcodeOut == outcode1) {
                p1.x = x; p1.y = y;
                outcode1 = computeOutCode(p1, clipMin, clipMax);
            } else {
                p2.x = x; p2.y = y;
                outcode2 = computeOutCode(p2, clipMin, clipMax);
            }
        }
    }
    return accept;
}