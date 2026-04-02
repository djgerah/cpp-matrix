#include <gtest/gtest.h>

#include "../cpp_matrix.h"

#define EPSILON 1e-6

TEST(Complements, Transpose) {
  Matrix matrix_1(2, 3);

  matrix_1(0, 1) = 5.0;

  Matrix transposed = matrix_1.Transpose();

  EXPECT_EQ(transposed.GetRows(), 3);
  EXPECT_EQ(transposed.GetCols(), 2);
  EXPECT_DOUBLE_EQ(transposed(1, 0), 5.0);
}

TEST(Complements, Determinant) {
  Matrix matrix_1(1, 1);
  Matrix matrix_2(2, 2);
  Matrix matrix_3(3, 3);

  matrix_1(0, 0) = 4.0;

  matrix_2(0, 0) = 1.0;
  matrix_2(0, 1) = 2.0;
  matrix_2(1, 0) = 4.0;
  matrix_2(1, 1) = 5.0;

  matrix_3(0, 0) = 1.0;
  matrix_3(0, 1) = 2.0;
  matrix_3(0, 2) = 3.0;
  matrix_3(1, 0) = 4.0;
  matrix_3(1, 1) = 5.0;
  matrix_3(1, 2) = 6.0;
  matrix_3(2, 0) = 7.0;
  matrix_3(2, 1) = 8.0;
  matrix_3(2, 2) = 9.0;

  EXPECT_DOUBLE_EQ(matrix_1.Determinant(), 4.0);
  EXPECT_DOUBLE_EQ(matrix_2.Determinant(), -3.0);
  EXPECT_DOUBLE_EQ(matrix_3.Determinant(), 0.0);
}

TEST(Complements, DeterminantEqZero) {
  Matrix matrix_1(3, 3);

  EXPECT_DOUBLE_EQ(matrix_1.Determinant(), 0);  // det = 0
  EXPECT_THROW(Matrix inversed = matrix_1.InverseMatrix(),
               std::invalid_argument);  // => throw
}

TEST(Complements, MinorTests) {
  Matrix matrix_1;

  EXPECT_EQ(matrix_1.GetRows(), 0);
  EXPECT_EQ(matrix_1.GetCols(), 0);
  EXPECT_EQ(matrix_1.GetMatrixArray(), nullptr);

  Matrix matrix_2(3, 3);
  Matrix minor(2, 2);

  EXPECT_TRUE(matrix_2.Minor(0, 0) == minor);
}

TEST(Complements, CalcComplements) {
  Matrix matrix_1(3, 3);
  Matrix expected(3, 3);

  matrix_1(0, 0) = 1;
  matrix_1(0, 1) = 2;
  matrix_1(0, 2) = 3;
  matrix_1(1, 0) = 0;
  matrix_1(1, 1) = 4;
  matrix_1(1, 2) = 2;
  matrix_1(2, 0) = 5;
  matrix_1(2, 1) = 2;
  matrix_1(2, 2) = 1;

  expected(0, 0) = 0;
  expected(0, 1) = 10;
  expected(0, 2) = -20;
  expected(1, 0) = 4;
  expected(1, 1) = -14;
  expected(1, 2) = 8;
  expected(2, 0) = -8;
  expected(2, 1) = -2;
  expected(2, 2) = 4;

  EXPECT_TRUE(matrix_1.CalcComplements().EqMatrix(expected));
}

TEST(Complements, InverseMatrix) {
  Matrix matrix_1(2, 2);

  matrix_1(0, 0) = 4;
  matrix_1(0, 1) = 7;
  matrix_1(1, 0) = 2;
  matrix_1(1, 1) = 6;

  Matrix inversed = matrix_1.InverseMatrix();

  EXPECT_NEAR(inversed(0, 0), 0.6, EPSILON);
  EXPECT_NEAR(inversed(0, 1), -0.7, EPSILON);
  EXPECT_NEAR(inversed(1, 0), -0.2, EPSILON);
  EXPECT_NEAR(inversed(1, 1), 0.4, EPSILON);
}

TEST(Complements, ExceptionTests) {
  Matrix matrix_1(2, 3);
  Matrix matrix_2;

  EXPECT_THROW(matrix_1.CalcComplements(), std::invalid_argument);
  EXPECT_THROW(matrix_1.Determinant(), std::invalid_argument);
  EXPECT_THROW(matrix_2.Determinant(), std::invalid_argument);
  EXPECT_THROW(matrix_1.InverseMatrix(), std::invalid_argument);
  EXPECT_THROW(matrix_2.InverseMatrix(), std::invalid_argument);
  EXPECT_THROW(matrix_2.Transpose(), std::invalid_argument);
}