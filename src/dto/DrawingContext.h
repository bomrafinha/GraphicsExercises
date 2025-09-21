#ifndef DRAWING_CONTEXT_H
#define DRAWING_CONTEXT_H

#include "../primitives/Color.h"

// DTO: Contém as propriedades padrão para desenho.
// Pode ser expandido no futuro com espessura de linha, estilo, etc.
struct DrawingContext {
    Color defaultColor;

    // Construtor que define uma cor padrão inicial (Branco).
    DrawingContext() : defaultColor(Color::White) {}
};

#endif