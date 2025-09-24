#ifndef SCENE_DATA_PARSER_H
#define SCENE_DATA_PARSER_H

#include "../../../dto/SceneObjectData.h"
#include <string>
#include <vector>

class SceneDataParser {
public:
    static std::vector<SceneObjectData> parseSceneFile(const std::string& filePath);

private:
    static void processLine(const std::string& line, ObjectType& currentType, SceneObjectData& currentObject, std::vector<SceneObjectData>& sceneData);
};

#endif