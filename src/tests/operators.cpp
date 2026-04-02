#include <gtest/gtest.h>

#include "../cpp_matrix.h"

TEST(Operators, AssignmentOperator) {  // =
  Matrix matrix_1(2, 2);
  Matrix matrix_2;

  matrix_1(0, 0) = 3.0;
  matrix_2 = matrix_1;

  EXPECT_TRUE(matrix_1 == matrix_2);
}

TEST(Operators, AssignmentOperatorSameObj) {  // =
  Matrix matrix_1(2, 2);

  matrix_1 = matrix_1;

  EXPECT_TRUE(matrix_1.GetRows() == 2);
  EXPECT_TRUE(matrix_1.GetCols() == 2);
  EXPECT_TRUE(matrix_1.GetMatrixArray() != nullptr);
}

TEST(Operators, MoveAssignmentOperator) {  // =
  Matrix matrix_1(2, 2);
  Matrix matrix_2;
  Matrix empty;

  matrix_1(0, 0) = 3.0;
  Matrix expected(matrix_1);
  matrix_2 = std::move(matrix_1);

  EXPECT_TRUE(matrix_2 == expected);
  EXPECT_TRUE(matrix_1 == empty);
}

TEST(Operators, EqualToOperator) {  // ==
  Matrix matrix_1(2, 2);
  Matrix empty;

  EXPECT_FALSE(matrix_1 == empty);
}

TEST(Operators, NotEqualOperator) {  // ==
  Matrix matrix_1(2, 2);
  Matrix matrix_2(2, 4);

  EXPECT_TRUE(matrix_1 != matrix_2);
}

TEST(Operators, AccessOperator) {  // ()
  Matrix matrix_1(2, 2);

  matrix_1(0, 0) = 1.0;
  matrix_1(0, 1) = 2.0;
  matrix_1(1, 0) = 3.0;
  matrix_1(1, 1) = 4.0;

  Matrix matrix_2 = matrix_1;

  EXPECT_TRUE(matrix_1 == matrix_2);
}

TEST(Operators, ConstAccessOperator) {  // const ()
  Matrix matrix_1(2, 2);

  matrix_1(0, 0) = 1.0;
  matrix_1(0, 1) = 2.0;
  matrix_1(1, 0) = 3.0;
  matrix_1(1, 1) = 4.0;

  const Matrix matrix_2 = matrix_1;

  EXPECT_DOUBLE_EQ(matrix_2(0, 0), 1.0);
  EXPECT_DOUBLE_EQ(matrix_2(0, 1), 2.0);
  EXPECT_DOUBLE_EQ(matrix_2(1, 0), 3.0);
  EXPECT_DOUBLE_EQ(matrix_2(1, 1), 4.0);
}

TEST(Operators, AdditionOperator) {  // +
  Matrix matrix_1(2, 2);
  Matrix matrix_2(2, 2);

  matrix_1(0, 0) = 1.0;
  matrix_1(0, 1) = 2.0;
  matrix_1(1, 0) = 3.0;
  matrix_1(1, 1) = 4.0;

  matrix_2(0, 0) = 4.0;
  matrix_2(0, 1) = 3.0;
  matrix_2(1, 0) = 2.0;
  matrix_2(1, 1) = 1.0;

  Matrix sum = matrix_1 + matrix_2;

  EXPECT_DOUBLE_EQ(sum(0, 0), 5.0);
  EXPECT_DOUBLE_EQ(sum(0, 1), 5.0);
  EXPECT_DOUBLE_EQ(sum(1, 0), 5.0);
  EXPECT_DOUBLE_EQ(sum(1, 1), 5.0);

  matrix_1 += matrix_2;

  EXPECT_TRUE(matrix_1 == sum);
}

TEST(Operators, SubtractOperator) {  // -
  Matrix matrix_1(2, 2);
  Matrix matrix_2(2, 2);

  matrix_1(0, 0) = 1.0;
  matrix_1(0, 1) = 2.0;
  matrix_1(1, 0) = 3.0;
  matrix_1(1, 1) = 4.0;

  matrix_2(0, 0) = 4.0;
  matrix_2(0, 1) = 3.0;
  matrix_2(1, 0) = 2.0;
  matrix_2(1, 1) = 1.0;

  Matrix sub = matrix_2 - matrix_1;

  EXPECT_DOUBLE_EQ(sub(0, 0), 3.0);
  EXPECT_DOUBLE_EQ(sub(0, 1), 1.0);
  EXPECT_DOUBLE_EQ(sub(1, 0), -1.0);
  EXPECT_DOUBLE_EQ(sub(1, 1), -3.0);

  matrix_2 -= matrix_1;

  EXPECT_TRUE(matrix_2 == sub);
}

TEST(Operators, MultiplyOperator) {  // *
  Matrix matrix_1(2, 2);
  Matrix matrix_2(2, 2);

  matrix_1(0, 0) = 2.0;
  matrix_1(0, 1) = 3.0;
  matrix_1(1, 0) = 4.0;
  matrix_1(1, 1) = 2.0;

  matrix_2(0, 0) = 3.0;
  matrix_2(0, 1) = 3.0;
  matrix_2(1, 0) = 4.0;
  matrix_2(1, 1) = 3.0;

  Matrix mul = matrix_1 * matrix_2;

  EXPECT_DOUBLE_EQ(mul(0, 0), 18.0);
  EXPECT_DOUBLE_EQ(mul(0, 1), 15.0);
  EXPECT_DOUBLE_EQ(mul(1, 0), 20.0);
  EXPECT_DOUBLE_EQ(mul(1, 1), 18.0);

  matrix_1 *= matrix_2;

  EXPECT_TRUE(matrix_1 == mul);
}

TEST(Operators, MultiplyByNumber) {  // * n
  Matrix matrix_1(2, 2);

  matrix_1(0, 0) = 2.0;
  matrix_1(0, 1) = 3.0;
  matrix_1(1, 0) = 4.0;
  matrix_1(1, 1) = 2.0;

  Matrix mul = matrix_1 * 3;

  EXPECT_DOUBLE_EQ(mul(0, 0), 6.0);
  EXPECT_DOUBLE_EQ(mul(0, 1), 9.0);
  EXPECT_DOUBLE_EQ(mul(1, 0), 12.0);
  EXPECT_DOUBLE_EQ(mul(1, 1), 6.0);

  matrix_1 *= 3;

  EXPECT_TRUE(matrix_1 == mul);
}

TEST(Operators, OperatorExceptions) {
  Matrix matrix_1(2, 2);
  Matrix matrix_2(3, 3);
  Matrix matrix_3(2, 3);
  Matrix matrix_4(4, 2);
  Matrix matrix_5(2, 2);
  Matrix empty;

  EXPECT_THROW(matrix_1 + matrix_2, std::invalid_argument);
  EXPECT_THROW(matrix_3 + matrix_4, std::invalid_argument);

  EXPECT_THROW(matrix_1 - matrix_2, std::invalid_argument);
  EXPECT_THROW(matrix_3 - matrix_4, std::invalid_argument);

  EXPECT_THROW(matrix_3 * matrix_4, std::invalid_argument);
  EXPECT_THROW(empty * 3.14, std::invalid_argument);

  EXPECT_THROW(matrix_5(-1, 0), std::out_of_range);
  EXPECT_THROW(matrix_5(0, -1), std::out_of_range);
  EXPECT_THROW(matrix_5(-1, -1), std::out_of_range);
  EXPECT_THROW(matrix_5(2, 1), std::out_of_range);
  EXPECT_THROW(matrix_5(1, 2), std::out_of_range);
}