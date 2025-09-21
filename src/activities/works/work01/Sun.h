#ifndef SUN_H
#define SUN_H

#include "../../../primitives/Polygon.h"
#include "../../../primitives/Color.h"
#include "../../../dto/CircleData.h"
#include <vector>
#include <SDL2/SDL.h>

class Sun {
private:
    // A geometria do Sol (corpo e raios) é armazenada em coordenadas de tela (pixels)
    CircleData body;
    std::vector<Polygon> rays;
    Color bodyColor;
    Color rayColor;

public:
    // O construtor agora recebe a posição e o raio JÁ EM PIXELS.
    Sun(Point screenPosition, int screenRadius, Color color);
    
    // Métodos de transformação operam em coordenadas de tela
    void translate(int dx, int dy);
    void draw(SDL_Renderer* renderer);
};

#endif