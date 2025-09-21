#include "Transform.h"
#include "Matrix3x3.h"

void Transform::translate(Polygon& polygon, int dx, int dy) {
    Matrix3x3 translationMatrix = Matrix3x3::createTranslationMatrix(dx, dy);
    for (auto& vertex : polygon.vertices) {
        vertex = translationMatrix.transformPoint(vertex);
    }
}

void Transform::scale(Polygon& polygon, Point pivot, float scaleX, float scaleY) {
    // 1. Matriz para mover o pivô para a origem
    Matrix3x3 toOrigin = Matrix3x3::createTranslationMatrix(-pivot.x, -pivot.y);
    // 2. Matriz de escala
    Matrix3x3 scaleMatrix = Matrix3x3::createScaleMatrix(scaleX, scaleY);
    // 3. Matriz para mover o pivô de volta para a posição original
    Matrix3x3 fromOrigin = Matrix3x3::createTranslationMatrix(pivot.x, pivot.y);

    // 4. Combina as matrizes em uma só
    Matrix3x3 finalMatrix = toOrigin * scaleMatrix * fromOrigin;

    // 5. Aplica a matriz final a todos os vértices
    for (auto& vertex : polygon.vertices) {
        vertex = finalMatrix.transformPoint(vertex);
    }
}

void Transform::rotate(Polygon& polygon, Point pivot, float angleDegrees) {
    // 1. Mover para a origem
    Matrix3x3 toOrigin = Matrix3x3::createTranslationMatrix(-pivot.x, -pivot.y);
    // 2. Rotacionar
    Matrix3x3 rotationMatrix = Matrix3x3::createRotationMatrix(angleDegrees);
    // 3. Mover de volta
    Matrix3x3 fromOrigin = Matrix3x3::createTranslationMatrix(pivot.x, pivot.y);

    // 4. Combina as matrizes
    Matrix3x3 finalMatrix = toOrigin * rotationMatrix * fromOrigin;

    // 5. Aplica a matriz final
    for (auto& vertex : polygon.vertices) {
        vertex = finalMatrix.transformPoint(vertex);
    }
}