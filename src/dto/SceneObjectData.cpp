#include "SceneObjectData.h"
#include <map>
#include <string>
#include <sstream>
#include <algorithm>

// --- Nova Função Auxiliar para converter HEX para RGBA ---
// Colocada em um namespace anônimo para ser local a este arquivo.
namespace {
    Color hexToRGBA(const std::string& hex) {
        std::string hexCode = (hex[0] == '#') ? hex.substr(1) : hex;
        if (hexCode.length() != 6) {
            return Color::Black; // Retorna preto se o formato for inválido
        }
        
        unsigned int r, g, b;
        std::stringstream ss;

        ss << std::hex << hexCode.substr(0, 2);
        ss >> r;
        ss.clear();

        ss << std::hex << hexCode.substr(2, 2);
        ss >> g;
        ss.clear();

        ss << std::hex << hexCode.substr(4, 2);
        ss >> b;

        return Color(static_cast<uint8_t>(r), static_cast<uint8_t>(g), static_cast<uint8_t>(b));
    }
}


// Implementação do método estático de conversão de cor
Color SceneObjectData::convertStringToColor(const std::string& colorName) {
    // Mapa de cores agora expandido para incluir as cores HTML
    static const std::map<std::string, Color> colorMap = {
        // Cores do Terminal + Customizadas
        {"Preto", Color::Black}, {"Vermelho", Color::Red}, {"Verde", Color::Green},
        {"Amarelo", Color::Yellow}, {"Amarela", Color::Yellow}, {"Azul", Color::Blue},
        {"Magenta", Color::Magenta}, {"Ciano", Color::Cyan}, {"Branco", Color::White},
        {"Preto brilhante", Color::BrightBlack}, {"Vermelho brilhante", Color::BrightRed},
        {"Verde brilhante", Color::BrightGreen}, {"Amarelo brilhante", Color::BrightYellow},
        {"Azul brilhante", Color::BrightBlue}, {"Magenta brilhante", Color::BrightMagenta},
        {"Ciano brilhante", Color::BrightCyan}, {"Branco brilhante", Color::BrightWhite},
        {"Marrom", Color::Brown}, {"Lima", Color::Lime}, {"Laranja", Color::Orange},

        // Novas Cores HTML
        {"aliceblue", hexToRGBA("#F0F8FF")}, {"antiquewhite", hexToRGBA("#FAEBD7")},
        {"aqua", hexToRGBA("#00FFFF")}, {"aquamarine", hexToRGBA("#7FFFD4")},
        {"azure", hexToRGBA("#F0FFFF")}, {"beige", hexToRGBA("#F5F5DC")},
        {"bisque", hexToRGBA("#FFE4C4")}, {"black", hexToRGBA("#000000")},
        {"blanchedalmond", hexToRGBA("#FFEBCD")}, {"blue", hexToRGBA("#0000FF")},
        {"blueviolet", hexToRGBA("#8A2BE2")}, {"brown", hexToRGBA("#A52A2A")},
        {"burlywood", hexToRGBA("#DEB887")}, {"cadetblue", hexToRGBA("#5F9EA0")},
        {"chartreuse", hexToRGBA("#7FFF00")}, {"chocolate", hexToRGBA("#D2691E")},
        {"coral", hexToRGBA("#FF7F50")}, {"cornflowerblue", hexToRGBA("#6495ED")},
        {"cornsilk", hexToRGBA("#FFF8DC")}, {"crimson", hexToRGBA("#DC143C")},
        {"cyan", hexToRGBA("#00FFFF")}, {"darkblue", hexToRGBA("#00008B")},
        {"darkcyan", hexToRGBA("#008B8B")}, {"darkgoldenrod", hexToRGBA("#B8860B")},
        {"darkgray", hexToRGBA("#A9A9A9")}, {"darkgreen", hexToRGBA("#006400")},
        {"darkkhaki", hexToRGBA("#BDB76B")}, {"darkmagenta", hexToRGBA("#8B008B")},
        {"darkolivegreen", hexToRGBA("#556B2F")}, {"darkorange", hexToRGBA("#FF8C00")},
        {"darkorchid", hexToRGBA("#9932CC")}, {"darkred", hexToRGBA("#8B0000")},
        {"darksalmon", hexToRGBA("#E9967A")}, {"darkseagreen", hexToRGBA("#8FBC8F")},
        {"darkslateblue", hexToRGBA("#483D8B")}, {"darkslategray", hexToRGBA("#2F4F4F")},
        {"darkturquoise", hexToRGBA("#00CED1")}, {"darkviolet", hexToRGBA("#9400D3")},
        {"deeppink", hexToRGBA("#FF1493")}, {"deepskyblue", hexToRGBA("#00BFFF")},
        {"dimgray", hexToRGBA("#696969")}, {"dodgerblue", hexToRGBA("#1E90FF")},
        {"firebrick", hexToRGBA("#B22222")}, {"floralwhite", hexToRGBA("#FFFAF0")},
        {"forestgreen", hexToRGBA("#228B22")}, {"fuchsia", hexToRGBA("#FF00FF")},
        {"gainsboro", hexToRGBA("#DCDCDC")}, {"ghostwhite", hexToRGBA("#F8F8FF")},
        {"gold", hexToRGBA("#FFD700")}, {"goldenrod", hexToRGBA("#DAA520")},
        {"gray", hexToRGBA("#808080")}, {"green", hexToRGBA("#008000")},
        {"greenyellow", hexToRGBA("#ADFF2F")}, {"honeydew", hexToRGBA("#F0FFF0")},
        {"hotpink", hexToRGBA("#FF69B4")}, {"indianred", hexToRGBA("#CD5C5C")},
        {"indigo", hexToRGBA("#4B0082")}, {"ivory", hexToRGBA("#FFFFF0")},
        {"khaki", hexToRGBA("#F0E68C")}, {"lavender", hexToRGBA("#E6E6FA")},
        {"lavenderblush", hexToRGBA("#FFF0F5")}, {"lawngreen", hexToRGBA("#7CFC00")},
        {"lemonchiffon", hexToRGBA("#FFFACD")}, {"lightblue", hexToRGBA("#ADD8E6")},
        {"lightcoral", hexToRGBA("#F08080")}, {"lightcyan", hexToRGBA("#E0FFFF")},
        {"lightgoldenrodyellow", hexToRGBA("#FAFAD2")}, {"lightgray", hexToRGBA("#D3D3D3")},
        {"lightgreen", hexToRGBA("#90EE90")}, {"lightpink", hexToRGBA("#FFB6C1")},
        {"lightsalmon", hexToRGBA("#FFA07A")}, {"lightseagreen", hexToRGBA("#20B2AA")},
        {"lightskyblue", hexToRGBA("#87CEFA")}, {"lightslategray", hexToRGBA("#778899")},
        {"lightsteelblue", hexToRGBA("#B0C4DE")}, {"lightyellow", hexToRGBA("#FFFFE0")},
        {"lime", hexToRGBA("#00FF00")}, {"limegreen", hexToRGBA("#32CD32")},
        {"linen", hexToRGBA("#FAF0E6")}, {"magenta", hexToRGBA("#FF00FF")},
        {"maroon", hexToRGBA("#800000")}, {"mediumaquamarine", hexToRGBA("#66CDAA")},
        {"mediumblue", hexToRGBA("#0000CD")}, {"mediumorchid", hexToRGBA("#BA55D3")},
        {"mediumpurple", hexToRGBA("#9370DB")}, {"mediumseagreen", hexToRGBA("#3CB371")},
        {"mediumslateblue", hexToRGBA("#7B68EE")}, {"mediumspringgreen", hexToRGBA("#00FA9A")},
        {"mediumturquoise", hexToRGBA("#48D1CC")}, {"mediumvioletred", hexToRGBA("#C71585")},
        {"midnightblue", hexToRGBA("#191970")}, {"mintcream", hexToRGBA("#F5FFFA")},
        {"mistyrose", hexToRGBA("#FFE4E1")}, {"moccasin", hexToRGBA("#FFE4B5")},
        {"navajowhite", hexToRGBA("#FFDEAD")}, {"navy", hexToRGBA("#000080")},
        {"oldlace", hexToRGBA("#FDF5E6")}, {"olive", hexToRGBA("#808000")},
        {"olivedrab", hexToRGBA("#6B8E23")}, {"orange", hexToRGBA("#FFA500")},
        {"orangered", hexToRGBA("#FF4500")}, {"orchid", hexToRGBA("#DA70D6")},
        {"palegoldenrod", hexToRGBA("#EEE8AA")}, {"palegreen", hexToRGBA("#98FB98")},
        {"paleturquoise", hexToRGBA("#AFEEEE")}, {"palevioletred", hexToRGBA("#DB7093")},
        {"papayawhip", hexToRGBA("#FFEFD5")}, {"peachpuff", hexToRGBA("#FFDAB9")},
        {"peru", hexToRGBA("#CD853F")}, {"pink", hexToRGBA("#FFC0CB")},
        {"plum", hexToRGBA("#DDA0DD")}, {"powderblue", hexToRGBA("#B0E0E6")},
        {"purple", hexToRGBA("#800080")}, {"rebeccapurple", hexToRGBA("#663399")},
        {"red", hexToRGBA("#FF0000")}, {"rosybrown", hexToRGBA("#BC8F8F")},
        {"royalblue", hexToRGBA("#4169E1")}, {"saddlebrown", hexToRGBA("#8B4513")},
        {"salmon", hexToRGBA("#FA8072")}, {"sandybrown", hexToRGBA("#F4A460")},
        {"seagreen", hexToRGBA("#2E8B57")}, {"seashell", hexToRGBA("#FFF5EE")},
        {"sienna", hexToRGBA("#A0522D")}, {"silver", hexToRGBA("#C0C0C0")},
        {"skyblue", hexToRGBA("#87CEEB")}, {"slateblue", hexToRGBA("#6A5ACD")},
        {"slategray", hexToRGBA("#708090")}, {"snow", hexToRGBA("#FFFAFA")},
        {"springgreen", hexToRGBA("#00FF7F")}, {"steelblue", hexToRGBA("#4682B4")},
        {"tan", hexToRGBA("#D2B48C")}, {"teal", hexToRGBA("#008080")},
        {"thistle", hexToRGBA("#D8BFD8")}, {"tomato", hexToRGBA("#FF6347")},
        {"turquoise", hexToRGBA("#40E0D0")}, {"violet", hexToRGBA("#EE82EE")},
        {"wheat", hexToRGBA("#F5DEB3")}, {"white", hexToRGBA("#FFFFFF")},
        {"whitesmoke", hexToRGBA("#F5F5F5")}, {"yellow", hexToRGBA("#FFFF00")},
        {"yellowgreen", hexToRGBA("#9ACD32")}
    };

    // Converte o nome da cor para minúsculas para a busca
    std::string lowerColorName = colorName;
    std::transform(lowerColorName.begin(), lowerColorName.end(), lowerColorName.begin(),
                   [](unsigned char c){ return std::tolower(c); });

    auto it = colorMap.find(lowerColorName);
    if (it != colorMap.end()) {
        return it->second; // Retorna a cor encontrada
    }
    
    return Color::Black; // Retorna uma cor padrão (preto) se não encontrar
}