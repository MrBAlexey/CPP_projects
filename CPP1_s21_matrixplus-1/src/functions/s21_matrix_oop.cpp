#include "../s21_matrix_oop.h"

// using namespace s21;
using namespace std;

void S21Matrix::MemoryAllocate() {
  try {
    matrix_ = new double*[rows_];
    for (int i = 0; i < rows_; ++i) {
      // выделяем память инициализируя её нулями - круглые скобки " ... =
      // ...[...](); "
      matrix_[i] = new double[cols_]();
    }
  } catch (const bad_alloc& E) {
    throw runtime_error("Error: no memory allocated");
  }
}

void S21Matrix::RemoveMatrix() noexcept {
  if (matrix_ != nullptr) {
    for (int i = 0; i < rows_; ++i) delete[] matrix_[i];
    delete[] matrix_;
    matrix_ = nullptr;
  }
}

// constructor base
S21Matrix::S21Matrix() : rows_(0), cols_(0), matrix_(nullptr) {}

// constructor with parameters rows/rows
S21Matrix::S21Matrix(int rows, int cols)
    : rows_(rows), cols_(cols), matrix_(nullptr) {
  if (rows <= 0 || cols <= 0) {
    throw invalid_argument(
        "CreationError: Matrix sizes should be equal 1 or greater");
  }
  try {
    MemoryAllocate();
  } catch (bad_alloc& E) {
    RemoveMatrix();
  }
}

// Copy matrix elements
void S21Matrix::CopyMatrixElements(const S21Matrix& other) noexcept {
  for (int i = 0; i < rows_; ++i) {
    for (int j = 0; j < rows_; ++j) {
      matrix_[i][j] = other.matrix_[i][j];
    }
  }
}

// constructor copy matrix
S21Matrix::S21Matrix(const S21Matrix& other)
    : rows_(other.rows_), cols_(other.cols_) {
  try {
    MemoryAllocate();
  } catch (bad_alloc& e) {
    RemoveMatrix();
    throw;
  }
  CopyMatrixElements(other);
}

// constructor move matrix
S21Matrix::S21Matrix(S21Matrix&& other) noexcept
    : rows_(other.rows_), cols_(other.cols_), matrix_(other.matrix_) {
  other.matrix_ = nullptr;
  other.rows_ = 0;
  other.cols_ = 0;
}

// destructor
S21Matrix::~S21Matrix() { RemoveMatrix(); }

int S21Matrix::GetRows() const { return rows_; }
int S21Matrix::GetCols() const { return cols_; }

//установление количества столбцов
void S21Matrix::SetCols(int cols) {
  if (cols < 1) throw out_of_range("Cols of matrix should be more or eual 1");
  if (cols != cols_) {
    S21Matrix result(rows_, cols);
    for (int i = 0; i < rows_; ++i) {
      for (int j = 0; j < (cols_ < cols ? cols_ : cols); ++j) {
        result.matrix_[i][j] = matrix_[i][j];
      }
    }
    *this = std::move(result);
  }
}

//установление количества строк
void S21Matrix::SetRows(int rows) {
  if (rows < 1) throw out_of_range("Rows of matrix should be more or eual 1");
  if (rows != rows_) {
    S21Matrix result(rows, cols_);
    for (int i = 0; i < (rows_ < rows ? rows_ : rows); ++i) {
      for (int j = 0; j < cols_; ++j) {
        result.matrix_[i][j] = matrix_[i][j];
      }
    }
    *this = std::move(result);
  }
}