#include "Transform.h"
#include "Matrix3x3.h"

void Transform::translate(Polygon& polygon, int dx, int dy) {
    Matrix3x3 translationMatrix = Matrix3x3::createTranslationMatrix(dx, dy);
    for (auto& vertex : polygon.vertices) {
        vertex = translationMatrix.transformPoint(vertex);
    }
}

void Transform::scale(Polygon& polygon, Point pivot, float scaleX, float scaleY) {
    Matrix3x3 toOrigin = Matrix3x3::createTranslationMatrix(-pivot.x, -pivot.y);
    Matrix3x3 scaleMatrix = Matrix3x3::createScaleMatrix(scaleX, scaleY);
    Matrix3x3 fromOrigin = Matrix3x3::createTranslationMatrix(pivot.x, pivot.y);

    Matrix3x3 finalMatrix = toOrigin * scaleMatrix * fromOrigin;

    for (auto& vertex : polygon.vertices) {
        vertex = finalMatrix.transformPoint(vertex);
    }
}

void Transform::rotate(Polygon& polygon, Point pivot, float angleDegrees) {
    Matrix3x3 toOrigin = Matrix3x3::createTranslationMatrix(-pivot.x, -pivot.y);
    Matrix3x3 rotationMatrix = Matrix3x3::createRotationMatrix(angleDegrees);
    Matrix3x3 fromOrigin = Matrix3x3::createTranslationMatrix(pivot.x, pivot.y);

    Matrix3x3 finalMatrix = toOrigin * rotationMatrix * fromOrigin;

    for (auto& vertex : polygon.vertices) {
        vertex = finalMatrix.transformPoint(vertex);
    }
}