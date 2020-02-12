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

#ifndef LIB_POLYGON2D_H
#define LIB_POLYGON2D_H

#include <vector>
#include <tools/vector2D.h>

class Polygon2D
{
private:
	std::vector<Vector2D> vertices_;
	std::vector<LineSegment2D> edges_;

public:
	Polygon2D(const std::vector<Vector2D> & vertices) : vertices_(vertices)
	{
		// compute the list of edges
		const size_t n = vertices.size();
		edges_.resize(n);
		for (size_t i = 0; i < vertices.size(); ++i)
			edges_[i] = { vertices[i], vertices[(i + 1) % n] };
	}

	inline const std::vector<Vector2D>& GetVertices() const { return vertices_; }
	inline const std::vector<LineSegment2D>& GetEdges() const { return edges_; }

};
#endif //LIB_POLYGON2D_H
