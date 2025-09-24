#include "Work01.h"
#include "../../../algorithms/transformations/WindowViewport.h"
#include "../../../dto/SceneObjectData.h"
#include "SceneDataParser.h"
#include <vector>

Work01::Work01(const std::string& csvFilePath) : App("Trabalho 01: Cena do CSV", 1024, 768) { 
    std::vector<SceneObjectData> sceneData = SceneDataParser::parseSceneFile(csvFilePath);

    if (!sceneData.empty() && sceneData[0].type == ObjectType::TELA) {
        const auto& tela = sceneData[0];
        this->sru_size = tela.meters;
        this->backgroundColor = SceneObjectData::convertStringToColor(tela.color_main);
        this->width = tela.resolution.x;
        this->height = tela.resolution.y;
        SDL_SetWindowSize(window, this->width, this->height);
        SDL_SetWindowTitle(window, "Trabalho 01: Cena do CSV");
    } else {
        this->sru_size = {40, 30};
        this->backgroundColor = Color::Blue;
        SDL_SetWindowSize(window, 1024, 768);
        SDL_SetWindowTitle(window, "Trabalho 01: Cena (Padrao)");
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
                suns.emplace_back(srdPos, srdRadius, SceneObjectData::convertStringToColor(data.color_main));
                break;
            }
            case ObjectType::CERCA: {
                Point srdPos = WindowViewport::transform(data.location, sru_min, sru_size, srd_min, srd_size);
                int srdHeight = static_cast<int>(data.height * scaleRatioY);
                int srdTotalWidth = static_cast<int>(data.width * scaleRatioX);
                int srdRailHeight = static_cast<int>(srdHeight * 0.1f);
                fences.emplace_back(srdPos, srdTotalWidth, srdHeight, srdRailHeight, SceneObjectData::convertStringToColor(data.color_main), data.inclination);
                break;
            }
            case ObjectType::ARVORE: {
                Point srdPos = WindowViewport::transform(data.location, sru_min, sru_size, srd_min, srd_size);
                int srdBaseWidth = static_cast<int>(data.width * scaleRatioX);
                int srdTotalHeight = static_cast<int>(data.height * scaleRatioY);
                trees.emplace_back(srdPos, srdBaseWidth, srdTotalHeight, SceneObjectData::convertStringToColor(data.color_trunk), SceneObjectData::convertStringToColor(data.color_leaves));
                break;
            }
            case ObjectType::CASA: {
                Point srdPos = WindowViewport::transform(data.location, sru_min, sru_size, srd_min, srd_size);
                int srdWidth = static_cast<int>(data.width * scaleRatioX);
                int srdHeight = static_cast<int>(data.height * scaleRatioY);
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
std::unique_ptr<App> createWork01(const std::string& csvFilePath) {
    return std::make_unique<Work01>(csvFilePath);
}
