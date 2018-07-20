#include "Obstacle.h"
#include <cassert>


std::vector<Vector2D> Obstacle::vertices() const
{
    return vertices_;
}

Vector2D Obstacle::vertex(int i)
{
    assert(i<vertices_.size());
    return vertices_[i];
}

void Obstacle::setVertices(const std::vector<Vector2D> &vertices)
{
    vertices_ = vertices;
}

void Obstacle::appendVertex(const Vector2D &vertex)
{
    vertices_.push_back(vertex);
}

int Obstacle::numOfVertices() const
{
    return vertices_.size();
}
