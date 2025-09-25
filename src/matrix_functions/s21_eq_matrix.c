#include "../s21_matrix.h"

int s21_eq_matrix(matrix_t *A, matrix_t *B) {
  int error_code = SUCCESS;

  if ((A && B) && (A->rows == B->rows && A->columns == B->columns)) {
    for (int i = 0; error_code && i < A->rows; i++) {
      for (int j = 0; error_code && j < A->columns; j++) {
        if (!(fabs(A->matrix[i][j] - B->matrix[i][j]) < EPS)) {
          error_code = FAILURE;
        }
      }
    }
  } else {
    error_code = FAILURE;
  }

  return error_code;
}