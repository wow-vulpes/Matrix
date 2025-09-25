#include "../s21_matrix.h"

int s21_transpose(matrix_t *A, matrix_t *result) {
  int error_code = OK;

  if (!A || !result) {
    error_code = ERROR_MATRIX;
  } else {
    error_code = s21_create_matrix(A->columns, A->rows, result);
    if (!error_code) {
      for (int i = 0; i < result->rows; i++) {
        for (int j = 0; j < result->columns; j++) {
          result->matrix[i][j] = A->matrix[j][i];
        }
      }
    }
  }

  return error_code;
}