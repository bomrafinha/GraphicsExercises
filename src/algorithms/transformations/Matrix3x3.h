#ifndef MATRIX3X3_H
#define MATRIX3X3_H

#include "../../primitives/Point.h"
#include <vector>

// Representa uma matriz 3x3 para transformações 2D em coordenadas homogêneas.
//
class Matrix3x3 {
public:
    // Matriz de dados 3x3
    float mat[3][3];

    // Construtor: inicia com a matriz identidade
    Matrix3x3();

    // Funções estáticas para criar matrizes de transformação específicas
    static Matrix3x3 createTranslationMatrix(float tx, float ty);
    static Matrix3x3 createScaleMatrix(float sx, float sy);
    static Matrix3x3 createRotationMatrix(float angleDegrees);
    
    // Operador para multiplicar duas matrizes
    Matrix3x3 operator*(const Matrix3x3& other) const;

    // Aplica a transformação da matriz a um ponto
    Point transformPoint(const Point& p) const;
};

#endif