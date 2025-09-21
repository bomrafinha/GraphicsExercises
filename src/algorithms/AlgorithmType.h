#ifndef ALGORITHM_TYPE_H
#define ALGORITHM_TYPE_H

// Define os "sabores" de algoritmos que podemos escolher para cada tarefa.
namespace Algorithm {
    // Algoritmos para desenhar linhas
    enum class Drawing {
        BRESENHAM,
        XIAOLIN_WU
    };

    // Algoritmos para recortar linhas
    enum class Clipping {
        COHEN_SUTHERLAND,
        LIANG_BARSKY,
        MATTHES_DRAKOPOULOS
    };

    // Algoritmos para preencher polígonos
    enum class Filling {
        SCAN_FILL,
        FLOOD_FILL_STACK,
        FLOOD_FILL_QUEUE
    };
}

#endif