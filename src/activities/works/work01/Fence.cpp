#include "Fence.h"
#include "../../../algorithms/transformations/Transform.h"
#include "../../../algorithms/Renderer.h"

Fence::Fence(Point screenPosition, int totalFenceWidth, int postHeight, int railHeight, Color color, float rotationDegrees) {
    this->color = color;
    
    const int numPosts = 7;

    const float postWidthPercentage = 0.09f;
    const float gapPercentage = 0.05f;
    const float borderPercentage = 0.04f;

    int actualPostWidth = static_cast<int>(totalFenceWidth * postWidthPercentage);
    int actualGapWidth = static_cast<int>(totalFenceWidth * gapPercentage);
    int actualBorderWidth = static_cast<int>(totalFenceWidth * borderPercentage);

    if (actualPostWidth < 5) actualPostWidth = 5; 
    if (actualGapWidth < 2) actualGapWidth = 2;

    int currentX = actualBorderWidth;

    for (int i = 0; i < numPosts; ++i) {
        Polygon post;
        post.vertices.push_back({currentX, 0});
        post.vertices.push_back({currentX + actualPostWidth, 0});
        post.vertices.push_back({currentX + actualPostWidth, postHeight});
        post.vertices.push_back({currentX, postHeight});
        parts.push_back(post);

        currentX += actualPostWidth + actualGapWidth;
    }

    Polygon topRail;
    topRail.vertices.push_back({0, postHeight - railHeight * 2});
    topRail.vertices.push_back({totalFenceWidth, postHeight - railHeight * 2});
    topRail.vertices.push_back({totalFenceWidth, postHeight - railHeight});
    topRail.vertices.push_back({0, postHeight - railHeight});
    parts.push_back(topRail);

    Polygon bottomRail;
    bottomRail.vertices.push_back({0, railHeight});
    bottomRail.vertices.push_back({totalFenceWidth, railHeight});
    bottomRail.vertices.push_back({totalFenceWidth, railHeight * 2});
    bottomRail.vertices.push_back({0, railHeight * 2});
    parts.push_back(bottomRail);

    for (auto& part : parts) {
        Transform::rotate(part, {0,0}, rotationDegrees); 
        Transform::translate(part, screenPosition.x, screenPosition.y); 
    }
}

void Fence::draw(SDL_Renderer* renderer) {
    Renderer& r = Renderer::getInstance();
    for (const auto& part : parts) {
        Point seed = {
            (part.vertices[0].x + part.vertices[2].x) / 2,
            (part.vertices[0].y + part.vertices[2].y) / 2
        };
        r.fillPolygon(part, color, seed);
        r.drawPolygon(part, Color::Black);
    }
}
