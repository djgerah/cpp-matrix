#include "cpp_matrix.h"

Matrix::Matrix() : rows_(0), cols_(0), matrix_(nullptr) {}

Matrix::Matrix(int rows, int cols) : rows_(rows), cols_(cols) {
  if (rows_ < 1 || cols_ < 1) {
    throw std::invalid_argument("Incorrect Matrix Constr");
  }

  matrix_ = SetMatrixArray(rows_, cols_);
}

Matrix::Matrix(const Matrix& other) : rows_(other.rows_), cols_(other.cols_) {
  double** temp = SetMatrixArray(rows_, cols_);
  matrix_ = CopyMatrixArray(temp, other.matrix_, rows_, cols_);
}

Matrix::Matrix(Matrix&& other) noexcept
    : rows_(other.rows_),
      cols_(other.cols_),
      matrix_(/*std::move(*/ other.matrix_ /*)*/) {
  other.NullThisObj();
}

Matrix::~Matrix() noexcept { FreeThisMatrix(); }

/**
 * Освобождает память, выделенную под matrix_, и сбрасывает поля
 * rows_, cols_, matrix_ в нулевые значения
 */
void Matrix::FreeThisMatrix() {
  if (matrix_) {
    for (int i = 0; i < rows_; ++i) {
      delete[] matrix_[i];
    }

    delete[] matrix_;
  }

  NullThisObj();
}

/**
 * Обнуляет поля rows_, cols_ и указатель matrix_
 */
void Matrix::NullThisObj() {
  rows_ = 0;
  cols_ = 0;
  matrix_ = nullptr;
}

/**
 * Транспонирование матрицы А заключается в замене строк этой матрицы ее
 * столбцами с сохранением их номеров.
 *
 *           1 4   1 2 3
 * A = A^T = 2 5 = 4 5 6
 *           3 6
 */
Matrix Matrix::Transpose() const {
  if (!matrix_) {
    throw std::invalid_argument("Incorrect Matrix");
  }

  Matrix transposed(cols_, rows_);

  for (int i = 0; i < rows_; ++i) {
    for (int j = 0; j < cols_; ++j) {
      transposed.matrix_[j][i] = matrix_[i][j];
    }
  }

  return transposed;
}

/**
 * Минором M(i,j) называется определитель (n-1)-го порядка, полученный
 * вычёркиванием из матрицы A i-й строки и j-го столбца.
 *
 *     1 2 3
 * A = 0 4 2
 *     5 2 1
 *
 * Минором первого элемента первой строки будет:
 *
 * M(1,1) = 4 2
 *          2 1
 *
 * |M| = 4 - 4 = 0
 *
 * Матрица миноров будет иметь вид:
 *
 *      0 -10 -20
 * M = -4 -14  -8
 *     -8   2   4
 *
 */
Matrix Matrix::Minor(int row_to_remove, int col_to_remove) const {
  Matrix result(rows_ - 1, cols_ - 1);
  int current_row = 0;

  for (int i = 0; i < rows_; ++i) {
    if (i == row_to_remove) continue;
    int current_column = 0;

    for (int j = 0; j < cols_; ++j) {
      if (j == col_to_remove) continue;

      result.matrix_[current_row][current_column] = matrix_[i][j];
      ++current_column;
    }

    ++current_row;
  }

  return result;
}

/**
 *  Определитель (детерминант) — это число, которое ставят в соответствие
 * каждой квадратной матрице. Определитель может быть вычислен только для
 * квадратной матрицы. Определитель матрицы равен сумме произведений элементов
 * строки (столбца) на соответствующие алгебраические дополнения. Поиск
 * определителя для матрицы A по первой строке:
 *
 *   A = 4
 *
 *  |A| = 4
 *
 *       1 2
 *   A = 4 5
 *
 *  |A| = 1 × 5 - 4 × 2 = -3
 *
 *       1 2 3
 *   A = 4 5 6
 *       7 8 9
 *
 *  Миноры элементов:
 *           [0][0]    [0][1]    [0][2]:
 *
 *  |A| = 1 × 5 6 - 2 × 4 6 + 3 × 4 5
 *            8 9       7 9       7 8
 *
 *  |A| = 1 × (45 - 48) - 2 × (36 - 42) + 3 × (32 - 35) = -3 + 12 + (-9) = 0
 *
 *  |A| = 0
 *
 */
double Matrix::Determinant() const {
  if (rows_ != cols_ || !matrix_) {
    throw std::invalid_argument("Incorrect Matrix");
  }

  double det;

  if (rows_ == 1) {
    det = matrix_[0][0];
  } else if (rows_ == 2) {
    det = matrix_[0][0] * matrix_[1][1] - matrix_[0][1] * matrix_[1][0];
  } else {
    det = ProcessDet();
  }

  return det;
}

double Matrix::ProcessDet() const {
  double det = 0.0;

  for (int j = 0; j < cols_; ++j) {
    Matrix minor = Minor(0, j);
    int sign = ((j % 2 == 0) ? 1 : -1);

    det += matrix_[0][j] * minor.Determinant() * sign;
  }

  return det;
}

/**
 * Алгебраическим дополнением элемента матрицы является значение минора,
 * умноженное на -1^(i+j).
 *
 * Матрица алгебраических дополнений будет иметь вид:
 *
 *       0  10 -20
 * M  =  4 -14   8
 *      -8  -2   4
 */
Matrix Matrix::CalcComplements() const {
  if (rows_ != cols_ || !matrix_) {
    throw std::invalid_argument("Incorrect Matrix");
  }

  Matrix cofactor(rows_, cols_);

  for (int i = 0; i < rows_; ++i) {
    for (int j = 0; j < cols_; ++j) {
      Matrix minor = Minor(i, j);
      int sign = (((i + j) % 2 == 0) ? 1 : -1);

      cofactor.matrix_[i][j] = minor.Determinant() * sign;
    }
  }

  return cofactor;
}

/**
 * Матрицу A в степени -1 называют обратной к квадратной матрице А, если
 * произведение этих матриц равняется единичной матрице.
 * Обратной матрицы не существует, если определитель равен 0.
 *
 * Обратная матрица находится по формуле A^(-1) = M^T * 1/|A|
 *
 *      2  5  7
 * A =  6  3  4
 *      5 -2 -3
 *
 * |A| = -1
 *
 * Определитель |A| != 0 -> обратная матрица существует.
 *
 * Построение матрицы миноров:
 *
 *     -1 -38 -27
 * М = -1 -41 -29
 *     -1 -34 -24
 *
 * Матрица алгебраических дополнений будет равна:
 *
 *     -1  38 -27
 * М =  1 -41  29
 *     -1  34 -24
 *
 * Транспонированная матрица алгебраических дополнений будет равна:
 *
 *
 *        -1   1  -1
 * М^T =  38 -41  34
 *       -27  29 -24
 *
 * Обратная матрица будет иметь следующий вид:
 *
 *                          1  -1   1
 * A^(-1) = M^T * 1/|A| = -38  41 -34
 *                         27 -29  24
 */
Matrix Matrix::InverseMatrix() const {
  Matrix transposed = CalcComplements().Transpose();
  double det = Determinant();

  if (det != 0) {
    transposed.MulNumber(1.0 / det);
  } else {
    throw std::invalid_argument("Calculation Error");
  }

  return transposed;
}

/**
 * Две матрицы A, B совпадают |A = B|, если совпадают их размеры и
 * соответствующие элементы равны, то есть при всех i, j A(i,j) = B(i,j).
 * Проверяемая точность дробной части — максимум 6 знаков после запятой.
 */
bool Matrix::EqMatrix(const Matrix& other) const {
  if (rows_ != other.rows_ || cols_ != other.cols_) {
    return false;
  }

  for (int i = 0; i < rows_; ++i) {
    for (int j = 0; j < cols_; ++j) {
      if (std::fabs(matrix_[i][j] - other.matrix_[i][j]) > EPSILON)
        return false;
    }
  }

  return true;
}

void Matrix::ProcessCalc(const Matrix& other, int sign) {
  for (int i = 0; i < rows_; ++i) {
    for (int j = 0; j < cols_; ++j) {
      this->matrix_[i][j] += other.matrix_[i][j] * sign;
    }
  }
}

/**
 * Проверяет, совпадают ли размеры матриц. Сравнивает количество строк и
 * столбцов у двух матриц, Проверяет, что их внутренние данные инициализированы.
 */
bool Matrix::IsSameSize(const Matrix& other) const {
  return (rows_ == other.rows_ && cols_ == other.cols_);
}

/**
 * Проверяет, совпадают ли размеры текущей матрицы и другой матрицы.
 * Если размеры не совпадают или одна из матриц не инициализирована,
 * выбрасывает исключение std::invalid_argument.
 */
void Matrix::CheckOrThrow(const Matrix& other) const {
  if (!IsSameSize(other) || !matrix_ || !other.matrix_) {
    throw std::invalid_argument("Calculation Error");
  }
}

/**
 * Суммой двух матриц A = m × n и B = m × n одинаковых размеров
 * называется матрица C = m × n = A + B тех же размеров, элементы которой
 * определяются равенствами C(i,j) = A(i,j) + B(i,j).
 */
void Matrix::SumMatrix(const Matrix& other) {
  CheckOrThrow(other);
  ProcessCalc(other, 1);
}

/**
 * Разностью двух матриц A = m × n и B = m × n одинаковых размеров
 * называется матрица C = m × n = A - B тех же размеров, элементы которой
 * определяются равенствами C(i,j) = A(i,j) - B(i,j).
 */
void Matrix::SubMatrix(const Matrix& other) {
  CheckOrThrow(other);
  ProcessCalc(other, -1);
}

/**
 * Произведением матрицы A = m × n на число λ называется
 * матрица B = m × n = λ × A, элементы которой определяются
 * равенствами B = λ × A(i,j).
 *
 *                 1 2 3   2 4 6
 * B = 2 × A = 2 × 0 4 2 = 0 8 4
 *                 2 3 4   4 6 8
 */
void Matrix::MulNumber(const double num) {
  if (!this->matrix_) {
    throw std::invalid_argument("Calculation Error");
  }

  for (int i = 0; i < rows_; ++i) {
    for (int j = 0; j < cols_; ++j) {
      this->matrix_[i][j] *= num;
    }
  }
}

double Matrix::ProcessK(int i, int j, const Matrix& other) const {
  double result = 0.0;

  for (int k = 0; k < cols_; ++k) {
    result += this->matrix_[i][k] * other.matrix_[k][j];
  }

  return result;
}

/**
 * Произведением матрицы A = m × k на матрицу B = k × n называется
 * матрица C = m × n = A × B размера m × n, элементы которой определяются
 * равенством C(i,j) = A(i,1) × B(1,j) + A(i,2) × B(2,j) + … + A(i,k) × B(k,j).
 *
 *             1 4    1 -1  1    9 11 17
 * C = A × B = 2 5  × 2  3  4 = 12 13 22
 *             3 6              15 15 27
 */
void Matrix::MulMatrix(const Matrix& other) {
  if (this->cols_ != other.rows_ || !matrix_ || !other.matrix_) {
    throw std::invalid_argument("Calculation Error");
  }

  Matrix result(rows_, other.cols_);

  for (int i = 0; i < rows_; ++i) {
    for (int j = 0; j < other.cols_; ++j) {
      result.matrix_[i][j] = ProcessK(i, j, other);
    }
  }

  std::swap(*this, result);
}

/**
 * Сеттер приватного поля rows_. При увеличении размера матрица
 *дополняется нулевыми элементами, при уменьшении лишнее отбрасывается
 */
void Matrix::SetRows(int rows) {
  if (rows < 1) {
    throw std::out_of_range("Incorrect Index");
  }

  if (rows == rows_) return;

  int min = std::min(rows, rows_);
  int cols = cols_;
  double** matrix =
      CopyMatrixArray(SetMatrixArray(rows, cols_), matrix_, min, cols);

  FreeThisMatrix();

  matrix_ = matrix;
  rows_ = rows;
  cols_ = cols;
}

/**
 * Сеттер приватного поля cols_. При увеличении размера матрица
 *дополняется нулевыми элементами, при уменьшении лишнее отбрасывается
 */
void Matrix::SetCols(int cols) {
  if (cols < 1) {
    throw std::out_of_range("Incorrect Index");
  }

  if (cols == cols_) return;

  int rows = rows_;
  int min = std::min(cols, cols_);
  double** matrix =
      CopyMatrixArray(SetMatrixArray(rows_, cols), matrix_, rows, min);

  FreeThisMatrix();

  matrix_ = matrix;
  rows_ = rows;
  cols_ = cols;
}

/**
 * Выделяет память под новый двумерный массив double** размером
 * [rows][cols]. В случае ошибки освобождает все ранее выделенные строки и
 * выбрасывает исключение bad allocation
 */
double** Matrix::SetMatrixArray(int rows, int cols) {
  if (rows == 0 || cols == 0) {
    return nullptr;
  }

  double** matrix = new double*[rows];

  try {
    for (int i = 0; i < rows; ++i) {
      matrix[i] = new double[cols]{};
    }
  } catch (...) {
    for (int i = 0; i < rows; ++i) {
      delete[] matrix[i];
    }
    delete[] matrix;
    throw;
  }

  return matrix;
}

/**
 * Копирует значения из double** matrix в copy размером [rows][cols] и
 * возвращает копию
 */
double** Matrix::CopyMatrixArray(double** copy, double** matrix, int rows,
                                 int cols) {
  for (int i = 0; i < rows; ++i) {
    for (int j = 0; j < cols; ++j) {
      copy[i][j] = matrix[i][j];
    }
  }

  return copy;
}

int Matrix::GetRows() const { return rows_; }
int Matrix::GetCols() const { return cols_; }
double** Matrix::GetMatrixArray() const { return matrix_; }

/**
 * Бинарные операторы
 */
Matrix Matrix::operator+(const Matrix& other) const {
  Matrix copy(*this);
  copy.SumMatrix(other);

  return copy;
}

Matrix Matrix::operator-(const Matrix& other) const {
  Matrix copy(*this);
  copy.SubMatrix(other);

  return copy;
}

Matrix Matrix::operator*(const Matrix& other) const {
  Matrix copy(*this);
  copy.MulMatrix(other);

  return copy;
}

Matrix Matrix::operator*(double num) const {
  Matrix copy(*this);
  copy.MulNumber(num);

  return copy;
}

bool Matrix::operator==(const Matrix& other) const { return EqMatrix(other); }

bool Matrix::operator!=(const Matrix& other) const { return !EqMatrix(other); }

void Matrix::Swap(Matrix& other) {
  std::swap(this->rows_, other.rows_);
  std::swap(this->cols_, other.cols_);
  std::swap(this->matrix_, other.matrix_);
}

Matrix& Matrix::operator=(const Matrix& other) {
  if (this != &other) {
    Matrix temp(other);
    FreeThisMatrix();
    Swap(temp);
  }

  return *this;
}

Matrix& Matrix::operator=(Matrix&& other) noexcept {
  FreeThisMatrix();
  Swap(other);
  other.NullThisObj();

  return *this;
}

Matrix& Matrix::operator+=(const Matrix& other) {
  SumMatrix(other);
  return *this;
}

Matrix& Matrix::operator-=(const Matrix& other) {
  SubMatrix(other);
  return *this;
}

Matrix& Matrix::operator*=(const Matrix& other) {
  MulMatrix(other);
  return *this;
}

Matrix& Matrix::operator*=(double num) {
  MulNumber(num);
  return *this;
}

/**
 * Операторы доступа к элементам
 */
double& Matrix::operator()(int i, int j) {
  if (i < 0 || i >= rows_ || j < 0 || j >= cols_) {
    throw std::out_of_range("Incorrect Index");
  }

  return matrix_[i][j];
}

const double& Matrix::operator()(int i, int j) const {
  return const_cast<Matrix*>(this)->operator()(i, j);
}