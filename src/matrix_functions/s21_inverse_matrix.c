#include "../s21_matrix.h"

int s21_inverse_matrix(matrix_t *A, matrix_t *result) {
  int error_code = OK;

  if (!A || !result) {
    error_code = ERROR_MATRIX;
  } else if (A->rows != A->columns) {
    error_code = ERROR_CALCULATION;
  } else {
    double determinant;
    error_code = s21_determinant(A, &determinant);

    if (!error_code) {
      if (!determinant) {
        error_code = ERROR_CALCULATION;
      } else {
        error_code = s21_calc_complements(A, result);

        matrix_t intermediate_result;
        if (!error_code) {
          error_code = s21_transpose(result, &intermediate_result);
        }

        s21_remove_matrix(result);

        if (!error_code) {
          s21_mult_number(&intermediate_result, 1.0 / determinant, result);
        }

        s21_remove_matrix(&intermediate_result);
      }
    }
  }

  return error_code;
}