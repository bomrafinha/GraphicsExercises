#include "SceneObjectData.h"
#include <map>

Color SceneObjectData::convertStringToColor(const std::string& colorName) {
    static const std::map<std::string, Color> colorMap = {
        {"Preto", Color::Black},
        {"Vermelho", Color::Red},
        {"Verde", Color::Green},
        {"Amarelo", Color::Yellow},
        {"Amarela", Color::Yellow},
        {"Azul", Color::Blue},
        {"Magenta", Color::Magenta},
        {"Ciano", Color::Cyan},
        {"Branco", Color::White},
        {"Preto brilhante", Color::BrightBlack},
        {"Vermelho brilhante", Color::BrightRed},
        {"Verde brilhante", Color::BrightGreen},
        {"Amarelo brilhante", Color::BrightYellow},
        {"Azul brilhante", Color::BrightBlue},
        {"Magenta brilhante", Color::BrightMagenta},
        {"Ciano brilhante", Color::BrightCyan},
        {"Branco brilhante", Color::BrightWhite},
        {"Marrom", Color::Brown},
        {"Lima", Color::Lime},
        {"Laranja", Color::Orange}
    };

    auto it = colorMap.find(colorName);
    if (it != colorMap.end()) {
        return it->second;
    }
    return Color::Black;
}
