#include "SutherlandHodgman.h"
#include <limits>
#include <vector>

// Namespace anônimo para a função auxiliar, tornando-a local a este arquivo.
namespace {
    Point intersect(Point p1, Point p2, int edge, Point min, Point max) {
        if (p2.x == p1.x) { // Linha vertical
            if (edge == 0) return {min.x, p1.y};
            if (edge == 1) return {max.x, p1.y};
        }
        if (p2.y == p1.y) { // Linha horizontal
            if (edge == 2) return {p1.x, min.y};
            if (edge == 3) return {p1.x, max.y};
        }

        float m = static_cast<float>(p2.y - p1.y) / static_cast<float>(p2.x - p1.x);
        
        if (edge == 0) return {min.x, static_cast<int>(p1.y + m * (min.x - p1.x))}; // Left
        if (edge == 1) return {max.x, static_cast<int>(p1.y + m * (max.x - p1.x))}; // Right
        if (edge == 2) return {static_cast<int>(p1.x + (min.y - p1.y) / m), min.y}; // Bottom
        if (edge == 3) return {static_cast<int>(p1.x + (max.y - p1.y) / m), max.y}; // Top
        return {};
    }
}

Polygon SutherlandHodgman::clipPolygon(const Polygon& subjectPolygon, Point clipMin, Point clipMax) {
    Polygon outPolygon = subjectPolygon;
    
    for (int edge = 0; edge < 4; ++edge) {
        Polygon inPolygon = outPolygon;
        outPolygon.vertices.clear();
        if (inPolygon.vertices.empty()) break;

        Point S = inPolygon.vertices.back();
        for (const Point& E : inPolygon.vertices) {
            bool s_inside = (edge == 0) ? (S.x >= clipMin.x) : (edge == 1) ? (S.x <= clipMax.x) : (edge == 2) ? (S.y >= clipMin.y) : (S.y <= clipMax.y);
            bool e_inside = (edge == 0) ? (E.x >= clipMin.x) : (edge == 1) ? (E.x <= clipMax.x) : (edge == 2) ? (E.y >= clipMin.y) : (E.y <= clipMax.y);

            if (s_inside && e_inside) {
                outPolygon.vertices.push_back(E);
            } else if (s_inside && !e_inside) {
                outPolygon.vertices.push_back(intersect(S, E, edge, clipMin, clipMax));
            } else if (!s_inside && e_inside) {
                outPolygon.vertices.push_back(intersect(S, E, edge, clipMin, clipMax));
                outPolygon.vertices.push_back(E);
            }
            S = E;
        }
    }
    return outPolygon;
}