#include "Renderer.h"
#include <SDL2/SDL_render.h>

// Includes de todos os algoritmos que o Renderer pode chamar
#include "drawing/Bresenham.h"
#include "drawing/XiaolinWu.h"
#include "clipping/CohenSutherland.h"
#include "clipping/LiangBarsky.h"
#include "clipping/MatthesDrakopoulos.h"
#include "filling/ScanFill.h"
#include "filling/FloodFill.h"

// O construtor privado inicializa com valores padrão.
Renderer::Renderer() {
    drawingAlgorithmChoice = Algorithm::Drawing::BRESENHAM;
    clippingAlgorithmChoice = Algorithm::Clipping::LIANG_BARSKY;
    fillingAlgorithmChoice = Algorithm::Filling::SCAN_FILL;
    sdl_renderer = nullptr;
}

// Retorna a única instância da classe (padrão Singleton).
Renderer& Renderer::getInstance() {
    static Renderer instance;
    return instance;
}

// Configura a instância única com as escolhas do usuário e o renderer do SDL.
void Renderer::configure(SDL_Renderer* renderer, Algorithm::Drawing drawAlgo, Algorithm::Clipping clipAlgo, Algorithm::Filling fillAlgo) {
    this->sdl_renderer = renderer;
    this->drawingAlgorithmChoice = drawAlgo;
    this->clippingAlgorithmChoice = clipAlgo;
    this->fillingAlgorithmChoice = fillAlgo;
}

// --- Implementação da API de Desenho ---

void Renderer::drawLine(Point p1, Point p2, Color color) {
    if (!sdl_renderer) return;
    switch (drawingAlgorithmChoice) {
        case Algorithm::Drawing::XIAOLIN_WU:
            SDL_SetRenderDrawBlendMode(sdl_renderer, SDL_BLENDMODE_BLEND);
            XiaolinWu::drawLine(sdl_renderer, p1, p2, color);
            break;
        case Algorithm::Drawing::BRESENHAM:
        default:
            SDL_SetRenderDrawBlendMode(sdl_renderer, SDL_BLENDMODE_NONE);
            Bresenham::drawLine(sdl_renderer, p1, p2, color);
            break;
    }
}

void Renderer::drawCircle(Point center, int radius, Color color) {
    if (!sdl_renderer) return;
    Bresenham::drawCircle(sdl_renderer, center, radius, color);
}

void Renderer::drawPolygon(const Polygon& polygon, Color color) {
    if (!sdl_renderer) return;
    const auto& vertices = polygon.vertices;
    if (vertices.size() < 2) return;
    for (size_t i = 0; i < vertices.size(); ++i) {
        // Usa o método drawLine da própria classe para respeitar a escolha do algoritmo
        drawLine(vertices[i], vertices[(i + 1) % vertices.size()], color);
    }
}

void Renderer::drawClippedLine(Point p1, Point p2, Color color, Point minClip, Point maxClip) {
    if (!sdl_renderer) return;
    
    bool isVisible = false;
    
    switch (clippingAlgorithmChoice) {
        case Algorithm::Clipping::COHEN_SUTHERLAND:
             isVisible = CohenSutherland::clipLine(p1, p2, minClip, maxClip);
             break;
        case Algorithm::Clipping::MATTHES_DRAKOPOULOS:
             isVisible = MatthesDrakopoulos::clipLine(p1, p2, minClip, maxClip);
             break;
        case Algorithm::Clipping::LIANG_BARSKY:
        default:
             isVisible = LiangBarsky::clipLine(p1, p2, minClip, maxClip);
             break;
    }

    if (isVisible) {
        drawLine(p1, p2, color);
    }
}

void Renderer::floodFill(Point seed, Color color) {
    if (!sdl_renderer) return;

    // Esta chamada usa a configuração de STACK ou QUEUE definida no App.cpp
    if (fillingAlgorithmChoice == Algorithm::Filling::FLOOD_FILL_STACK) {
        FloodFill::run(sdl_renderer, seed, color, FloodFill::Method::STACK);
    } else if (fillingAlgorithmChoice == Algorithm::Filling::FLOOD_FILL_QUEUE) {
        FloodFill::run(sdl_renderer, seed, color, FloodFill::Method::QUEUE);
    }
}

void Renderer::fillPolygon(const Polygon& polygon, Color color, Point seed) {
    if (!sdl_renderer) return;
    switch(fillingAlgorithmChoice) {
        case Algorithm::Filling::FLOOD_FILL_STACK:
            drawPolygon(polygon, color); 
            FloodFill::run(sdl_renderer, seed, color, FloodFill::Method::STACK);
            break;
        case Algorithm::Filling::FLOOD_FILL_QUEUE:
            drawPolygon(polygon, color);
            FloodFill::run(sdl_renderer, seed, color, FloodFill::Method::QUEUE);
            break;
        case Algorithm::Filling::SCAN_FILL:
        default:
            ScanFill::fillPolygon(sdl_renderer, polygon, color);
            break;
    }
}