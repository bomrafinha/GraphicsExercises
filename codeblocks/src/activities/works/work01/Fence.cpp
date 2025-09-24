#include "Fence.h"
#include "../../../algorithms/transformations/Transform.h"
#include "../../../algorithms/Renderer.h"

Fence::Fence(Point screenPosition, int totalFenceWidth, int postHeight, int railHeight, Color color, float rotationDegrees) {
    this->color = color;
    
    const int numPosts = 7;

    float postRatio = 0.5f; 


    float G = (float)totalFenceWidth / (numPosts * postRatio + numPosts + 1); 
    int actualGapWidth = static_cast<int>(G);
    int actualPostWidth = static_cast<int>(G * postRatio);

    if (actualPostWidth < 3 && totalFenceWidth > 0) actualPostWidth = 3;
    if (actualGapWidth < 1 && totalFenceWidth > 0) actualGapWidth = 1;

    int currentLocalX = actualGapWidth;
    
    for (int i = 0; i < numPosts; ++i) {
        Polygon post;
        post.vertices.push_back({currentLocalX, 0});
        post.vertices.push_back({currentLocalX + actualPostWidth, 0});
        post.vertices.push_back({currentLocalX + actualPostWidth, postHeight});
        post.vertices.push_back({currentLocalX, postHeight});
        parts.push_back(post);

        currentLocalX += actualPostWidth + actualGapWidth;
    }

    Polygon topRail;
    topRail.vertices.push_back({0, postHeight - railHeight});
    topRail.vertices.push_back({totalFenceWidth, postHeight - railHeight});
    topRail.vertices.push_back({totalFenceWidth, postHeight - railHeight * 2});
    topRail.vertices.push_back({0, postHeight - railHeight * 2});
    parts.push_back(topRail);

    Polygon bottomRail;
    bottomRail.vertices.push_back({0, railHeight * 2});
    bottomRail.vertices.push_back({totalFenceWidth, railHeight * 2});
    bottomRail.vertices.push_back({totalFenceWidth, railHeight});
    bottomRail.vertices.push_back({0, railHeight});
    parts.push_back(bottomRail);
    
    for (auto& part : parts) {
        Transform::rotate(part, {0,0}, rotationDegrees);
        Transform::translate(part, screenPosition.x, screenPosition.y - postHeight);
    }
}

void Fence::draw(SDL_Renderer* renderer) {
    Renderer& r = Renderer::getInstance();
    for (const auto& part : parts) {
        Point seed = {
            (part.vertices[0].x + part.vertices[1].x + part.vertices[2].x + part.vertices[3].x) / 4,
            (part.vertices[0].y + part.vertices[1].y + part.vertices[2].y + part.vertices[3].y) / 4
        };
        r.fillPolygon(part, color, seed);
        r.drawPolygon(part, Color::Black);
    }
}