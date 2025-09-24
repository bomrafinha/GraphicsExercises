#include "Matrix3x3.h"
#include <cmath>
#include <cstring> 

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

Matrix3x3::Matrix3x3() {
    memset(mat, 0, sizeof(mat));
    mat[0][0] = 1;
    mat[1][1] = 1;
    mat[2][2] = 1;
}

Matrix3x3 Matrix3x3::createTranslationMatrix(float tx, float ty) {
    Matrix3x3 result;
    result.mat[2][0] = tx;
    result.mat[2][1] = ty;
    return result;
}

Matrix3x3 Matrix3x3::createScaleMatrix(float sx, float sy) {
    Matrix3x3 result;
    result.mat[0][0] = sx;
    result.mat[1][1] = sy;
    return result;
}

Matrix3x3 Matrix3x3::createRotationMatrix(float angleDegrees) {
    Matrix3x3 result;
    float angleRad = angleDegrees * M_PI / 180.0f;
    float cosA = cos(angleRad);
    float sinA = sin(angleRad);
    result.mat[0][0] = cosA;
    result.mat[0][1] = sinA;
    result.mat[1][0] = -sinA;
    result.mat[1][1] = cosA;
    return result;
}

Matrix3x3 Matrix3x3::operator*(const Matrix3x3& other) const {
    Matrix3x3 result;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            result.mat[i][j] = mat[i][0] * other.mat[0][j] +
                               mat[i][1] * other.mat[1][j] +
                               mat[i][2] * other.mat[2][j];
        }
    }
    return result;
}

Point Matrix3x3::transformPoint(const Point& p) const {
    float resultX = p.x * mat[0][0] + p.y * mat[1][0] + 1 * mat[2][0];
    float resultY = p.x * mat[0][1] + p.y * mat[1][1] + 1 * mat[2][1];
    float w =       p.x * mat[0][2] + p.y * mat[1][2] + 1 * mat[2][2];

    if (w != 0) {
        resultX /= w;
        resultY /= w;
    }
    return Point(static_cast<int>(resultX), static_cast<int>(resultY));
}