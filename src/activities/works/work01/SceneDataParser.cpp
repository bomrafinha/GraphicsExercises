#include "SceneDataParser.h"
#include "../../../utils/CsvFileReader.h"
#include <sstream>
#include <algorithm> 
#include <iostream> 

std::string trim(const std::string& str) {
    size_t first = str.find_first_not_of(" \t\n\r");
    if (std::string::npos == first) {
        return str;
    }
    size_t last = str.find_last_not_of(" \t\n\r");
    return str.substr(first, (last - first + 1));
}

std::string toUpper(std::string str) {
    std::transform(str.begin(), str.end(), str.begin(), ::toupper);
    return str;
}

std::vector<SceneObjectData> SceneDataParser::parseSceneFile(const std::string& filePath) {
    std::vector<SceneObjectData> sceneData;
    std::vector<std::string> rawLines = CsvFileReader::readAllLines(filePath);

    ObjectType currentType = ObjectType::UNKNOWN;
    
    for (const std::string& rawLine : rawLines) {
        std::string line = trim(rawLine);
        if (line.empty()) continue;

        std::replace(line.begin(), line.end(), ':', ';');

        std::stringstream ss(line);
        std::string segment;
        std::vector<std::string> parts;
        while (std::getline(ss, segment, ';')) { 
            parts.push_back(trim(segment));
        }

        if (parts.empty()) continue;

        std::string key = toUpper(parts[0]);

        if (key == "TELA" || key == "CASA" || key == "ARVORE" || key == "CERCA" || key == "SOL") {
            SceneObjectData newObject;
            if (key == "TELA") newObject.type = ObjectType::TELA;
            else if (key == "CASA") newObject.type = ObjectType::CASA;
            else if (key == "ARVORE") newObject.type = ObjectType::ARVORE;
            else if (key == "CERCA") newObject.type = ObjectType::CERCA;
            else if (key == "SOL") newObject.type = ObjectType::SOL;
            
            currentType = newObject.type;
            sceneData.push_back(newObject); 
            continue; 
        }

        if (currentType != ObjectType::UNKNOWN && !sceneData.empty()) {
            SceneObjectData& objToFill = sceneData.back();

            if (key == "RESOLUCAO" && parts.size() >= 3) {
                objToFill.resolution.x = std::stoi(parts[1]);
                objToFill.resolution.y = std::stoi(parts[2]);
            } else if (key == "METROS" && parts.size() >= 3) {
                objToFill.meters.x = std::stof(parts[1]);
                objToFill.meters.y = std::stof(parts[2]);
            } else if (key == "COR" && parts.size() >= 2) {
                objToFill.color_main = parts[1];
            } else if (key == "LOCALIZACAO" && parts.size() >= 3) {
                objToFill.location.x = std::stof(parts[1]);
                objToFill.location.y = std::stof(parts[2]);
            } else if (key == "ALTURA" && parts.size() >= 2) {
                objToFill.height = std::stof(parts[1]);
            } else if (key == "LARGURA" && parts.size() >= 2) {
                objToFill.width = std::stof(parts[1]);
            } else if (key == "CORPAREDE" && parts.size() >= 2) {
                objToFill.color_wall = parts[1];
            } else if (key == "CORTELHADO" && parts.size() >= 2) {
                objToFill.color_roof = parts[1];
            } else if (key == "CORPORTA" && parts.size() >= 2) {
                objToFill.color_door = parts[1];
            } else if (key == "CORTRONCO" && parts.size() >= 2) {
                objToFill.color_trunk = parts[1];
            } else if (key == "CORFOLHAS" && parts.size() >= 2) {
                objToFill.color_leaves = parts[1];
            } else if (key == "INCLINACAO" && parts.size() >= 2) {
                objToFill.inclination = std::stof(parts[1]);
            }
        }
    }

    return sceneData;
}