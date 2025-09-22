#ifndef SCENE_DATA_PARSER_H
#define SCENE_DATA_PARSER_H

#include "../../../dto/SceneObjectData.h"
#include <string>
#include <vector>

// Classe responsável por ler e interpretar as linhas de um CSV,
// convertendo-as em uma lista de objetos SceneObjectData.
class SceneDataParser {
public:
    // Constrói e preenche a lista de SceneObjectData a partir de um arquivo CSV.
    static std::vector<SceneObjectData> parseSceneFile(const std::string& filePath);

private:
    // Método auxiliar para processar uma linha individual do CSV
    static void processLine(const std::string& line, ObjectType& currentType, SceneObjectData& currentObject, std::vector<SceneObjectData>& sceneData);
};

#endif