/* UMANS: Unified Microscopic Agent Navigation Simulator
** MIT License
** Copyright (C) 2018-2020  Inria Rennes Bretagne Atlantique - Rainbow - Julien Pettré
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
#include "tools/vector2D.h"
#include <cmath>

// Utility function for floating point comparison
const float EPSILON = 1e-5f;

bool nearlyEqual(float a, float b, float epsilon = EPSILON) {
    return std::abs(a - b) < epsilon;
}

// Test fixture for Vector2D tests
class Vector2DTest : public ::testing::Test {
protected:
    Vector2D zero;
    Vector2D unitX;
    Vector2D unitY;
    Vector2D v1;
    Vector2D v2;

    void SetUp() override {
        zero = Vector2D(0.0f, 0.0f);
        unitX = Vector2D(1.0f, 0.0f);
        unitY = Vector2D(0.0f, 1.0f);
        v1 = Vector2D(3.0f, 4.0f);
        v2 = Vector2D(1.0f, 2.0f);
    }
};

// === Constructor Tests ===

TEST_F(Vector2DTest, DefaultConstructor) {
    Vector2D v;
    EXPECT_FLOAT_EQ(v.x, 0.0f);
    EXPECT_FLOAT_EQ(v.y, 0.0f);
}

TEST_F(Vector2DTest, ParameterizedConstructor) {
    Vector2D v(3.5f, -2.5f);
    EXPECT_FLOAT_EQ(v.x, 3.5f);
    EXPECT_FLOAT_EQ(v.y, -2.5f);
}

// === Magnitude Tests ===

TEST_F(Vector2DTest, MagnitudeOfZeroVector) {
    EXPECT_FLOAT_EQ(zero.magnitude(), 0.0f);
}

TEST_F(Vector2DTest, MagnitudeOfUnitVectors) {
    EXPECT_FLOAT_EQ(unitX.magnitude(), 1.0f);
    EXPECT_FLOAT_EQ(unitY.magnitude(), 1.0f);
}

TEST_F(Vector2DTest, MagnitudeCalculation) {
    // 3-4-5 triangle
    EXPECT_FLOAT_EQ(v1.magnitude(), 5.0f);
}

TEST_F(Vector2DTest, SquaredMagnitude) {
    EXPECT_FLOAT_EQ(v1.sqrMagnitude(), 25.0f);
    EXPECT_FLOAT_EQ(zero.sqrMagnitude(), 0.0f);
}

// === Normalization Tests ===

TEST_F(Vector2DTest, NormalizeRegularVector) {
    Vector2D v(3.0f, 4.0f);
    v.normalize();
    EXPECT_TRUE(nearlyEqual(v.magnitude(), 1.0f));
    EXPECT_FLOAT_EQ(v.x, 0.6f);
    EXPECT_FLOAT_EQ(v.y, 0.8f);
}

TEST_F(Vector2DTest, NormalizeZeroVector) {
    Vector2D v(0.0f, 0.0f);
    v.normalize();
    EXPECT_FLOAT_EQ(v.x, 0.0f);
    EXPECT_FLOAT_EQ(v.y, 0.0f);
}

TEST_F(Vector2DTest, GetNormalized) {
    Vector2D normalized = v1.getnormalized();
    EXPECT_TRUE(nearlyEqual(normalized.magnitude(), 1.0f));
    // Original should be unchanged
    EXPECT_FLOAT_EQ(v1.magnitude(), 5.0f);
}

// === Dot Product Tests ===

TEST_F(Vector2DTest, DotProductOrthogonal) {
    EXPECT_FLOAT_EQ(unitX.dot(unitY), 0.0f);
}

TEST_F(Vector2DTest, DotProductParallel) {
    EXPECT_FLOAT_EQ(unitX.dot(unitX), 1.0f);
}

TEST_F(Vector2DTest, DotProductGeneral) {
    // (3,4) · (1,2) = 3*1 + 4*2 = 11
    EXPECT_FLOAT_EQ(v1.dot(v2), 11.0f);
}

// === Arithmetic Operator Tests ===

TEST_F(Vector2DTest, Addition) {
    Vector2D result = v1 + v2;
    EXPECT_FLOAT_EQ(result.x, 4.0f);
    EXPECT_FLOAT_EQ(result.y, 6.0f);
}

TEST_F(Vector2DTest, Subtraction) {
    Vector2D result = v1 - v2;
    EXPECT_FLOAT_EQ(result.x, 2.0f);
    EXPECT_FLOAT_EQ(result.y, 2.0f);
}

TEST_F(Vector2DTest, ScalarMultiplication) {
    Vector2D result = v1 * 2.0f;
    EXPECT_FLOAT_EQ(result.x, 6.0f);
    EXPECT_FLOAT_EQ(result.y, 8.0f);
    
    Vector2D result2 = 2.0f * v1;
    EXPECT_FLOAT_EQ(result2.x, 6.0f);
    EXPECT_FLOAT_EQ(result2.y, 8.0f);
}

TEST_F(Vector2DTest, ScalarDivision) {
    Vector2D result = v1 / 2.0f;
    EXPECT_FLOAT_EQ(result.x, 1.5f);
    EXPECT_FLOAT_EQ(result.y, 2.0f);
}

TEST_F(Vector2DTest, Negation) {
    Vector2D result = -v1;
    EXPECT_FLOAT_EQ(result.x, -3.0f);
    EXPECT_FLOAT_EQ(result.y, -4.0f);
}

TEST_F(Vector2DTest, AdditionAssignment) {
    Vector2D v(1.0f, 2.0f);
    v += Vector2D(3.0f, 4.0f);
    EXPECT_FLOAT_EQ(v.x, 4.0f);
    EXPECT_FLOAT_EQ(v.y, 6.0f);
}

TEST_F(Vector2DTest, SubtractionAssignment) {
    Vector2D v(5.0f, 7.0f);
    v -= Vector2D(2.0f, 3.0f);
    EXPECT_FLOAT_EQ(v.x, 3.0f);
    EXPECT_FLOAT_EQ(v.y, 4.0f);
}

// === Comparison Tests ===

TEST_F(Vector2DTest, Equality) {
    Vector2D v1(1.0f, 2.0f);
    Vector2D v2(1.0f, 2.0f);
    Vector2D v3(1.0f, 3.0f);
    
    EXPECT_TRUE(v1 == v2);
    EXPECT_FALSE(v1 == v3);
}

TEST_F(Vector2DTest, Inequality) {
    Vector2D v1(1.0f, 2.0f);
    Vector2D v2(1.0f, 3.0f);
    
    EXPECT_TRUE(v1 != v2);
    EXPECT_FALSE(v1 != v1);
}

TEST_F(Vector2DTest, IsZero) {
    EXPECT_TRUE(zero.isZero());
    EXPECT_FALSE(v1.isZero());
    EXPECT_FALSE(unitX.isZero());
}

// === Distance Tests ===

TEST_F(Vector2DTest, DistanceBetweenPoints) {
    Vector2D p1(0.0f, 0.0f);
    Vector2D p2(3.0f, 4.0f);
    EXPECT_FLOAT_EQ(distance(p1, p2), 5.0f);
}

TEST_F(Vector2DTest, DistanceSquared) {
    Vector2D p1(0.0f, 0.0f);
    Vector2D p2(3.0f, 4.0f);
    EXPECT_FLOAT_EQ(distanceSquared(p1, p2), 25.0f);
}

// === Rotation Tests ===

TEST_F(Vector2DTest, Rotate90DegreesCounterClockwise) {
    Vector2D rotated = rotateCounterClockwise(unitX, M_PI / 2.0f);
    EXPECT_TRUE(nearlyEqual(rotated.x, 0.0f));
    EXPECT_TRUE(nearlyEqual(rotated.y, 1.0f));
}

TEST_F(Vector2DTest, Rotate180Degrees) {
    Vector2D rotated = rotateCounterClockwise(unitX, M_PI);
    EXPECT_TRUE(nearlyEqual(rotated.x, -1.0f));
    EXPECT_TRUE(nearlyEqual(rotated.y, 0.0f));
}

TEST_F(Vector2DTest, RotateAroundPoint) {
    Vector2D point(1.0f, 0.0f);
    Vector2D pivot(0.0f, 0.0f);
    Vector2D rotated = rotateCounterClockwiseAroundPoint(point, pivot, M_PI / 2.0f);
    EXPECT_TRUE(nearlyEqual(rotated.x, 0.0f));
    EXPECT_TRUE(nearlyEqual(rotated.y, 1.0f));
}

// === Angle Tests ===

TEST_F(Vector2DTest, AngleBetweenOrthogonalVectors) {
    float result = angle(unitX, unitY);
    EXPECT_TRUE(nearlyEqual(result, M_PI / 2.0f));
}

TEST_F(Vector2DTest, AngleBetweenParallelVectors) {
    float result = angle(unitX, unitX);
    EXPECT_TRUE(nearlyEqual(result, 0.0f));
}

TEST_F(Vector2DTest, AngleBetweenOppositeVectors) {
    float result = angle(unitX, -unitX);
    EXPECT_TRUE(nearlyEqual(result, M_PI));
}

TEST_F(Vector2DTest, AngleWithZeroVector) {
    float result = angle(zero, unitX);
    EXPECT_FLOAT_EQ(result, 0.0f);
}
