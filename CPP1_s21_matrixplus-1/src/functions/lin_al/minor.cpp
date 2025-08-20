#include "../../s21_matrix_oop.h"

// using namespace s21;
using namespace std;

S21Matrix S21Matrix::Minor(int RowIdx, int ColIndx) {
  if (RowIdx > rows_ || ColIndx > cols_) {
    throw("MinorError: matrix smaller then Minor options");
  }
  if (rows_ != cols_) {
    throw("MinorError: Minor can be calculated only for square matrices");
  }
  try {
    S21Matrix MinorM(rows_ - 1, cols_ - 1);
    int del_row = 0;
    int del_col = 0;

    for (int i = 0; i < rows_ - 1; i++) {
      if (i == RowIdx) {
        del_row = 1;
      }
      for (int j = 0; j < cols_ - 1; j++) {
        if (j == ColIndx) {
          del_col = 1;
        }
        MinorM.matrix_[i][j] = matrix_[i + del_row][j + del_col];
      }
      del_col = 0;
    }
    return MinorM;
  } catch (const invalid_argument& e) {
    throw("invalid option");
  }
}