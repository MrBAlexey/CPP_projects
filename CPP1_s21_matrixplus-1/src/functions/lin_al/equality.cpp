#include "../../s21_matrix_oop.h"

// using namespace s21;
using namespace std;

bool S21Matrix::EqMatrix(const S21Matrix &other) const noexcept {
  if ((rows_ <= 0 || cols_ <= 0 || other.rows_ <= 0 || other.cols_ <= 0) ||
      (rows_ != other.rows_ || cols_ != other.cols_)) {
    return false;
  }
  for (int i = 0; i < rows_; i++) {
    for (int j = 0; j < cols_; j++) {
      if (abs(matrix_[i][j] - other.matrix_[i][j]) > EPSILON) {
        return false;
      }
    }
  }
  return true;
}
