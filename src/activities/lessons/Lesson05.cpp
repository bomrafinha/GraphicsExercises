// ------- Corrigir ------------------------------
// Tema de Casa 05: Coração de Bézier

#include "../ActivityFactory.h"
#include "../../core/App.h"
#include "../../shapes/Circle.h"
#include "../../primitives/Polygon.h"
#include "../../dto/DrawingContext.h"
#include "../../algorithms/drawing/Bezier.h" // Inclui o algoritmo de Bézier
#include <vector>
#include <algorithm> // Para std::reverse

// --- DECLARAÇÃO E IMPLEMENTAÇÃO DO EXERCÍCIO ---

class Lesson05 : public App {
private:
    DrawingContext context;
    Circle circleTool;

public:
    Lesson05();
    void onRender() override;
};

Lesson05::Lesson05() 
    : App("Tema de Casa 05: Coracao de Bezier", 800, 600, Color(0, 156, 59)), // Fundo verde
      context(), 
      circleTool(context)
{
    // Configura o Renderer para usar ScanFill, que é ideal para polígonos.
    Renderer::getInstance().configure(
        renderer,
        Algorithm::Drawing::BRESENHAM, // Usamos Bresenham para as linhas da Bézier e o contorno do círculo
        Algorithm::Clipping::LIANG_BARSKY,
        Algorithm::Filling::SCAN_FILL
    );
}

void Lesson05::onRender() {
    // --- Definições de Cores e Tamanhos ---
    Color brazilYellow(255, 223, 0);
    Color ferrariRed(255, 28, 0);
    Point center(width / 2, height / 2);
    int circleRadius = static_cast<int>((std::min(width, height) * 0.85) / 2.0);
    int heartScale = static_cast<int>(circleRadius * 0.75);

    // --- Desenho da Cena ---

    // 1. Desenha o círculo amarelo (ouro) preenchido.
    // SINTAXE CORRIGIDA para o círculo.
    circleTool.drawFilled(renderer, {center, circleRadius}, brazilYellow);
    
    // 2. Cria o coração usando curvas de Bézier para a metade esquerda e espelhamento.
    std::vector<Point> leftCurvePoints;
    
    // Pontos de controle para as duas curvas que formam a metade esquerda do coração.
    Point bottomTip = {center.x, static_cast<int>(center.y) + heartScale}; // Ponta inferior do coração
    
    // Meio superior esquerdo
    Point topMidLeft = {center.x, static_cast<int>(center.y - heartScale * 0.75f)}; // Ponto mais alto do "vale" esquerdo
    
    // Ponto mais à esquerda do coração
    Point farLeft = {center.x - static_cast<int>(heartScale), center.y - static_cast<int>(heartScale * 0.2)};
    // Pontos de controle para a curva superior esquerda (do topo para a esquerda)
    Point c1_top_left_1 = {center.x - static_cast<int>(heartScale * 0.25), center.y - static_cast<int>(heartScale * 1.1)};
    Point c1_top_left_2 = {center.x - static_cast<int>(heartScale * 1.1), center.y - static_cast<int>(heartScale * 0.6)};

    // Pontos de controle para a curva inferior esquerda (da esquerda para a ponta inferior)
    Point c2_bottom_left_1 = {center.x - static_cast<int>(heartScale * 1.0), center.y + static_cast<int>(heartScale * 0.5)};
    Point c2_bottom_left_2 = {center.x - static_cast<int>(heartScale * 0.25), center.y + static_cast<int>(heartScale * 0.95)};


    const int steps = 30; // Mais passos para uma curva mais suave
    
    // Gera os vértices da primeira curva (do topoMidLeft até farLeft)
    for (int i = 0; i <= steps; ++i) {
        float t = static_cast<float>(i) / steps;
        // Usamos topMidLeft como p0 e farLeft como p3 para esta curva
        leftCurvePoints.push_back(Bezier::getCubicBezierPoint(t, topMidLeft, c1_top_left_1, c1_top_left_2, farLeft));
    }
    
    // Gera os vértices da segunda curva (do farLeft até bottomTip)
    for (int i = 1; i <= steps; ++i) { // Começa em 1 para não duplicar o ponto farLeft
        float t = static_cast<float>(i) / steps;
        // Usamos farLeft como p0 e bottomTip como p3 para esta curva
        leftCurvePoints.push_back(Bezier::getCubicBezierPoint(t, farLeft, c2_bottom_left_1, c2_bottom_left_2, bottomTip));
    }

    // 3. Espelha os vértices da metade esquerda para criar a metade direita.
    std::vector<Point> rightCurvePoints;
    for (const auto& p : leftCurvePoints) {
        int mirroredX = center.x + (center.x - p.x); // Espelha em relação ao centro.x
        rightCurvePoints.push_back({mirroredX, p.y});
    }
    // Inverte a ordem dos vértices da direita para que o polígono seja contínuo
    // (do bottomTip de volta ao topMidRight).
    std::reverse(rightCurvePoints.begin(), rightCurvePoints.end());

    // 4. Junta os pontos da metade esquerda (do topMidLeft ao bottomTip)
    // e os pontos da metade direita (do bottomTip ao topMidRight) para formar o polígono.
    // O ponto bottomTip já está em leftCurvePoints no final, e em rightCurvePoints no início (por causa do reverse).
    // Precisamos ajustar para não duplicar ou ter uma ordem errada.

    Polygon heartPoly;
    // Adiciona os pontos da curva esquerda (do topMidLeft até bottomTip)
    heartPoly.vertices.insert(heartPoly.vertices.end(), leftCurvePoints.begin(), leftCurvePoints.end());
    
    // Adiciona os pontos da curva direita (do bottomTip de volta ao topMidLeft)
    // O último ponto da leftCurvePoints é bottomTip.
    // O primeiro ponto da rightCurvePoints (após reverse) será topMidRight.
    // Queremos ir de bottomTip até topMidRight, então invertemos rightCurvePoints
    // e adicionamos. O ponto bottomTip é comum e não deve ser duplicado.
    // rightCurvePoints já está invertida, então ela vai do topMidRight até bottomTip.
    // Vamos adicionar todos os pontos de rightCurvePoints, exceto o último (que é bottomTip),
    // para evitar duplicidade.
    heartPoly.vertices.insert(heartPoly.vertices.end(), rightCurvePoints.begin(), rightCurvePoints.end() -1);
    
    // Adiciona o ponto de fechamento para garantir que o polígono esteja completo
    // Se o ponto inicial e final não são os mesmos, o ScanFill não fecha.
    // O polígono começa com topMidLeft e queremos que termine em topMidLeft também.
    // O último ponto adicionado de rightCurvePoints (antes de inverter) era topMidLeft espelhado.
    // Como invertemos, o ponto final do rightCurvePoints é bottomTip.
    // Para fechar corretamente, precisamos adicionar o 'topMidLeft' original.
    heartPoly.vertices.push_back(topMidLeft);


    // 5. Preenche e contorna o polígono do coração.
    Renderer::getInstance().fillPolygon(heartPoly, ferrariRed, center);
    Renderer::getInstance().drawPolygon(heartPoly, Color::Black);
}


// --- A "FÁBRICA" ---
std::unique_ptr<App> createLesson05() {
    return std::make_unique<Lesson05>();
}