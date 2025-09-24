#ifndef SCENE_OBJECT_DATA_H
#define SCENE_OBJECT_DATA_H

#include "../primitives/Point.h"
#include "../primitives/Color.h"
#include <string>
#include <vector>

enum class ObjectType { TELA, CASA, ARVORE, CERCA, SOL, UNKNOWN };

struct SceneObjectData {
    ObjectType type;
    
    Point location = {0, 0};
    float height = 0;
    float width = 0;
    float inclination = 0;

    std::string color_main;
    std::string color_wall;
    std::string color_roof;
    std::string color_door;
    std::string color_trunk;
    std::string color_leaves;

    Point resolution = {0, 0};
    Point meters = {0, 0};

    static Color convertStringToColor(const std::string& colorName);
    
    Color getMainColor() const { return convertStringToColor(color_main); }
    Color getWallColor() const { return convertStringToColor(color_wall); }
};

#endif