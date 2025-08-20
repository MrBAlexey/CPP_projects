#pragma once  // вместо ifndeff и endif

#include <cmath>
#include <iostream>
#include <stdexcept>
/*==============================Matrix_COMPARISON/Сравнение_матриц======================================*/

#define S21_SUCCESS 1  // Матрицы равны
#define S21_FAILURE 0  // Матрицы не равны или ошибка выполнения
#define EPSILON 1e-7  // Точность сравнения

// namespace s21 {

class S21Matrix {
 private:
  int rows_;
  int cols_;
  double **matrix_;

 public:
  // constructor base (default)
  S21Matrix();
  // constructor with parameters rows/cols
  S21Matrix(int rows, int cols);
  // constructor copy matrix
  S21Matrix(const S21Matrix &other);
  // constructor movement
  S21Matrix(S21Matrix &&other) noexcept;
  // destructor
  ~S21Matrix();

  void MemoryAllocate();
  void RemoveMatrix() noexcept;
  void CopyMatrixElements(const S21Matrix &other) noexcept;
  S21Matrix Minor(int row, int col);

  // getters
  int GetRows() const;
  int GetCols() const;
  // setters
  void SetRows(int rows);
  void SetCols(int cols);

  bool EqMatrix(const S21Matrix &other) const noexcept;
  void SumMatrix(const S21Matrix &other);
  void SubMatrix(const S21Matrix &other);
  void MulNumber(const double num) noexcept;
  void MulMatrix(const S21Matrix &other);
  S21Matrix Transpose() noexcept;
  S21Matrix CalcComplements();
  double Determinant();
  S21Matrix InverseMatrix();

  // operators
  double &operator()(int i, int j);
  S21Matrix &operator=(const S21Matrix &other);
  bool operator==(const S21Matrix &other) const noexcept;

  S21Matrix operator+(const S21Matrix &other);
  S21Matrix &operator+=(const S21Matrix &other);

  S21Matrix operator-(const S21Matrix &other);
  S21Matrix &operator-=(const S21Matrix &other);

  S21Matrix operator*(const S21Matrix &other);
  S21Matrix operator*(const double num);

  S21Matrix &operator*=(const S21Matrix &other);
  S21Matrix &operator*=(const double num);

  friend S21Matrix operator*(double num, S21Matrix &matrix);

  // additional for debugging
  void PrintMatrix() const noexcept;
};
// }  // namespace s21
