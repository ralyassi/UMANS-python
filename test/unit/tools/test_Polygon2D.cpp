/* UMANS: Unified Microscopic Agent Navigation Simulator
** MIT License
** Copyright (C) 2018-2020  Centre Inria de l'Université de Rennes - Rainbow - Julien Pettré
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

#include <gtest/gtest.h>
#include "tools/Polygon2D.h"
#include "tools/vector2D.h"
#include "../test_helpers.h"
#include <cmath>

// Test fixture for Polygon2D tests
class Polygon2DTest : public ::testing::Test {
protected:
    // Triangle vertices
    std::vector<Vector2D> triangleVertices;
    // Square vertices
    std::vector<Vector2D> squareVertices;
    // Pentagon vertices
    std::vector<Vector2D> pentagonVertices;
    // L-shape vertices (non-convex)
    std::vector<Vector2D> lShapeVertices;

    void SetUp() override {
        // Triangle: (0,0), (1,0), (0.5,1)
        triangleVertices = {
            Vector2D(0.0f, 0.0f),
            Vector2D(1.0f, 0.0f),
            Vector2D(0.5f, 1.0f)
        };

        // Square: unit square at origin
        squareVertices = {
            Vector2D(0.0f, 0.0f),
            Vector2D(1.0f, 0.0f),
            Vector2D(1.0f, 1.0f),
            Vector2D(0.0f, 1.0f)
        };

        // Regular pentagon (approximate)
        pentagonVertices = {
            Vector2D(0.0f, 1.0f),
            Vector2D(0.951f, 0.309f),
            Vector2D(0.588f, -0.809f),
            Vector2D(-0.588f, -0.809f),
            Vector2D(-0.951f, 0.309f)
        };

        // L-shape (non-convex)
        lShapeVertices = {
            Vector2D(0.0f, 0.0f),
            Vector2D(2.0f, 0.0f),
            Vector2D(2.0f, 1.0f),
            Vector2D(1.0f, 1.0f),
            Vector2D(1.0f, 2.0f),
            Vector2D(0.0f, 2.0f)
        };
    }
};

// === Constructor Tests ===

TEST_F(Polygon2DTest, ConstructTriangle) {
    Polygon2D triangle(triangleVertices);
    
    EXPECT_EQ(triangle.GetVertices().size(), 3);
    EXPECT_EQ(triangle.GetEdges().size(), 3);
}

TEST_F(Polygon2DTest, ConstructSquare) {
    Polygon2D square(squareVertices);
    
    EXPECT_EQ(square.GetVertices().size(), 4);
    EXPECT_EQ(square.GetEdges().size(), 4);
}

TEST_F(Polygon2DTest, ConstructPentagon) {
    Polygon2D pentagon(pentagonVertices);
    
    EXPECT_EQ(pentagon.GetVertices().size(), 5);
    EXPECT_EQ(pentagon.GetEdges().size(), 5);
}

TEST_F(Polygon2DTest, ConstructLShape) {
    Polygon2D lShape(lShapeVertices);
    
    EXPECT_EQ(lShape.GetVertices().size(), 6);
    EXPECT_EQ(lShape.GetEdges().size(), 6);
}

// === Vertices Tests ===

TEST_F(Polygon2DTest, GetVerticesReturnsCorrectVertices) {
    Polygon2D triangle(triangleVertices);
    
    const auto& vertices = triangle.GetVertices();
    ASSERT_EQ(vertices.size(), 3);
    
    EXPECT_FLOAT_EQ(vertices[0].x, 0.0f);
    EXPECT_FLOAT_EQ(vertices[0].y, 0.0f);
    EXPECT_FLOAT_EQ(vertices[1].x, 1.0f);
    EXPECT_FLOAT_EQ(vertices[1].y, 0.0f);
    EXPECT_FLOAT_EQ(vertices[2].x, 0.5f);
    EXPECT_FLOAT_EQ(vertices[2].y, 1.0f);
}

TEST_F(Polygon2DTest, VerticesAreImmutable) {
    Polygon2D square(squareVertices);
    
    const auto& vertices = square.GetVertices();
    // Verify that we get a const reference (compilation test)
    // Attempting to modify would cause compilation error
    EXPECT_EQ(vertices.size(), 4);
}

// === Edges Tests ===

TEST_F(Polygon2DTest, EdgesFormClosedLoop) {
    Polygon2D square(squareVertices);
    
    const auto& edges = square.GetEdges();
    ASSERT_EQ(edges.size(), 4);
    
    // Each edge should connect consecutive vertices
    for (size_t i = 0; i < edges.size(); ++i) {
        const auto& edge = edges[i];
        const auto& v1 = squareVertices[i];
        const auto& v2 = squareVertices[(i + 1) % squareVertices.size()];
        
        EXPECT_FLOAT_EQ(edge.first.x, v1.x);
        EXPECT_FLOAT_EQ(edge.first.y, v1.y);
        EXPECT_FLOAT_EQ(edge.second.x, v2.x);
        EXPECT_FLOAT_EQ(edge.second.y, v2.y);
    }
}

TEST_F(Polygon2DTest, LastEdgeConnectsToFirstVertex) {
    Polygon2D triangle(triangleVertices);
    
    const auto& edges = triangle.GetEdges();
    const auto& lastEdge = edges[2];
    
    // Last edge should connect last vertex to first vertex
    EXPECT_FLOAT_EQ(lastEdge.first.x, triangleVertices[2].x);
    EXPECT_FLOAT_EQ(lastEdge.first.y, triangleVertices[2].y);
    EXPECT_FLOAT_EQ(lastEdge.second.x, triangleVertices[0].x);
    EXPECT_FLOAT_EQ(lastEdge.second.y, triangleVertices[0].y);
}

// === Triangulation Tests ===

TEST_F(Polygon2DTest, TriangleTriangulation) {
    Polygon2D triangle(triangleVertices);
    
    auto triangles = triangle.GetTriangles();
    
    // A triangle should produce exactly 1 triangle
    EXPECT_EQ(triangles.size(), 1);
    ASSERT_EQ(triangles[0].size(), 3);
}

TEST_F(Polygon2DTest, SquareTriangulation) {
    Polygon2D square(squareVertices);
    
    auto triangles = square.GetTriangles();
    
    // A square should be triangulated into 2 triangles
    EXPECT_EQ(triangles.size(), 2);
    
    // Each triangle should have 3 vertices
    for (const auto& tri : triangles) {
        EXPECT_EQ(tri.size(), 3);
    }
}

TEST_F(Polygon2DTest, PentagonTriangulation) {
    Polygon2D pentagon(pentagonVertices);
    
    auto triangles = pentagon.GetTriangles();
    
    // A pentagon should be triangulated into 3 triangles (n-2 for n vertices)
    EXPECT_EQ(triangles.size(), 3);
    
    for (const auto& tri : triangles) {
        EXPECT_EQ(tri.size(), 3);
    }
}

TEST_F(Polygon2DTest, LShapeTriangulation) {
    Polygon2D lShape(lShapeVertices);
    
    auto triangles = lShape.GetTriangles();
    
    // L-shape with 6 vertices should produce 4 triangles
    EXPECT_EQ(triangles.size(), 4);
    
    for (const auto& tri : triangles) {
        EXPECT_EQ(tri.size(), 3);
    }
}

TEST_F(Polygon2DTest, TriangulationUsesOriginalVertices) {
    Polygon2D triangle(triangleVertices);
    
    auto triangles = triangle.GetTriangles();
    ASSERT_EQ(triangles.size(), 1);
    
    const auto& tri = triangles[0];
    
    // All vertices in triangulation should come from original vertices
    for (const auto& vertex : tri) {
        bool found = false;
        for (const auto& origVertex : triangleVertices) {
            if (vertex.x == origVertex.x && vertex.y == origVertex.y) {
                found = true;
                break;
            }
        }
        EXPECT_TRUE(found) << "Triangle vertex not in original vertices";
    }
}

// === Triangle Area Calculation (helper for validation) ===

float triangleArea(const std::vector<Vector2D>& tri) {
    if (tri.size() != 3) return 0.0f;
    
    // Using cross product formula: Area = 0.5 * |AB × AC|
    Vector2D AB = tri[1] - tri[0];
    Vector2D AC = tri[2] - tri[0];
    
    // 2D cross product magnitude
    float cross = AB.x * AC.y - AB.y * AC.x;
    return std::abs(cross) * 0.5f;
}

TEST_F(Polygon2DTest, SquareTriangulationAreaSum) {
    Polygon2D square(squareVertices);
    
    auto triangles = square.GetTriangles();
    
    // Sum of triangle areas should equal square area (1.0)
    float totalArea = 0.0f;
    for (const auto& tri : triangles) {
        totalArea += triangleArea(tri);
    }
    
    EXPECT_TRUE(nearlyEqual(totalArea, 1.0f, 0.01f)) 
        << "Total triangulation area: " << totalArea;
}

TEST_F(Polygon2DTest, TriangleTriangulationArea) {
    Polygon2D triangle(triangleVertices);
    
    auto triangles = triangle.GetTriangles();
    ASSERT_EQ(triangles.size(), 1);
    
    // Triangle area with base=1, height=1 should be 0.5
    float area = triangleArea(triangles[0]);
    EXPECT_TRUE(nearlyEqual(area, 0.5f, 0.01f))
        << "Triangle area: " << area;
}

// === Empty and Edge Cases ===

TEST_F(Polygon2DTest, EmptyPolygon) {
    std::vector<Vector2D> empty;
    Polygon2D polygon(empty);
    
    EXPECT_EQ(polygon.GetVertices().size(), 0);
    EXPECT_EQ(polygon.GetEdges().size(), 0);
    EXPECT_EQ(polygon.GetTriangles().size(), 0);
}

TEST_F(Polygon2DTest, SingleVertex) {
    std::vector<Vector2D> single = { Vector2D(0.0f, 0.0f) };
    Polygon2D polygon(single);
    
    EXPECT_EQ(polygon.GetVertices().size(), 1);
    EXPECT_EQ(polygon.GetEdges().size(), 1);
}

TEST_F(Polygon2DTest, TwoVertices) {
    std::vector<Vector2D> twoPoints = {
        Vector2D(0.0f, 0.0f),
        Vector2D(1.0f, 0.0f)
    };
    Polygon2D polygon(twoPoints);
    
    EXPECT_EQ(polygon.GetVertices().size(), 2);
    EXPECT_EQ(polygon.GetEdges().size(), 2);
}

// === Complex Polygon Tests ===

TEST_F(Polygon2DTest, ComplexNonConvexPolygon) {
    // Star-like shape
    std::vector<Vector2D> star = {
        Vector2D(0.0f, 1.0f),
        Vector2D(0.2f, 0.2f),
        Vector2D(1.0f, 0.0f),
        Vector2D(0.2f, -0.2f),
        Vector2D(0.0f, -1.0f),
        Vector2D(-0.2f, -0.2f),
        Vector2D(-1.0f, 0.0f),
        Vector2D(-0.2f, 0.2f)
    };
    
    Polygon2D starPolygon(star);
    
    EXPECT_EQ(starPolygon.GetVertices().size(), 8);
    EXPECT_EQ(starPolygon.GetEdges().size(), 8);
    
    auto triangles = starPolygon.GetTriangles();
    // 8 vertices should give 6 triangles
    EXPECT_EQ(triangles.size(), 6);
}
