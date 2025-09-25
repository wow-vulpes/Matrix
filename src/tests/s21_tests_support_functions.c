#include "s21_tests_runner.h"

// 7 знаков после запятой
void s21_FillMatrixSevenAfterPoint(matrix_t *result) {
  for (int i = 0; i < result->rows; i++) {
    for (int j = 0; j < result->columns; j++) {
      result->matrix[i][j] = i + 0.12345687 + j;
    }
  }
}

// 8 знаков после запятой
void s21_FillMatrixEightAfterPoint(matrix_t *result) {
  for (int i = 0; i < result->rows; i++) {
    for (int j = 0; j < result->columns; j++) {
      result->matrix[i][j] = i + 0.123456878 + j;
    }
  }
}

// от 1 до бесконечности
void s21_FillMatrixFromOne(matrix_t *result) {
  for (int i = 0, value = 1; i < result->rows; i++) {
    for (int j = 0; j < result->columns; j++) {
      result->matrix[i][j] = value;
      value++;
    }
  }
}

// все 1
void s21_OneMatrix(matrix_t *result) {
  for (int i = 0; i < result->rows; i++) {
    for (int j = 0; j < result->columns; j++) {
      result->matrix[i][j] = 1;
    }
  }
}

// void s21_PrintMatrix(matrix_t *result) {
//   for (int i = 0; i < result->rows; i++) {
//     for (int j = 0; j < result->columns; j++) {
//       printf("%.10f ", result->matrix[i][j]);
//     }
//     printf("\n");
//   }
//   printf("\n");
// }