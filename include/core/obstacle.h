/* Crowd Simulator Engine
** Copyright (C) 2018 - Inria Rennes - Rainbow - Julien Pettre
** 
** This program is free software; you can redistribute it and/or
** modify it under the terms of the GNU General Public License
** as published by the Free Software Foundation; either version 2
** of the License, or (at your option) any later version.
** 
** This program is distributed in the hope that it will be useful,
** but WITHOUT ANY WARRANTY; without even the implied warranty of
** MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
** GNU General Public License for more details.
** 
** You should have received a copy of the GNU General Public License
** along with this program; if not, write to the Free Software
** Foundation, Inc., 51 Franklin Street, Fifth Floor, Boston, MA  02110-1301, USA.
**
**
**
** Authors: Axel Lopez Gandia, Javad Amirian, Florian Berton,
** Julien Legros, Lucas Pelerin, Beatriz Cabrero Daniel, Fabien Grzeskowiak
** 
** Contact: crowd_group@inria.fr
*/

#ifndef LIB_OBSTACLE_H
#define LIB_OBSTACLE_H

#include <vector>
#include "tools/vector2D.h"

class Obstacle {
    std::vector<Vector2D> vertices_;

public:
    std::vector<Vector2D> vertices() const;
    Vector2D vertex(int i);
    int getNumberOfVertices() const;

    void setVertices(const std::vector<Vector2D> &vertices);
    void appendVertex(const Vector2D& vertex);

};
#endif //LIB_OBSTACLE_H
