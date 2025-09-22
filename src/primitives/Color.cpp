#include "Color.h"

Color::Color(uint8_t r, uint8_t g, uint8_t b, uint8_t a)
    : r(r), g(g), b(b), a(a) {}

// Definição das 8 cores básicas
const Color Color::Black(0, 0, 0);
const Color Color::White(255, 255, 255);
const Color Color::Red(255, 0, 0);
const Color Color::Green(0, 255, 0);
const Color Color::Yellow(255, 255, 0);
const Color Color::Blue(0, 0, 255);
const Color Color::Magenta(255, 0, 255);
const Color Color::Cyan(0, 255, 255);

// Definição das 8 cores "brilhantes" (ajuste os valores RGB se tiver uma especificação exata)
const Color Color::BrightBlack(100, 100, 100);    // Um cinza escuro
const Color Color::BrightRed(255, 100, 100);      // Um vermelho mais claro
const Color Color::BrightGreen(100, 255, 100);    // Um verde mais claro
const Color Color::BrightYellow(255, 255, 150);   // Um amarelo mais claro
const Color Color::BrightBlue(100, 100, 255);     // Um azul mais claro
const Color Color::BrightMagenta(255, 100, 255);  // Um magenta mais claro
const Color Color::BrightCyan(100, 255, 255);     // Um ciano mais claro
const Color Color::BrightWhite(255, 255, 255);    // Branco brilhante é o mesmo que branco

// Outras cores específicas do trabalho
const Color Color::Brown(139, 69, 19);
const Color Color::Lime(50, 205, 50);
const Color Color::Orange(255, 165, 0);