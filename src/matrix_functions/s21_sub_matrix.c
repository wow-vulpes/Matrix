#include "../s21_matrix.h"

int s21_sub_matrix(matrix_t *A, matrix_t *B, matrix_t *result) {
  int error_code = OK;

  if (!result || (!A || !B)) {
    error_code = ERROR_MATRIX;
  } else if (A->rows != B->rows || A->columns != B->columns) {
    error_code = ERROR_CALCULATION;
  } else {
    error_code = s21_create_matrix(A->rows, A->columns, result);

    if (!error_code) {
      for (int i = 0; i < result->rows; i++) {
        for (int j = 0; j < result->columns; j++) {
          result->matrix[i][j] = A->matrix[i][j] - B->matrix[i][j];
        }
      }
    }
  }

  return error_code;
}