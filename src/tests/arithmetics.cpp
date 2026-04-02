#include <gtest/gtest.h>

#include "../cpp_matrix.h"

TEST(Arithmetics, EqMatrix) {
  Matrix matrix_1(2, 2);
  Matrix matrix_2(2, 2);
  Matrix matrix_3(1, 1);
  Matrix matrix_4(1, 1);
  Matrix matrix_5(3, 2);
  Matrix matrix_6(2, 3);

  matrix_1(0, 0) = 1.0;
  matrix_1(0, 1) = 2.0;
  matrix_1(1, 0) = 3.0;
  matrix_1(1, 1) = 4.0;

  matrix_2(0, 0) = 1.0;
  matrix_2(0, 1) = 2.0;
  matrix_2(1, 0) = 3.0;
  matrix_2(1, 1) = 4.0;

  matrix_3(0, 0) = 2.5;
  matrix_4(0, 0) = 2.7;

  EXPECT_TRUE(matrix_1 == matrix_2);
  EXPECT_FALSE(matrix_3 == matrix_4);
  EXPECT_FALSE(matrix_5 == matrix_1);
  EXPECT_FALSE(matrix_6 == matrix_2);
}

TEST(Arithmetics, SumMatrix) {
  Matrix matrix_1(2, 2);
  Matrix matrix_2(2, 2);

  matrix_1(0, 0) = 1.0;
  matrix_1(0, 1) = 2.0;
  matrix_1(1, 0) = 3.0;
  matrix_1(1, 1) = 4.0;

  matrix_2(0, 0) = 5.0;
  matrix_2(0, 1) = 6.0;
  matrix_2(1, 0) = 7.0;
  matrix_2(1, 1) = 8.0;

  matrix_1.SumMatrix(matrix_2);

  EXPECT_DOUBLE_EQ(matrix_1(0, 0), 6.0);
  EXPECT_DOUBLE_EQ(matrix_1(0, 1), 8.0);
  EXPECT_DOUBLE_EQ(matrix_1(1, 0), 10.0);
  EXPECT_DOUBLE_EQ(matrix_1(1, 1), 12.0);
}

TEST(Arithmetics, SubMatrix) {
  Matrix matrix_1(2, 2);
  Matrix matrix_2(2, 2);

  matrix_1(0, 0) = 1.0;
  matrix_1(0, 1) = 2.0;
  matrix_1(1, 0) = 3.0;
  matrix_1(1, 1) = 4.0;

  matrix_2(0, 0) = 5.0;
  matrix_2(0, 1) = 6.0;
  matrix_2(1, 0) = 7.0;
  matrix_2(1, 1) = 8.0;

  matrix_2.SubMatrix(matrix_1);

  EXPECT_DOUBLE_EQ(matrix_2(0, 0), 4.0);
  EXPECT_DOUBLE_EQ(matrix_2(0, 1), 4.0);
  EXPECT_DOUBLE_EQ(matrix_2(1, 0), 4.0);
  EXPECT_DOUBLE_EQ(matrix_2(1, 1), 4.0);
}

TEST(Arithmetics, MulNumber) {
  Matrix matrix_1(1, 1);
  matrix_1(0, 0) = 2.0;

  matrix_1.MulNumber(3.0);

  EXPECT_DOUBLE_EQ(matrix_1(0, 0), 6.0);
}

TEST(Arithmetics, MulMatrix) {
  Matrix matrix_1(2, 2);
  Matrix matrix_2(2, 2);

  matrix_1(0, 0) = 1;
  matrix_1(0, 1) = 2;
  matrix_1(1, 0) = 3;
  matrix_1(1, 1) = 4;

  matrix_2(0, 0) = 2;
  matrix_2(0, 1) = 0;
  matrix_2(1, 0) = 1;
  matrix_2(1, 1) = 2;

  matrix_1.MulMatrix(matrix_2);

  EXPECT_DOUBLE_EQ(matrix_1(0, 0), 4);
  EXPECT_DOUBLE_EQ(matrix_1(0, 1), 4);
  EXPECT_DOUBLE_EQ(matrix_1(1, 0), 10);
  EXPECT_DOUBLE_EQ(matrix_1(1, 1), 8);
}

TEST(Arithmetics, ArithmeticException) {
  Matrix matrix_1(2, 2);
  Matrix matrix_2(3, 3);
  Matrix matrix_3;
  Matrix matrix_4;
  Matrix matrix_5(3, 2);
  Matrix matrix_6(2, 3);

  EXPECT_THROW(matrix_1.SumMatrix(matrix_2), std::invalid_argument);
  EXPECT_THROW(matrix_2.SumMatrix(matrix_3), std::invalid_argument);
  EXPECT_THROW(matrix_3.SumMatrix(matrix_2), std::invalid_argument);
  EXPECT_THROW(matrix_3.SumMatrix(matrix_4), std::invalid_argument);
  EXPECT_THROW(matrix_2.SumMatrix(matrix_5), std::invalid_argument);
  EXPECT_THROW(matrix_1.SumMatrix(matrix_6), std::invalid_argument);

  EXPECT_THROW(matrix_1.SubMatrix(matrix_2), std::invalid_argument);
  EXPECT_THROW(matrix_2.SubMatrix(matrix_3), std::invalid_argument);
  EXPECT_THROW(matrix_3.SubMatrix(matrix_2), std::invalid_argument);
  EXPECT_THROW(matrix_3.SubMatrix(matrix_4), std::invalid_argument);
  EXPECT_THROW(matrix_1.SubMatrix(matrix_6), std::invalid_argument);

  EXPECT_THROW(matrix_1.MulMatrix(matrix_2), std::invalid_argument);
  EXPECT_THROW(matrix_2.MulMatrix(matrix_3), std::invalid_argument);
  EXPECT_THROW(matrix_3.MulMatrix(matrix_4), std::invalid_argument);

  EXPECT_THROW(matrix_3.MulNumber(1), std::invalid_argument);
}