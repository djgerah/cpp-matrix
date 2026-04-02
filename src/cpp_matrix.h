#pragma once

#include <cmath>
#include <stdexcept>

#define EPSILON 1e-6

class Matrix {
 public:
  Matrix();
  Matrix(int rows, int cols);
  Matrix(const Matrix& other);
  Matrix(Matrix&& other) noexcept;
  ~Matrix() noexcept;

  bool EqMatrix(const Matrix& other) const;

  void SumMatrix(const Matrix& other);
  void SubMatrix(const Matrix& other);
  void MulNumber(double num);
  void MulMatrix(const Matrix& other);

  Matrix Transpose() const;
  Matrix CalcComplements() const;
  double Determinant() const;
  Matrix Minor(int row_to_remove, int col_to_remove) const;
  Matrix InverseMatrix() const;

  Matrix operator+(const Matrix& other) const;
  Matrix operator-(const Matrix& other) const;
  Matrix operator*(const Matrix& other) const;
  Matrix operator*(double num) const;

  Matrix& operator=(const Matrix& other);
  Matrix& operator=(Matrix&& other) noexcept;

  Matrix& operator+=(const Matrix& other);
  Matrix& operator-=(const Matrix& other);
  Matrix& operator*=(const Matrix& other);
  Matrix& operator*=(double num);

  bool operator==(const Matrix& other) const;
  bool operator!=(const Matrix& other) const;

  double& operator()(int i, int j);
  const double& operator()(int i, int j) const;

  void SetRows(int rows);
  void SetCols(int cols);
  int GetRows() const;
  int GetCols() const;
  double** GetMatrixArray() const;

 private:
  void Swap(Matrix& other);
  bool IsSameSize(const Matrix& other) const;
  void CheckOrThrow(const Matrix& other) const;
  double** SetMatrixArray(int rows, int cols);
  double** CopyMatrixArray(double** copy, double** matrix, int rows, int cols);
  void NullThisObj();
  void FreeThisMatrix();
  void ProcessCalc(const Matrix& other, int sign);
  double ProcessK(int i, int j, const Matrix& other) const;
  double ProcessDet() const;

  int rows_, cols_;
  double** matrix_;
};