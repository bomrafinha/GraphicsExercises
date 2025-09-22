#include "Work01.h"
#include "../../../algorithms/transformations/WindowViewport.h"
#include "../../../dto/SceneObjectData.h"
#include <vector>
// Não precisa mais de <map> aqui nem da função stringToColor local.

Work01::Work01() : App("Trabalho 01: Renderizador de Cena", 1024, 768) {
    
    std::vector<SceneObjectData> sceneData;

    // A carga manual da lista 'sceneData' permanece a mesma.
    // Você só precisaria do color_main para a Tela.
    sceneData.push_back({ObjectType::TELA, {}, 0, 0, 0, "Azul", "", "", "", "", "", {1024, 768}, {40, 30}});

    sceneData.push_back({ObjectType::CASA, {10, 10}, 3, 10, 0, "", "Amarelo", "Vermelho", "Marrom"});

    sceneData.push_back({ObjectType::ARVORE, {5, 20}, 5, 4, 0, "", "", "", "", "Marrom", "Verde"});
    sceneData.push_back({ObjectType::ARVORE, {16, 30}, 6, 7, 0, "", "", "", "", "Marrom", "Verde"});

    sceneData.push_back({ObjectType::CERCA, {0, 10}, 1, 1, 10, "Amarela"});
    sceneData.push_back({ObjectType::CERCA, {1, 11}, 1, 1, 10, "Vermelho"});
    sceneData.push_back({ObjectType::CERCA, {2, 10}, 1, 1, 10, "Amarela"});
    sceneData.push_back({ObjectType::CERCA, {3, 10}, 1, 1, 10, "Amarela"});

    sceneData.push_back({ObjectType::ARVORE, {16, 30}, 6, 7, -15, "", "", "", "", "Marrom", "Lima"}); // Arvore com inclinação

    sceneData.push_back({ObjectType::SOL, {36, 26}, 2, 2, 0, "Laranja"});


    if (!sceneData.empty() && sceneData[0].type == ObjectType::TELA) {
        const auto& tela = sceneData[0];
        this->sru_size = tela.meters;
        // ATUALIZADO: Chama o método de conversão do DTO
        this->backgroundColor = SceneObjectData::convertStringToColor(tela.color_main);
        SDL_SetWindowSize(window, tela.resolution.x, tela.resolution.y);
        SDL_SetWindowTitle(window, "Trabalho 01: Cena do CSV");
    }

    Point srd_size = {width, height};
    Point sru_min = {0, 0};
    Point srd_min = {0, 0};
    float scaleRatioX = (float)srd_size.x / sru_size.x;
    float scaleRatioY = (float)srd_size.y / sru_size.y;
    
    Renderer::getInstance().configure(renderer);
    
    for (size_t i = 1; i < sceneData.size(); ++i) {
        const auto& data = sceneData[i];
        
        switch (data.type) {
            case ObjectType::SOL: {
                Point srdPos = WindowViewport::transform(data.location, sru_min, sru_size, srd_min, srd_size);
                int srdRadius = static_cast<int>((data.width / 2.0f) * scaleRatioX);
                // ATUALIZADO: Chama o método de conversão do DTO
                suns.emplace_back(srdPos, srdRadius, SceneObjectData::convertStringToColor(data.color_main));
                break;
            }
            case ObjectType::CERCA: {
                Point srdPos = WindowViewport::transform(data.location, sru_min, sru_size, srd_min, srd_size);
                int srdHeight = static_cast<int>(data.height * scaleRatioY);
                int srdWidth = static_cast<int>(data.width * scaleRatioX);
                int srdRailHeight = static_cast<int>(srdHeight * 0.1f);
                // ATUALIZADO: Chama o método de conversão do DTO
                fences.emplace_back(srdPos, srdWidth, srdHeight, srdRailHeight, SceneObjectData::convertStringToColor(data.color_main), data.inclination);
                break;
            }
            case ObjectType::ARVORE: {
                Point srdPos = WindowViewport::transform(data.location, sru_min, sru_size, srd_min, srd_size);
                int srdBaseWidth = static_cast<int>(data.width * scaleRatioX);
                int srdTotalHeight = static_cast<int>(data.height * scaleRatioY);
                // ATUALIZADO: Chama o método de conversão do DTO para tronco e folhas
                trees.emplace_back(srdPos, srdBaseWidth, srdTotalHeight, SceneObjectData::convertStringToColor(data.color_trunk), SceneObjectData::convertStringToColor(data.color_leaves));
                break;
            }
            case ObjectType::CASA: {
                Point srdPos = WindowViewport::transform(data.location, sru_min, sru_size, srd_min, srd_size);
                int srdWidth = static_cast<int>(data.width * scaleRatioX);
                int srdHeight = static_cast<int>(data.height * scaleRatioY);
                // ATUALIZADO: Chama o método de conversão do DTO para parede, telhado e porta
                houses.emplace_back(srdPos, srdWidth, srdHeight, SceneObjectData::convertStringToColor(data.color_wall), SceneObjectData::convertStringToColor(data.color_roof), SceneObjectData::convertStringToColor(data.color_door));
                break;
            }
            default: break;
        }
    }
}

void Work01::onRender() {
    for (auto& sun : suns) sun.draw(renderer);
    for (auto& house : houses) house.draw(renderer);
    for (auto& tree : trees) tree.draw(renderer);
    for (auto& fence : fences) fence.draw(renderer);
}

#include <memory>
#include "../../ActivityFactory.h"
std::unique_ptr<App> createWork01() {
    return std::make_unique<Work01>();
}