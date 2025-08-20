#include "../../s21_matrix_oop.h"

// using namespace s21;
using namespace std;

S21Matrix S21Matrix::CalcComplements() {
  if (rows_ != cols_) {
    throw invalid_argument("CalcComplError: matrix should be square");
  } else if (rows_ < 2) {
    throw invalid_argument("CalcComplError: invalid option");
  } else {
    S21Matrix result(rows_, cols_);
    for (int i = 0; i < rows_; ++i) {
      for (int j = 0; j < cols_; ++j) {
        S21Matrix MinorM(Minor(i, j));
        result.matrix_[i][j] = MinorM.Determinant() * pow(-1, i + j);
      }
    }
    return result;
  }
}