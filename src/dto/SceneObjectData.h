#ifndef SCENE_OBJECT_DATA_H
#define SCENE_OBJECT_DATA_H

#include "../primitives/Point.h"
#include "../primitives/Color.h" // Inclui Color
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

    // --- NOVO MÉTODO AUXILIAR PARA CONVERTER STRINGS PARA OBJETOS COLOR ---
    // Este método é quem 'sabe' mapear os nomes para as constantes estáticas da classe Color.
    static Color convertStringToColor(const std::string& colorName);
    
    // Getters para cores específicas (exemplo)
    Color getMainColor() const { return convertStringToColor(color_main); }
    Color getWallColor() const { return convertStringToColor(color_wall); }
    // ... e assim por diante para outras cores se precisar de getters explícitos
};

#endif