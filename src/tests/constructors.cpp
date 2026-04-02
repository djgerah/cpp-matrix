#include <gtest/gtest.h>

#include "../cpp_matrix.h"

TEST(Constructors, DefaultConstructor) {
  Matrix matrix_1;

  EXPECT_EQ(matrix_1.GetRows(), 0);
  EXPECT_EQ(matrix_1.GetCols(), 0);
  EXPECT_EQ(matrix_1.GetMatrixArray(), nullptr);
}

TEST(Constructors, ParamConstructor) {
  Matrix matrix_1(2, 3);

  EXPECT_EQ(matrix_1.GetRows(), 2);
  EXPECT_EQ(matrix_1.GetCols(), 3);

  EXPECT_DOUBLE_EQ(matrix_1(0, 0), 0.0);
  EXPECT_DOUBLE_EQ(matrix_1(0, 1), 0.0);
  EXPECT_DOUBLE_EQ(matrix_1(0, 2), 0.0);
  EXPECT_DOUBLE_EQ(matrix_1(1, 0), 0.0);
  EXPECT_DOUBLE_EQ(matrix_1(1, 1), 0.0);
  EXPECT_DOUBLE_EQ(matrix_1(1, 2), 0.0);
}

TEST(Constructors, CopyConstructor) {
  Matrix matrix_1(2, 2);

  matrix_1(0, 0) = 1.0;
  matrix_1(0, 1) = 2.0;
  matrix_1(1, 0) = 3.0;
  matrix_1(1, 1) = 4.0;

  Matrix matrix_2(matrix_1);

  EXPECT_TRUE(matrix_1 == matrix_2);
}

TEST(Constructors, MoveConstructor) {
  Matrix matrix_1(2, 2);

  matrix_1(0, 0) = 1.0;
  matrix_1(0, 1) = 2.0;
  matrix_1(1, 0) = 3.0;
  matrix_1(1, 1) = 4.0;

  Matrix matrix_2(matrix_1);             // copy
  Matrix matrix_3(std::move(matrix_1));  // move
  Matrix empty;                          // nullptr

  EXPECT_TRUE(matrix_1 == empty);
  EXPECT_TRUE(matrix_2 == matrix_3);
}

TEST(Constructors, OverwriteExistingData) {
  Matrix matrix_1(1, 1);
  Matrix matrix_2(2, 2);

  matrix_1(0, 0) = 5.0;

  matrix_2(0, 0) = 1.0;
  matrix_2(0, 1) = 2.0;
  matrix_2(1, 0) = 3.0;
  matrix_2(1, 1) = 4.0;

  Matrix expected(matrix_1);       // copy
  matrix_2 = std::move(matrix_1);  // move (overwrite)
  Matrix empty;                    // nullptr

  EXPECT_TRUE(matrix_1 == empty);
  EXPECT_TRUE(matrix_2 == expected);
}

TEST(Constructors, Destructor) {
  Matrix* matrix_ptr = new Matrix(1, 1);
  matrix_ptr->operator()(0, 0) = 42.0;

  Matrix matrix_2;

  Matrix matrix_3(1, 1);
  matrix_3(0, 0) = 1.0;
  matrix_3.~Matrix();

  EXPECT_NO_THROW(delete matrix_ptr);
  EXPECT_NO_THROW(matrix_2.~Matrix());
  EXPECT_EQ(matrix_3.GetRows(), 0);
  EXPECT_EQ(matrix_3.GetCols(), 0);
  EXPECT_EQ(matrix_3.GetMatrixArray(), nullptr);
}

TEST(Constructors, ConstructorException) {
  EXPECT_THROW(Matrix(-1, 2), std::invalid_argument);
  EXPECT_THROW(Matrix(2, -1), std::invalid_argument);
  EXPECT_THROW(Matrix(0, 0), std::invalid_argument);
}