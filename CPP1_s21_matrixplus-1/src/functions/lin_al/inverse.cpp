#include "../../s21_matrix_oop.h"

// using namespace s21;
using namespace std;

S21Matrix S21Matrix::InverseMatrix() {
  if (rows_ != cols_) {
    throw invalid_argument(
        "InverseError: Minor can be calculated only for square matrices");
  }
  double determ = Determinant();
  if (determ == 0) throw logic_error("InverseError: Matrix determinant is 0");

  S21Matrix result(rows_, cols_);
  result = CalcComplements();
  result = result.Transpose();

  return result * (1.0 / determ);
}