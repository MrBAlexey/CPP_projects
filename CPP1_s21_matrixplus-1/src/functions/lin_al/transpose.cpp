#include "../../s21_matrix_oop.h"

// using namespace s21;

S21Matrix S21Matrix::Transpose() noexcept {
  S21Matrix transponi(cols_, rows_);
  for (int i = 0; i < rows_; ++i) {
    for (int j = 0; j < cols_; ++j) {
      transponi.matrix_[j][i] = matrix_[i][j];
    }
  }
  return transponi;
}