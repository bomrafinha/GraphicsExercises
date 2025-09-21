#ifndef LINE_DATA_H
#define LINE_DATA_H

// DTO: Contêiner para os dados de coordenadas de uma linha,
// agora com 4 parâmetros inteiros diretos.
struct LineData {
    int x1, y1, x2, y2;

    // Construtor para facilitar a inicialização.
    LineData(int x1 = 0, int y1 = 0, int x2 = 0, int y2 = 0)
        : x1(x1), y1(y1), x2(x2), y2(y2) {}
};

#endif