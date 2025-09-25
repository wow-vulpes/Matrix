#include "../s21_matrix.h"

int s21_FindDeterminant(matrix_t *A, double *result) {
  int error_code = OK;

  if (A->rows == 1) {
    *result = A->matrix[0][0];
  } else if (A->rows == 2) {
    *result =
        A->matrix[0][0] * A->matrix[1][1] - A->matrix[1][0] * A->matrix[0][1];
  } else {
    matrix_t smaller_A;
    error_code = s21_create_matrix(A->rows - 1, A->columns - 1, &smaller_A);

    for (int crossed_out_column = 0;
         !error_code && crossed_out_column < A->columns; crossed_out_column++) {
      double intermediate_result = 0;

      s21_FillReducedMatrix(A, &smaller_A, 0, crossed_out_column);

      error_code = s21_FindDeterminant(&smaller_A, &intermediate_result);

      if (!error_code) {
        intermediate_result *= pow(-1, (0 + crossed_out_column)) *
                               A->matrix[0][crossed_out_column];

        *result += intermediate_result;
      }
    }

    s21_remove_matrix(&smaller_A);
  }

  return error_code;
}

int s21_determinant(matrix_t *A, double *result) {
  int error_code = OK;

  if (!A || !result) {
    error_code = ERROR_MATRIX;
  } else if (A->rows != A->columns) {
    error_code = ERROR_CALCULATION;
  } else {
    *result = 0;
    s21_FindDeterminant(A, result);
  }

  return error_code;
}

void s21_FillReducedMatrix(matrix_t *A, matrix_t *smaller_A,
                           int crossed_out_row, int crossed_out_column) {
  for (int i = 0, row = 0; i < A->rows; i++) {
    for (int j = 0, column = 0; j < A->columns; j++) {
      if (i != crossed_out_row && j != crossed_out_column) {
        smaller_A->matrix[row][column] = A->matrix[i][j];

        column++;
        if (column == smaller_A->columns) {
          row++;
        }
      }
    }
  }
}