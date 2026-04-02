#include <gtest/gtest.h>

#include "../cpp_matrix.h"

TEST(Mutators, SetSameSize) {
  Matrix matrix_1(2, 3);

  matrix_1.SetRows(2);
  matrix_1.SetCols(3);

  EXPECT_EQ(matrix_1.GetRows(), 2);
  EXPECT_EQ(matrix_1.GetCols(), 3);
}

TEST(Mutators, SetRowsIncrease) {
  Matrix matrix_1(2, 3);

  matrix_1(0, 0) = 1.0;
  matrix_1(0, 1) = 2.0;
  matrix_1(0, 2) = 3.0;
  matrix_1(1, 0) = 4.0;
  matrix_1(1, 1) = 5.0;
  matrix_1(1, 2) = 6.0;

  matrix_1.SetRows(3);

  EXPECT_EQ(matrix_1.GetRows(), 3);

  for (int i = 2; i < 3; ++i) {
    for (int j = 0; j < 3; ++j) {
      EXPECT_DOUBLE_EQ(matrix_1(i, j), 0.0);
    }
  }
}

TEST(Mutators, SetRowsDecrease) {
  Matrix matrix_1(3, 2);

  matrix_1(0, 0) = 6.0;
  matrix_1(0, 1) = 5.0;
  matrix_1(1, 0) = 4.0;
  matrix_1(1, 1) = 3.0;
  matrix_1(2, 0) = 2.0;
  matrix_1(2, 1) = 1.0;

  matrix_1.SetRows(2);

  EXPECT_EQ(matrix_1.GetRows(), 2);
  EXPECT_THROW(matrix_1(3, 2), std::out_of_range);
  EXPECT_THROW(matrix_1.SetRows(-1), std::out_of_range);
}

TEST(Mutators, SetColsIncrease) {
  Matrix matrix_1(3, 2);

  matrix_1(0, 0) = 1.0;
  matrix_1(0, 1) = 2.0;
  matrix_1(1, 0) = 3.0;
  matrix_1(1, 1) = 4.0;
  matrix_1(2, 0) = 5.0;
  matrix_1(2, 1) = 6.0;

  matrix_1.SetCols(3);

  EXPECT_EQ(matrix_1.GetCols(), 3);

  for (int i = 0; i < 3; ++i) {
    for (int j = 2; j < 3; ++j) {
      EXPECT_DOUBLE_EQ(matrix_1(i, j), 0.0);
    }
  }
}

TEST(Mutators, SetColsDecrease) {
  Matrix matrix_1(2, 3);

  matrix_1(0, 0) = 6.0;
  matrix_1(0, 1) = 5.0;
  matrix_1(0, 2) = 4.0;
  matrix_1(1, 0) = 3.0;
  matrix_1(1, 1) = 2.0;
  matrix_1(1, 2) = 1.0;

  matrix_1.SetCols(2);

  EXPECT_EQ(matrix_1.GetCols(), 2);
  EXPECT_THROW(matrix_1(2, 3), std::out_of_range);
  EXPECT_THROW(matrix_1.SetCols(-1), std::out_of_range);
}