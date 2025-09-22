#include "Work01.h"
#include "../../../algorithms/transformations/WindowViewport.h"
#include "../../../dto/SceneObjectData.h"
#include "SceneDataParser.h" // Inclui o parser da cena
#include <vector>

// Work01 agora espera o caminho do arquivo CSV no construtor.
// Isso significa que a classe App (base) também precisará ser adaptada.
// Para este momento, vamos passar um nome de arquivo fixo, mas a ideia é vir da linha de comando.
Work01::Work01(const std::string& csvFilePath) : App("Trabalho 01: Cena do CSV", 1024, 768) { 
    // Por enquanto, o nome do arquivo CSV é fixo.
    // No final, você passaria isso do main para o construtor do Work01.
    // std::string csvFilePath = "D:/Softwares/Faculdade/GraphicsExercises/app/scene.csv"; // <<<<<<<< Defina o caminho do seu arquivo CSV aqui!

    // --- 1. LÊ E PROCESSA O ARQUIVO CSV USANDO O PARSER ---
    std::vector<SceneObjectData> sceneData = SceneDataParser::parseSceneFile(csvFilePath);

    // --- 2. PROCESSA O OBJETO TELA PRIMEIRO ---
    if (!sceneData.empty() && sceneData[0].type == ObjectType::TELA) {
        const auto& tela = sceneData[0];
        this->sru_size = tela.meters;
        this->backgroundColor = SceneObjectData::convertStringToColor(tela.color_main);
        SDL_SetWindowSize(window, tela.resolution.x, tela.resolution.y);
        SDL_SetWindowTitle(window, "Trabalho 01: Cena do CSV");
    } else {
        // Se a tela não for o primeiro objeto ou não existir, use valores padrão
        this->sru_size = {40, 30};
        this->backgroundColor = Color::Blue;
        SDL_SetWindowSize(window, 1024, 768);
        SDL_SetWindowTitle(window, "Trabalho 01: Cena (Padrao)");
    }

    // --- 3. PROCESSA O RESTO DOS OBJETOS ---
    Point srd_size = {width, height};
    Point sru_min = {0, 0}; // O universo SRU sempre começa em (0,0) inferior esquerdo
    Point srd_min = {0, 0}; // A janela SRD sempre começa em (0,0) superior esquerdo
    float scaleRatioX = (float)srd_size.x / sru_size.x;
    float scaleRatioY = (float)srd_size.y / sru_size.y;
    
    Renderer::getInstance().configure(renderer);
    
    // Começa do segundo elemento (índice 1), pois a Tela já foi processada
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
                int srdTotalWidth = static_cast<int>(data.width * scaleRatioX); // data.width do CSV é a largura TOTAL da cerca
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

// --- FÁBRICA ---
#include <memory>
#include "../../ActivityFactory.h"
std::unique_ptr<App> createWork01(const std::string& csvFilePath) {
    return std::make_unique<Work01>(csvFilePath);
}