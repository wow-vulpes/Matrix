#include "../s21_matrix.h"

int s21_MinorsMatrix(matrix_t *A, matrix_t *result) {
  int error_code = OK;

  error_code = s21_create_matrix(A->rows, A->columns, result);

  if (!error_code) {
    matrix_t smaller_A;
    error_code = s21_create_matrix(A->rows - 1, A->columns - 1, &smaller_A);

    for (int crossed_out_row = 0; !error_code && crossed_out_row < A->rows;
         crossed_out_row++) {
      for (int crossed_out_column = 0;
           !error_code && crossed_out_column < A->columns;
           crossed_out_column++) {
        s21_FillReducedMatrix(A, &smaller_A, crossed_out_row,
                              crossed_out_column);

        error_code = s21_determinant(
            &smaller_A, &result->matrix[crossed_out_row][crossed_out_column]);
      }
    }

    s21_remove_matrix(&smaller_A);
  }

  return error_code;
}

void s21_AlgebraicComplements(matrix_t *result) {
  for (int i = 0; i < result->rows; i++) {
    for (int j = 0; j < result->columns; j++) {
      result->matrix[i][j] = pow(-1, (i + j)) * result->matrix[i][j];
    }
  }
}

int s21_calc_complements(matrix_t *A, matrix_t *result) {
  int error_code = OK;

  if (!A || !result) {
    error_code = ERROR_MATRIX;
  } else if (A->rows != A->columns) {
    error_code = ERROR_CALCULATION;
  } else {
    error_code = s21_MinorsMatrix(A, result);
    if (!error_code) {
      s21_AlgebraicComplements(result);
    }
  }

  return error_code;
}