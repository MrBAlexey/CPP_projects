#include "../../s21_matrix_oop.h"

// using namespace s21;
using namespace std;

double S21Matrix::Determinant() {
  double determ = 0.0;
  if (cols_ != rows_) {
    throw out_of_range("Error: matrix should be square");
  } else if (rows_ == 1) {
    determ = matrix_[0][0];
  } else if (rows_ == 2) {
    determ = matrix_[0][0] * matrix_[1][1] - matrix_[0][1] * matrix_[1][0];
  } else {
    for (int i = 0; i < cols_; ++i) {
      S21Matrix TempMatrix(Minor(0, i));
      // sign*[first row][element col] * matricES of minorS (матрицы миноров)
      determ += pow((-1), i) * matrix_[0][i] * TempMatrix.Determinant();
    }
  }
  return determ;
}