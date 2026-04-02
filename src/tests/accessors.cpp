#include <gtest/gtest.h>

#include "../cpp_matrix.h"

TEST(Accessors, GetRows) {
  Matrix matrix_1(3, 5);

  EXPECT_EQ(matrix_1.GetRows(), 3);
}

TEST(Accessors, GetCols) {
  Matrix matrix_1(3, 5);

  EXPECT_EQ(matrix_1.GetCols(), 5);
}

TEST(Accessors, GetMatrixArray) {
  Matrix matrix_1(2, 2);

  matrix_1(0, 0) = 1.0;
  matrix_1(0, 1) = 2.0;
  matrix_1(1, 0) = 3.0;
  matrix_1(1, 1) = 4.0;

  double** sub_matrix = matrix_1.GetMatrixArray();
  sub_matrix[1][1] = 5.0;

  ASSERT_NE(sub_matrix, nullptr);
  EXPECT_DOUBLE_EQ(sub_matrix[0][0], 1.0);
  EXPECT_DOUBLE_EQ(sub_matrix[0][1], 2.0);
  EXPECT_DOUBLE_EQ(sub_matrix[1][0], 3.0);
  EXPECT_DOUBLE_EQ(sub_matrix[1][1], 5.0);
}

TEST(Accessors, GetMatrixConst) {
  const Matrix matrix_1(2, 2);

  const double* const* sub_matrix = matrix_1.GetMatrixArray();

  ASSERT_NE(sub_matrix, nullptr);
  EXPECT_DOUBLE_EQ(sub_matrix[0][0], 0.0);
  EXPECT_DOUBLE_EQ(sub_matrix[0][1], 0.0);
  EXPECT_DOUBLE_EQ(sub_matrix[1][0], 0.0);
  EXPECT_DOUBLE_EQ(sub_matrix[1][1], 0.0);
}