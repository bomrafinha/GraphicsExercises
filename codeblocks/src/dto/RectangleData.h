#ifndef RECTANGLE_DATA_H
#define RECTANGLE_DATA_H

struct RectangleData {
    int x, y;
    int width, height;

    RectangleData(int x = 0, int y = 0, int w = 0, int h = 0)
        : x(x), y(y), width(w), height(h) {}
};

#endif
