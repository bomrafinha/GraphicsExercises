#ifndef DRAWING_CONTEXT_H
#define DRAWING_CONTEXT_H

#include "../primitives/Color.h"

struct DrawingContext {
    Color defaultColor;

    DrawingContext() : defaultColor(Color::White) {}
};

#endif
