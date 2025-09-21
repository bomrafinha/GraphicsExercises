#include "Work01.h"
#include "../../../algorithms/transformations/WindowViewport.h"
#include <vector>

Work01::Work01() 
    : App("Trabalho 01: Calculando Postes da Cerca", 1024, 768, Color(135, 206, 250))
{
    // --- 1. Define os parâmetros da Cena ---
    sru_size = {40, 30};
    Point srd_size = {width, height};
    Point sru_min = {0, 0};
    Point srd_min = {0, 0};
    float scaleRatioX = (float)srd_size.x / sru_size.x;
    float scaleRatioY = (float)srd_size.y / sru_size.y;
    
    Renderer::getInstance().configure(renderer);
    
    // --- 2. Cria o Sol (como antes) ---
    // (código do Sol omitido para focar na Cerca)
    
    // --- 3. DADOS DA CERCA (Simulando o CSV com a nova regra) ---
    Point fenceSruPos = {2, 10};        // Posição em metros
    float fenceSruTotalWidth = 20.0f; // LARGURA TOTAL da cerca em metros
    float fenceSruPostHeight = 1.5f;    // Altura do poste em metros
    Color fenceColor = Color::Yellow;
    float fenceRotation = 10.0f;

    // --- 4. WORK01 FAZ A CONVERSÃO E O CÁLCULO ---
    
    // Converte a posição e as dimensões para pixels (SRD)
    Point fenceSrdPos = WindowViewport::transform(fenceSruPos, sru_min, sru_size, srd_min, srd_size);
    int fenceSrdTotalWidth = static_cast<int>(fenceSruTotalWidth * scaleRatioX);
    int fenceSrdPostHeight = static_cast<int>(fenceSruPostHeight * scaleRatioY);
    // A largura de cada poste será uma fração da altura, por exemplo.
    int fenceSrdPostWidth = static_cast<int>(fenceSrdPostHeight * 0.15f);
    int fenceSrdRailHeight = static_cast<int>(fenceSrdPostHeight * 0.1f);

    // CÁLCULO DO NÚMERO DE POSTES
    // Como você disse, a quantidade de postes é definida no fonte.
    // Vamos usar um valor fixo para o teste.
    int numPosts = 10;
    
    // --- 5. CRIA O OBJETO FENCE COM OS DADOS CALCULADOS ---
    fence = std::make_unique<Fence>(
        fenceSrdPos, 
        numPosts, 
        fenceSrdPostHeight, 
        fenceSrdPostWidth, 
        fenceSrdRailHeight, 
        fenceColor,
        fenceRotation
    );
}

void Work01::onRender() {
    // if (sun) { sun->draw(renderer); } // Desativado para focar no teste da cerca
    if (fence) {
        fence->draw(renderer);
    }
}

// --- A "FÁBRICA" ---
#include <memory>
#include "../../ActivityFactory.h"
std::unique_ptr<App> createWork01() {
    return std::make_unique<Work01>();
}