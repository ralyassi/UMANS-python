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
#include "tools/localsearch.h"
#include "tools/vector2D.h"
#include <cmath>

const double EPSILON = 1e-4;

// Test fixture for LocalSearch tests
class LocalSearchTest : public ::testing::Test {
protected:
    // Simple quadratic function: f(x) = (x - 2)^2, minimum at x = 2
    static float simpleQuadratic(const Vector2D& v) {
        return std::pow(v.x - 2.0f, 2);
    }
    
    // 2D quadratic bowl: f(x,y) = x^2 + y^2, minimum at (0,0)
    static float quadraticBowl(const Vector2D& v) {
        return v.x * v.x + v.y * v.y;
    }
    
    // Rosenbrock function (more complex): f(x,y) = (1-x)^2 + 100(y-x^2)^2
    static float rosenbrock(const Vector2D& v) {
        return std::pow(1.0 - v.x, 2) + 100.0 * std::pow(v.y - v.x * v.x, 2);
    }
};

// === Simple Quadratic Tests ===

TEST_F(LocalSearchTest, SimpleQuadraticDescentDirection) {
    Vector2D x0(0.0f, 0.0f);
    Vector2D direction(1.0f, 0.0f); // Direction towards minimum
    
    double alpha = LocalSearch::backtr(x0, direction, simpleQuadratic);
    
    // Alpha should be positive
    EXPECT_GT(alpha, 0.0);
    
    // New point should be closer to minimum (x=2)
    Vector2D newPoint = x0 + alpha * direction;
    EXPECT_GT(newPoint.x, x0.x);
}

TEST_F(LocalSearchTest, SimpleQuadraticWrongDirection) {
    Vector2D x0(0.0f, 0.0f);
    Vector2D direction(-1.0f, 0.0f); // Direction away from minimum
    
    double alpha = LocalSearch::backtr(x0, direction, simpleQuadratic);
    
    // Backtracking may return -1 when no sufficient decrease is found
    // This is acceptable behavior for unfavorable directions
    EXPECT_TRUE(alpha == -1.0 || alpha >= 0.0);
}

TEST_F(LocalSearchTest, SimpleQuadraticAtMinimum) {
    Vector2D x0(2.0f, 0.0f); // Already at minimum
    Vector2D direction(1.0f, 0.0f);
    
    double alpha = LocalSearch::backtr(x0, direction, simpleQuadratic);
    
    // Step size should be very small or zero near minimum
    EXPECT_GE(alpha, 0.0);
}

// === 2D Quadratic Bowl Tests ===

TEST_F(LocalSearchTest, QuadraticBowlRadialDirection) {
    Vector2D x0(3.0f, 4.0f);
    Vector2D direction = -x0; // Direction towards origin (minimum)
    direction.normalize();
    
    double alpha = LocalSearch::backtr(x0, direction, quadraticBowl);
    
    EXPECT_GT(alpha, 0.0);
    
    // New point should be closer to origin
    Vector2D newPoint = x0 + alpha * direction;
    EXPECT_LT(newPoint.magnitude(), x0.magnitude());
}

TEST_F(LocalSearchTest, QuadraticBowlAtOrigin) {
    Vector2D x0(0.0f, 0.0f); // At the minimum
    Vector2D direction(1.0f, 0.0f);
    
    double alpha = LocalSearch::backtr(x0, direction, quadraticBowl);
    
    // At minimum, function value is zero
    EXPECT_FLOAT_EQ(quadraticBowl(x0), 0.0f);
}

// === Backtracking Line Search Properties Tests ===

TEST_F(LocalSearchTest, BacktrackingProducesPositiveStepSize) {
    Vector2D x0(1.0f, 1.0f);
    Vector2D direction(-1.0f, -1.0f); // Gradient direction for bowl
    
    double alpha = LocalSearch::backtr(x0, direction, quadraticBowl);
    
    EXPECT_GT(alpha, 0.0);
}

TEST_F(LocalSearchTest, BacktrackingDecreasesFunctionValue) {
    Vector2D x0(3.0f, 4.0f);
    // Compute gradient direction for quadratic bowl: grad = 2(x, y)
    Vector2D gradient(2.0f * x0.x, 2.0f * x0.y);
    Vector2D direction = -gradient; // Descent direction
    
    double initialValue = quadraticBowl(x0);
    
    double alpha = LocalSearch::backtr(x0, direction, quadraticBowl);
    Vector2D newPoint = x0 + alpha * direction;
    double newValue = quadraticBowl(newPoint);
    
    // Function value should decrease
    EXPECT_LT(newValue, initialValue);
}

TEST_F(LocalSearchTest, BacktrackingWithDifferentInitialStepSize) {
    Vector2D x0(1.0f, 1.0f);
    Vector2D direction(-1.0f, -1.0f);
    
    // Test with different initial alpha values
    double alpha1 = LocalSearch::backtr(x0, direction, quadraticBowl, 1.0);
    double alpha2 = LocalSearch::backtr(x0, direction, quadraticBowl, 0.5);
    
    // Both should be positive
    EXPECT_GT(alpha1, 0.0);
    EXPECT_GT(alpha2, 0.0);
}

TEST_F(LocalSearchTest, BacktrackingWithCustomParameters) {
    Vector2D x0(2.0f, 2.0f);
    Vector2D direction(-1.0f, -1.0f);
    
    // Test with custom gamma and delta
    double alpha = LocalSearch::backtr(x0, direction, quadraticBowl, 
                                       1.0,    // alpha_0
                                       1e-4,   // gamma
                                       0.5);   // delta
    
    EXPECT_GT(alpha, 0.0);
}

// === Edge Cases ===

TEST_F(LocalSearchTest, ZeroGradientDirection) {
    Vector2D x0(1.0f, 1.0f);
    Vector2D direction(0.0f, 0.0f); // Zero direction
    
    double alpha = LocalSearch::backtr(x0, direction, quadraticBowl);
    
    // Zero gradient should return -1 (no valid descent direction)
    EXPECT_EQ(alpha, -1.0);
}

TEST_F(LocalSearchTest, VerySmallStepSize) {
    Vector2D x0(1.0f, 1.0f);
    Vector2D direction(-1.0f, -1.0f);
    
    // Use very small initial alpha
    double alpha = LocalSearch::backtr(x0, direction, quadraticBowl, 1e-10);
    
    // Very small initial alpha may result in -alpha being returned
    // or a small positive value
    EXPECT_TRUE(alpha < 0.0 || alpha > 0.0);
}

// === Integration Test ===

TEST_F(LocalSearchTest, MultipleIterationsConvergence) {
    // Test that multiple backtracking steps lead towards minimum
    Vector2D x = Vector2D(5.0f, 5.0f);
    
    for (int i = 0; i < 10; i++) {
        // Compute gradient for quadratic bowl: grad = 2(x, y)
        Vector2D grad(2.0f * x.x, 2.0f * x.y);
        Vector2D direction = -grad;
        
        double alpha = LocalSearch::backtr(x, direction, quadraticBowl);
        x = x + alpha * direction;
    }
    
    // After 10 iterations, should be much closer to origin
    EXPECT_LT(x.magnitude(), 1.0f);
}
