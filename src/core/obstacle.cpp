/* Crowd Simulator Engine
** Copyright(C) 2018 - Inria Rennes - Rainbow - Julien Pettre
**
** This program is free software; you can redistribute it and/or
** modify it under the terms of the GNU General Public License
** as published by the Free Software Foundation; either version 3
** of the License, or (at your option) any later version.
**
** This program is distributed in the hope that it will be useful,
** but WITHOUT ANY WARRANTY; without even the implied warranty of
** MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.See the
** GNU General Public License for more details.
**
** You should have received a copy of the GNU General Public License
** along with this program.If not, see < https://www.gnu.org/licenses/>.
**
** Authors: Axel Lopez Gandia, Javad Amirian, Florian Berton,
**	Julien Legros, Lucas Pelerin, Beatriz Cabrero Daniel, Fabien Grzeskowiak,
**	Alicia Nicás Miquel, Alexandre Bonneau, Wouter Van toll, Benjamin Niay.
**
**	Contact : crowd_group@inria.fr
*/
#include "core/obstacle.h"
#include <cassert>


std::vector<Vector2D> Obstacle::vertices() const
{
    return vertices_;
}

Vector2D Obstacle::vertex(int i)
{
    assert(i<(int)vertices_.size());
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

int Obstacle::getNumberOfVertices() const
{
    return (int)vertices_.size();
}
