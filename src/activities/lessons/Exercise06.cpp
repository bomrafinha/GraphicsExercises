//----- Corrigir ----------------------------
// Exercicio 06: Formas de Bézier
#include "../ActivityFactory.h"
#include "../../core/App.h"
#include "../../algorithms/drawing/Bezier.h"

// --- DECLARAÇÃO E IMPLEMENTAÇÃO DO EXERCÍCIO ---

class Exercise06 : public App {
public:
    Exercise06();
    void onRender() override;
};

Exercise06::Exercise06() 
    : App("Exercicio 06: Formas de Bezier", 800, 600, Color(240, 240, 240)) // Fundo cinza claro
{
}

void Exercise06::onRender() {
    Renderer& r = Renderer::getInstance();
    Color drawColor = Color::Black;

    // --- 1. Forma da Esquerda ("Ponto de Esquina") ---
    // Desenha a quina com duas linhas retas, a curva e a haste vertical.
    Point corner_p1 = {50, 100};
    Point corner_p2 = {200, 100};
    Point corner_p3 = {200, 150};
    Point corner_curve_end = {150, 450};
    Point corner_stem_end = {150, 550};
    
    r.drawLine(corner_p1, corner_p2, drawColor);
    r.drawLine(corner_p2, corner_p3, drawColor);
    Bezier::drawCurve(renderer, corner_p3, {200, 250}, {150, 350}, corner_curve_end, drawColor);
    r.drawLine(corner_curve_end, corner_stem_end, drawColor); // Haste vertical


    // --- 2. Forma do Topo Direito ("Ponto de Curva") ---
    // Desenha a curva de Bézier e suas duas hastes verticais.
    Point curve_p0 = {300, 200};
    Point curve_p3 = {750, 200};
    Bezier::drawCurve(renderer, curve_p0, {350, 50}, {700, 50}, curve_p3, drawColor);

    // Pontos de início e fim das hastes (coordenadas estimadas da imagem)
    Point stem2_start_L = {409, 264};
    Point stem2_end_L = {409, 550};
    r.drawLine(stem2_start_L, stem2_end_L, drawColor);
    
    Point stem2_start_R = {641, 264};
    Point stem2_end_R = {641, 550};
    r.drawLine(stem2_start_R, stem2_end_R, drawColor);


    // --- 3. Forma de Baixo Direito ("Ponto Tangente") ---
    // Desenha a segunda curva e suas duas hastes verticais.
    Point tangent_p0 = {400, 500};
    Point tangent_p3 = {700, 500};
    Bezier::drawCurve(renderer, tangent_p0, {450, 350}, {650, 350}, tangent_p3, drawColor);

    Point stem3_start_L = {481, 523};
    Point stem3_end_L = {481, 550};
    r.drawLine(stem3_start_L, stem3_end_L, drawColor);

    Point stem3_start_R = {669, 523};
    Point stem3_end_R = {669, 550};
    r.drawLine(stem3_start_R, stem3_end_R, drawColor);
}


// --- A "FÁBRICA" ---
std::unique_ptr<App> createExercise06() {
    return std::make_unique<Exercise06>();
}