#ifndef RECTANGLE_DATA_H
#define RECTANGLE_DATA_H

// DTO: Um contêiner simples para os dados necessários para definir um retângulo.
struct RectangleData {
    int x, y;       // Coordenada do canto superior esquerdo
    int width, height; // Largura e Altura

    RectangleData(int x = 0, int y = 0, int w = 0, int h = 0)
        : x(x), y(y), width(w), height(h) {}
};

#endif