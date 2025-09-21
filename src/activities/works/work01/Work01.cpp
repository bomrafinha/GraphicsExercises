#include "Work01.h"
#include "../../../algorithms/transformations/WindowViewport.h"
#include <vector>

Work01::Work01() 
    : App("Trabalho 01: Cena Completa", 1024, 768, Color(135, 206, 250)) // Céu azul
{
    // --- 1. Define os parâmetros da Cena ---
    sru_size = {40, 30};
    Point srd_size = {width, height};
    Point sru_min = {0, 0};
    Point srd_min = {0, 0};
    float scaleRatioX = (float)srd_size.x / sru_size.x;
    float scaleRatioY = (float)srd_size.y / sru_size.y;
    
    Renderer::getInstance().configure(renderer);
    
    // --- 2. Cria o Sol ---
    Point sunSruPosition = {36, 26};
    float sunSruWidth = 2.0f;
    Color sunColor = Color(255, 165, 0);
    Point sunSrdPosition = WindowViewport::transform(sunSruPosition, sru_min, sru_size, srd_min, srd_size);
    int sunSrdRadius = static_cast<int>((sunSruWidth / 2.0f) * scaleRatioX);
    sun = std::make_unique<Sun>(sunSrdPosition, sunSrdRadius, sunColor);

// --- 3. Cria a Cerca ---
    Point fenceSruPos = {10, 25};
    float fenceSruTotalWidth = 10.0f; // Este é o valor que a Fence agora usará para o seu tamanho total
    float fenceSruPostHeight = 1.5f;
    Color fenceColor = Color::Yellow;
    float fenceRotation = 10.0f;
    // int numPosts = 7; // REMOVIDO: Não é mais passado para o construtor da Fence

    Point fenceSrdPos = WindowViewport::transform(fenceSruPos, sru_min, sru_size, srd_min, srd_size);
    int fenceSrdPostHeight = static_cast<int>(fenceSruPostHeight * scaleRatioY);
    // int fenceSrdPostWidth = static_cast<int>(fenceSrdPostHeight * 0.15f); // REMOVIDO: Calculado internamente
    int fenceSrdRailHeight = static_cast<int>(fenceSrdPostHeight * 0.1f);
    int fenceSrdTotalWidth = static_cast<int>(fenceSruTotalWidth * scaleRatioX); // Convertendo a largura total
    
    fence = std::make_unique<Fence>(
        fenceSrdPos, 
        fenceSrdTotalWidth, // NOVO: Passando a largura total em pixels
        fenceSrdPostHeight, 
        fenceSrdRailHeight, 
        fenceColor,
        fenceRotation
    );

    // --- 4. Cria as Árvores ---
    // Árvore 1
    Point treeSruPos = {5, 20};
    float treeSruHeight = 5.0f;
    float treeSruWidth = 4.0f;
    Color trunkCsvColor = {139, 69, 19};
    Color leavesCsvColor = {0, 100, 0};
    Point treeSrdPos = WindowViewport::transform(treeSruPos, sru_min, sru_size, srd_min, srd_size);
    int treeSrdBaseWidth = static_cast<int>(treeSruWidth * scaleRatioX);
    int treeSrdTotalHeight = static_cast<int>(treeSruHeight * scaleRatioY);
    trees.emplace_back(treeSrdPos, treeSrdBaseWidth, treeSrdTotalHeight, trunkCsvColor, leavesCsvColor);
    
    // Árvore 2
    Point tree2SruPos = {16, 30};
    float tree2SruHeight = 6.0f;
    float tree2SruWidth = 7.0f;
    Color trunk2CsvColor = {139, 69, 19};
    Color leaves2CsvColor = {50, 205, 50};
    Point tree2SrdPos = WindowViewport::transform(tree2SruPos, sru_min, sru_size, srd_min, srd_size);
    int tree2SrdBaseWidth = static_cast<int>(tree2SruWidth * scaleRatioX);
    int tree2SrdTotalHeight = static_cast<int>(tree2SruHeight * scaleRatioY);
    trees.emplace_back(tree2SrdPos, tree2SrdBaseWidth, tree2SrdTotalHeight, trunk2CsvColor, leaves2CsvColor);

    // --- 5. Cria a Casa ---
    // Parâmetros da Casa do CSV (em metros)
    Point houseSruPos = {10, 10};
    float houseSruHeight = 3.0f;
    float houseSruWidth = 10.0f;
    Color wallColor = Color::Yellow;
    Color roofColor = Color::Red;
    Color doorColor = {139, 69, 19};

    // WORK01 FAZ A CONVERSÃO E CRIA A CASA
    Point houseSrdPos = WindowViewport::transform(houseSruPos, sru_min, sru_size, srd_min, srd_size);
    int houseSrdWidth = static_cast<int>(houseSruWidth * scaleRatioX);
    int houseSrdHeight = static_cast<int>(houseSruHeight * scaleRatioY);

    houses.emplace_back(houseSrdPos, houseSrdWidth, houseSrdHeight, wallColor, roofColor, doorColor);
}

void Work01::onRender() {
    if (sun) {
        sun->draw(renderer);
    }
    if (fence) {
        fence->draw(renderer);
    }
    for (auto& tree : trees) {
        tree.draw(renderer);
    }
    // CORREÇÃO AQUI: Loop para desenhar as casas!
    for (auto& house : houses) {
        house.draw(renderer);
    }
}

// --- A "FÁBRICA" ---
#include <memory>
#include "../../ActivityFactory.h"
std::unique_ptr<App> createWork01() {
    return std::make_unique<Work01>();
}