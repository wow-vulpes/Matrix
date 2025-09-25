#include "../s21_matrix.h"

int s21_mult_matrix(matrix_t *A, matrix_t *B, matrix_t *result) {
  int error_code = OK;

  if ((!A || !B) || !result) {
    error_code = ERROR_MATRIX;
  } else if (A->columns != B->rows) {
    error_code = ERROR_CALCULATION;
  } else {
    error_code = s21_create_matrix(A->rows, B->columns, result);
    s21_ZeroMatrix(result);

    for (int i = 0; !error_code && i < result->rows; i++) {
      for (int j = 0; j < result->columns; j++) {
        for (int k = 0; k < A->columns; k++) {
          result->matrix[i][j] += A->matrix[i][k] * B->matrix[k][j];
        }
      }
    }
  }

  return error_code;
}

void s21_ZeroMatrix(matrix_t *result) {
  for (int i = 0; i < result->rows; i++) {
    for (int j = 0; j < result->columns; j++) {
      result->matrix[i][j] = 0;
    }
  }
}