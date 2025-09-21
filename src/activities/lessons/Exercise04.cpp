#include "../ActivityFactory.h"
#include "../../core/App.h"
#include "../../shapes/RegularPolygon.h"
#include "../../dto/DrawingContext.h"
#include "../../dto/RegularPolygonData.h"
#include "../../algorithms/transformations/Transform.h"

// Includes necessários para o cálculo da estrela
#include <vector>
#include <cmath>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

// --- DECLARAÇÃO E IMPLEMENTAÇÃO DO EXERCÍCIO ---

class Exercise04 : public App {
private:
    DrawingContext context;
    RegularPolygon polygonTool;

public:
    Exercise04();
    void onRender() override;
};

Exercise04::Exercise04() 
    : App("Exercicio 04: Poligonos", 800, 600, Color(40, 70, 100)),
      context(), 
      polygonTool(context) 
{
    context.defaultColor = Color::White;
}

void Exercise04::onRender() {
    // 1. Triângulo (3 lados) de borda
    polygonTool.drawOutline(renderer, {{150, 150}, 100, 3});

    // 2. Quadrado (4 lados) rotacionado
    Polygon squarePoly;
    squarePoly.vertices.push_back({350, 50});
    squarePoly.vertices.push_back({450, 50});
    squarePoly.vertices.push_back({450, 150});
    squarePoly.vertices.push_back({350, 150});
    Transform::rotate(squarePoly, {400, 100}, 45.0f);
    Renderer::getInstance().drawPolygon(squarePoly, Color::Blue);

    // 3. Pentágono (5 lados) de borda
    polygonTool.drawOutline(renderer, {{600, 150}, 80, 5}, Color::Green);

    // 4. Hexágono (6 lados) preenchido
    RegularPolygonData hexData({150, 400}, 100, 6);
    polygonTool.drawFilled(renderer, hexData, Color(255,165,0), Color::Red); // Borda laranja, preenchimento vermelho

    // 5. Octógono (8 lados) preenchido
    RegularPolygonData octData({650, 400}, 100, 8);
    polygonTool.drawFilled(renderer, octData, Color(128,0,128)); // Preenchimento roxo

    // --- 6. ESTRELA (PENTAGRAMA) ---
    
    // a. Define os parâmetros da estrela
    Point starCenter = {400, 350};
    int starRadius = 100;
    int numPoints = 5;

    // b. Calcula os 5 vértices, como se fosse um pentágono
    std::vector<Point> vertices;
    float angleStep = 2.0f * M_PI / numPoints;
    for (int i = 0; i < numPoints; ++i) {
        float angle = i * angleStep - M_PI / 2.0f; // -M_PI/2 para alinhar um ponto ao topo
        int x = starCenter.x + static_cast<int>(starRadius * cos(angle));
        int y = starCenter.y + static_cast<int>(starRadius * sin(angle));
        vertices.push_back({x, y});
    }

    // c. Cria a primitiva Polygon, conectando os vértices na ordem "pulada"
    Polygon star;
    star.vertices.push_back(vertices[0]);
    star.vertices.push_back(vertices[2]);
    star.vertices.push_back(vertices[4]);
    star.vertices.push_back(vertices[1]);
    star.vertices.push_back(vertices[3]);

    // d. Desenha e preenche a estrela usando o Renderer
    Renderer::getInstance().fillPolygon(star, Color::Yellow, starCenter);
}


// --- A "FÁBRICA" ---
std::unique_ptr<App> createExercise04() {
    return std::make_unique<Exercise04>();
}