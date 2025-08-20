#pragma once  // вместо ifndeff __S21_MATRIX_TEST_H__ и endif

#include <gtest/gtest.h>

#include "s21_matrix_oop.h"

class S21MatrixTest : public testing::Test {
 protected:
  S21Matrix *matrix_1x1;
  S21Matrix *matrix_3x2;
  S21Matrix *matrix_3x3;
  S21Matrix *matrix_5x5;

  void SetUp();
  void TearDown();
  void FillRandom(S21Matrix &matrix);
};