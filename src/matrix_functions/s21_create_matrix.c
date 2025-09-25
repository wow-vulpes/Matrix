#include "../s21_matrix.h"

int s21_create_matrix(int rows, int columns, matrix_t *result) {
  int error_code = ERROR_MATRIX;

  if (!result || (!rows || !columns)) {
    return error_code;
  }

  result->matrix =
      malloc(rows * sizeof(double *) + rows * columns * sizeof(double));

  if (result->matrix) {
    error_code = OK;

    double *ptr = (double *)result->matrix + rows;
    for (int i = 0; i < rows; i++) {
      result->matrix[i] = ptr + columns * i;
    }

    result->rows = rows;
    result->columns = columns;
  }

  return error_code;
}