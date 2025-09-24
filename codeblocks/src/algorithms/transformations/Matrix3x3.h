#ifndef MATRIX3X3_H
#define MATRIX3X3_H

#include "../../primitives/Point.h"
#include <vector>

class Matrix3x3 {
public:
    float mat[3][3];

    Matrix3x3();

    static Matrix3x3 createTranslationMatrix(float tx, float ty);
    static Matrix3x3 createScaleMatrix(float sx, float sy);
    static Matrix3x3 createRotationMatrix(float angleDegrees);
    
    Matrix3x3 operator*(const Matrix3x3& other) const;

    Point transformPoint(const Point& p) const;
};

#endif