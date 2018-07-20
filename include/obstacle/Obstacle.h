#ifndef LIB_OBSTACLE_H
#define LIB_OBSTACLE_H

#include <vector>
#include "tools/vector2D.h"

class Obstacle {
    std::vector<Vector2D> vertices_;

public:
    std::vector<Vector2D> vertices() const;
    Vector2D vertex(int i);
    int numOfVertices() const;

    void setVertices(const std::vector<Vector2D> &vertices);
    void appendVertex(const Vector2D& vertex);

};
#endif //LIB_OBSTACLE_H
