#ifndef COLOR_H
#define COLOR_H

#include <cstdint>
#include <string>

struct Color {
    uint8_t r, g, b, a;
    Color(uint8_t r = 0, uint8_t g = 0, uint8_t b = 0, uint8_t a = 255);

    // Cores pré-definidas (16 cores do terminal + outras)
    static const Color Black;
    static const Color White;
    static const Color Red;
    static const Color Green;
    static const Color Yellow;
    static const Color Blue;
    static const Color Magenta;
    static const Color Cyan;

    static const Color BrightBlack;
    static const Color BrightRed;
    static const Color BrightGreen;
    static const Color BrightYellow;
    static const Color BrightBlue;
    static const Color BrightMagenta;
    static const Color BrightCyan;
    static const Color BrightWhite;
    
    // Outras cores específicas do trabalho
    static const Color Brown;
    static const Color Lime;
    static const Color Orange;
};

#endif