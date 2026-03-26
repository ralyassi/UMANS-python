#include <gtest/gtest.h>
#include <tools/Matrix.h>
#include <tools/vector2D.h>
#include <cmath>

class MatrixTest : public ::testing::Test {
protected:
    Matrix m1{1.0f, 2.0f, 3.0f, 4.0f};
    Matrix m2{5.0f, 6.0f, 7.0f, 8.0f};
    Matrix zero;  // All zeros by default
};

// Test constructors
TEST_F(MatrixTest, DefaultConstructor) {
    Matrix m;
    EXPECT_EQ(m.a11(), 0.0f);
    EXPECT_EQ(m.a12(), 0.0f);
    EXPECT_EQ(m.a21(), 0.0f);
    EXPECT_EQ(m.a22(), 0.0f);
}

TEST_F(MatrixTest, ParameterizedConstructor) {
    EXPECT_EQ(m1.a11(), 1.0f);
    EXPECT_EQ(m1.a12(), 2.0f);
    EXPECT_EQ(m1.a21(), 3.0f);
    EXPECT_EQ(m1.a22(), 4.0f);
}

TEST_F(MatrixTest, VectorConstructor) {
    Vector2D v1{1.0f, 2.0f};
    Vector2D v2{3.0f, 4.0f};
    Matrix m{v1, v2};
    
    // v1 goes to first column, v2 goes to second column
    EXPECT_EQ(m.a11(), 1.0f);
    EXPECT_EQ(m.a21(), 2.0f);
    EXPECT_EQ(m.a12(), 3.0f);
    EXPECT_EQ(m.a22(), 4.0f);
}

// Test accessors
TEST_F(MatrixTest, GettersReturnCorrectValues) {
    EXPECT_EQ(m1.a11(), 1.0f);
    EXPECT_EQ(m1.a12(), 2.0f);
    EXPECT_EQ(m1.a21(), 3.0f);
    EXPECT_EQ(m1.a22(), 4.0f);
}

// Test operations
TEST_F(MatrixTest, GetTransposed) {
    Matrix transposed = m1.GetTransposed();
    EXPECT_EQ(transposed.a11(), m1.a11());
    EXPECT_EQ(transposed.a12(), m1.a21());
    EXPECT_EQ(transposed.a21(), m1.a12());
    EXPECT_EQ(transposed.a22(), m1.a22());
}

TEST_F(MatrixTest, Determinant) {
    // det(m1) = 1*4 - 3*2 = 4 - 6 = -2
    EXPECT_FLOAT_EQ(m1.Determinant(), -2.0f);
    
    // det(m2) = 5*8 - 7*6 = 40 - 42 = -2
    EXPECT_FLOAT_EQ(m2.Determinant(), -2.0f);
}

// Test matrix addition
TEST_F(MatrixTest, MatrixAddition) {
    Matrix result = m1 + m2;
    EXPECT_EQ(result.a11(), 6.0f);   // 1+5
    EXPECT_EQ(result.a12(), 8.0f);   // 2+6
    EXPECT_EQ(result.a21(), 10.0f);  // 3+7
    EXPECT_EQ(result.a22(), 12.0f);  // 4+8
}

TEST_F(MatrixTest, MatrixAdditionWithZero) {
    Matrix result = m1 + zero;
    EXPECT_EQ(result.a11(), m1.a11());
    EXPECT_EQ(result.a12(), m1.a12());
    EXPECT_EQ(result.a21(), m1.a21());
    EXPECT_EQ(result.a22(), m1.a22());
}

// Test matrix subtraction
TEST_F(MatrixTest, MatrixSubtraction) {
    Matrix result = m2 - m1;
    EXPECT_EQ(result.a11(), 4.0f);   // 5-1
    EXPECT_EQ(result.a12(), 4.0f);   // 6-2
    EXPECT_EQ(result.a21(), 4.0f);   // 7-3
    EXPECT_EQ(result.a22(), 4.0f);   // 8-4
}

TEST_F(MatrixTest, MatrixSubtractionSelf) {
    Matrix result = m1 - m1;
    EXPECT_EQ(result.a11(), 0.0f);
    EXPECT_EQ(result.a12(), 0.0f);
    EXPECT_EQ(result.a21(), 0.0f);
    EXPECT_EQ(result.a22(), 0.0f);
}

// Test matrix multiplication
TEST_F(MatrixTest, MatrixMultiplication) {
    // m1 = [1 2; 3 4], m2 = [5 6; 7 8]
    // m1 * m2 = [1*5+2*7  1*6+2*8; 3*5+4*7  3*6+4*8] = [19 22; 43 50]
    Matrix result = m1 * m2;
    EXPECT_EQ(result.a11(), 19.0f);
    EXPECT_EQ(result.a12(), 22.0f);
    EXPECT_EQ(result.a21(), 43.0f);
    EXPECT_EQ(result.a22(), 50.0f);
}

TEST_F(MatrixTest, MatrixMultiplicationByZero) {
    Matrix result = m1 * zero;
    EXPECT_EQ(result.a11(), 0.0f);
    EXPECT_EQ(result.a12(), 0.0f);
    EXPECT_EQ(result.a21(), 0.0f);
    EXPECT_EQ(result.a22(), 0.0f);
}

// Test scalar multiplication (scalar * matrix)
TEST_F(MatrixTest, ScalarMatrixMultiplication) {
    Matrix result = 2.0f * m1;
    EXPECT_EQ(result.a11(), 2.0f);
    EXPECT_EQ(result.a12(), 4.0f);
    EXPECT_EQ(result.a21(), 6.0f);
    EXPECT_EQ(result.a22(), 8.0f);
}

TEST_F(MatrixTest, ScalarMatrixMultiplicationZero) {
    Matrix result = 0.0f * m1;
    EXPECT_EQ(result.a11(), 0.0f);
    EXPECT_EQ(result.a12(), 0.0f);
    EXPECT_EQ(result.a21(), 0.0f);
    EXPECT_EQ(result.a22(), 0.0f);
}

// Test scalar multiplication (matrix * scalar)
TEST_F(MatrixTest, MatrixScalarMultiplication) {
    Matrix result = m1 * 3.0f;
    EXPECT_EQ(result.a11(), 3.0f);
    EXPECT_EQ(result.a12(), 6.0f);
    EXPECT_EQ(result.a21(), 9.0f);
    EXPECT_EQ(result.a22(), 12.0f);
}

// Test matrix-vector multiplication
TEST_F(MatrixTest, MatrixVectorMultiplication) {
    Vector2D v{2.0f, 3.0f};
    Vector2D result = m1 * v;
    // [1 2] [2]   [1*2 + 2*3]   [8]
    // [3 4] [3] = [3*2 + 4*3] = [18]
    EXPECT_EQ(result.x, 8.0f);
    EXPECT_EQ(result.y, 18.0f);
}

TEST_F(MatrixTest, MatrixVectorMultiplicationByZero) {
    Vector2D v{5.0f, 10.0f};
    Vector2D result = zero * v;
    EXPECT_EQ(result.x, 0.0f);
    EXPECT_EQ(result.y, 0.0f);
}

// Test outer product
TEST_F(MatrixTest, OuterProduct) {
    Vector2D v1{2.0f, 3.0f};
    Vector2D v2{4.0f, 5.0f};
    Matrix result = outerProduct(v1, v2);
    
    // Outer product: [v1.x*v2.x  v1.x*v2.y; v1.y*v2.x  v1.y*v2.y]
    EXPECT_EQ(result.a11(), 8.0f);   // 2*4
    EXPECT_EQ(result.a12(), 10.0f);  // 2*5
    EXPECT_EQ(result.a21(), 12.0f);  // 3*4
    EXPECT_EQ(result.a22(), 15.0f);  // 3*5
}

TEST_F(MatrixTest, OuterProductWithZeroVector) {
    Vector2D v1{0.0f, 0.0f};
    Vector2D v2{4.0f, 5.0f};
    Matrix result = outerProduct(v1, v2);
    
    EXPECT_EQ(result.a11(), 0.0f);
    EXPECT_EQ(result.a12(), 0.0f);
    EXPECT_EQ(result.a21(), 0.0f);
    EXPECT_EQ(result.a22(), 0.0f);
}
