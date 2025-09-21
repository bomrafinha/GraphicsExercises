#include "Work01.h"
#include "../../../algorithms/transformations/WindowViewport.h"
#include <vector> // Necessário para std::vector, se ainda não estiver

Work01::Work01() 
    : App("Trabalho 01: Testando a Classe Fence (FINALMENTE CORRIGIDA)", 1024, 768, Color(135, 206, 250)) // Céu azul
{
    // --- 1. Define os parâmetros da Cena (SRU e SRD) ---
    sru_size = {40, 30}; // Universo de 40x30 metros
    Point srd_size = {width, height}; // Tela de 1024x768 pixels
    Point sru_min = {0, 0};
    Point srd_min = {0, 0};
    
    Renderer::getInstance().configure(renderer);
    
    // --- 2. Cria o Sol (como antes, para ter um contexto visual) ---
    Point sunSruPosition = {36, 26}; // Posição em metros do CSV
    float sunSruWidth = 2.0f;        // Largura em metros do CSV
    Color sunColor = Color::Yellow; // Cor Laranja do CSV

    Point sunSrdPosition = WindowViewport::transform(sunSruPosition, sru_min, sru_size, srd_min, srd_size);
    float scaleRatioX = (float)srd_size.x / sru_size.x;
    int sunSrdRadius = static_cast<int>((sunSruWidth / 2.0f) * scaleRatioX);
    sun = std::make_unique<Sun>(sunSrdPosition, sunSrdRadius, sunColor);


    // --- 3. SIMULANDO A LEITURA DA CERCA DO CSV ---
    // Parâmetros da Cerca do CSV (em metros)
    Point fenceSruPos = {10, 20}; // Localizacao;0;10;
    float fenceSruHeight = 1.5f; // Altura;1;
    float fenceSruWidth = 1.0f;  // Largura;1; (largura de um poste, não da cerca inteira)
    Color fenceCsvColor = Color::White; // Cor;Amarela;
    float fenceRotationDegrees = 0.0f; // Inclinacao;10;
    int numPostsFromCsv = 5; // Contamos 4 cercas no CSV, cada uma representa um poste.

    // --- 4. WORK01 FAZ A CONVERSÃO PARA PIXELS E CRIA A CERCA ---
    
    // Converte a posição base da cerca para pixels
    Point fenceSrdPos = WindowViewport::transform(fenceSruPos, sru_min, sru_size, srd_min, srd_size);

    // Converte as dimensões base dos postes e corrimãos para pixels
    float scaleRatioY = (float)srd_size.y / sru_size.y;
    int fenceSrdHeight = static_cast<int>(fenceSruHeight * scaleRatioY);
    int fenceSrdWidth = static_cast<int>(fenceSruWidth * scaleRatioX);
    int fenceSrdRailHeight = static_cast<int>(0.12f * scaleRatioY); // Um valor razoável para a altura do corrimão

    // Cria a instância da Cerca com os dados em PIXELS
    fence = std::make_unique<Fence>(
        fenceSrdPos, 
        numPostsFromCsv, 
        fenceSrdHeight, 
        fenceSrdWidth, 
        fenceSrdRailHeight, 
        fenceCsvColor,
        fenceRotationDegrees // Inclinação
    );
}

void Work01::onRender() {
    // Desenha o Sol
    if (sun) {
        sun->draw(renderer);
    }
    // Desenha a Cerca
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