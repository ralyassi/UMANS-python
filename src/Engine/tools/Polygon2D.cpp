/* UMANS: Unified Microscopic Agent Navigation Simulator
** MIT License
** Copyright (C) 2018-2020  Centre Inria de l'Université de Rennes - Rainbow - Julien Pettr�
**
** Permission is hereby granted, free of charge, to any person obtaining
** a copy of this software and associated documentation files (the
** "Software"), to deal in the Software without restriction, including
** without limitation the rights to use, copy, modify, merge, publish,
** distribute, sublicense, and/or sell copies of the Software, and to
** permit persons to whom the Software is furnished to do so, subject
** to the following conditions:
**
** The above copyright notice and this permission notice shall be
** included in all copies or substantial portions of the Software.
**
** THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND,
** EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES
** OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND
** NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE
** LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN
** ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN
** CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
**
** Contact: crowd_group@inria.fr
** Website: https://project.inria.fr/crowdscience/
** See the file AUTHORS.md for a list of all contributors.
*/

#include <tools/Polygon2D.h>

#include <array>
#include <cmath>
#include <3rd-party/earcut/earcut.hpp>

Polygon2D::Polygon2D(const std::vector<Vector2D>& vertices) 
	: vertices_(vertices)
{
	// compute the list of edges
	const size_t n = vertices.size();
	edges_.resize(n);
	for (size_t i = 0; i < vertices.size(); ++i)
		edges_[i] = { vertices[i], vertices[(i + 1) % n] };

	// compute a triangulation
	computeTriangulation();
}

#pragma region [Triangulation]

std::vector<std::vector<Vector2D>> Polygon2D::GetTriangles() const
{
	std::vector<std::vector<Vector2D>> result;
	for (size_t i = 0; i < triangleIndices.size(); i += 3)
		result.push_back({ vertices_[triangleIndices[i]], vertices_[triangleIndices[i + 1]], vertices_[triangleIndices[i + 2]] });
	return result;
}

void Polygon2D::computeTriangulation()
{
	using Point = std::array<double, 2>;

	// Fill polygon structure with actual data. Any winding order works.
	std::vector<Point> boundary;
	for (const auto& pt : vertices_)
		boundary.push_back({ pt.x, pt.y });
	std::vector<std::vector<Point>> polygon = { boundary };

	// Run tessellation
	// Returns array of indices that refer to the vertices of the input polygon.
	// Three subsequent indices form a triangle. Output triangles are clockwise.
	triangleIndices = mapbox::earcut<size_t>(polygon);
}

#pragma endregion

Vector2D Polygon2D::GetClosestPoint(const Vector2D& point) const
{
	if (edges_.empty())
		return Vector2D(0, 0);

	// Helper lambda to compute closest point on a line segment
	auto closestPointOnSegment = [](const Vector2D& p, const Vector2D& a, const Vector2D& b) -> Vector2D {
		Vector2D ab = b - a;
		float t = (p - a).dot(ab) / ab.sqrMagnitude();
		t = std::max(0.0f, std::min(1.0f, t)); // Clamp to [0, 1]
		return a + ab * t;
	};

	// Find the closest point on each edge, then return the overall closest
	Vector2D closestPoint = closestPointOnSegment(point, edges_[0].first, edges_[0].second);
	float minDistSq = (closestPoint - point).sqrMagnitude();

	for (size_t i = 1; i < edges_.size(); ++i)
	{
		Vector2D candidate = closestPointOnSegment(point, edges_[i].first, edges_[i].second);
		float distSq = (candidate - point).sqrMagnitude();
		if (distSq < minDistSq)
		{
			minDistSq = distSq;
			closestPoint = candidate;
		}
	}

	return closestPoint;
}

Vector2D Polygon2D::GetCentroid() const
{
	if (vertices_.empty())
		return Vector2D(0, 0);
	if (vertices_.size() == 1)
		return vertices_[0];

	double signedArea = 0.0;
	double centroidX = 0.0;
	double centroidY = 0.0;

	const size_t n = vertices_.size();
	for (size_t i = 0; i < n; ++i)
	{
		const Vector2D& p0 = vertices_[i];
		const Vector2D& p1 = vertices_[(i + 1) % n];
		double cross = static_cast<double>(p0.x) * static_cast<double>(p1.y) - static_cast<double>(p1.x) * static_cast<double>(p0.y);
		signedArea += cross;
		centroidX += (static_cast<double>(p0.x) + static_cast<double>(p1.x)) * cross;
		centroidY += (static_cast<double>(p0.y) + static_cast<double>(p1.y)) * cross;
	}

	signedArea *= 0.5;
	if (std::abs(signedArea) < 1e-8)
	{
		// Fallback: average of vertices for degenerate polygons
		Vector2D avg(0, 0);
		for (const auto& v : vertices_)
			avg += v;
		return avg / static_cast<float>(vertices_.size());
	}

	centroidX /= (6.0 * signedArea);
	centroidY /= (6.0 * signedArea);
	return Vector2D(static_cast<float>(centroidX), static_cast<float>(centroidY));
}

bool Polygon2D::ContainsPoint(const Vector2D& point) const
{
	// Ray-casting algorithm: cast a ray from the point to the right
	// and count how many times it intersects polygon edges
	int intersections = 0;
	
	for (const auto& edge : edges_)
	{
		const Vector2D& p1 = edge.first;
		const Vector2D& p2 = edge.second;
		
		// Check if the edge crosses the horizontal ray from point to the right
		if ((p1.y > point.y) != (p2.y > point.y))
		{
			// Compute the x-coordinate of the intersection
			float intersectX = p1.x + (point.y - p1.y) * (p2.x - p1.x) / (p2.y - p1.y);
			
			// If the intersection is to the right of the point, count it
			if (point.x < intersectX)
				intersections++;
		}
	}
	
	// Point is inside if the number of intersections is odd
	return (intersections % 2) == 1;
}