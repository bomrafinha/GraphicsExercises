#ifndef WINDOW_VIEWPORT_H
#define WINDOW_VIEWPORT_H

#include "../../primitives/Point.h"

class WindowViewport {
public:
    static Point transform(const Point& worldPoint, Point winMin, Point winMax, Point viewMin, Point viewMax);
};
#endif