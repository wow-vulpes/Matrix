#include "s21_tests_runner.h"

START_TEST(test_s21_transpose_1) {
  ck_assert_int_eq(ERROR_MATRIX, s21_transpose(NULL, NULL));
}
END_TEST

START_TEST(test_s21_transpose_2) {
  matrix_t A;
  ck_assert_int_eq(OK, s21_create_matrix(1, 1, &A));

  ck_assert_int_eq(ERROR_MATRIX, s21_transpose(&A, NULL));

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_s21_transpose_3) {
  matrix_t result;

  ck_assert_int_eq(ERROR_MATRIX, s21_transpose(NULL, &result));
}
END_TEST

// columns != rows
START_TEST(test_s21_transpose_4) {
  matrix_t A;
  ck_assert_int_eq(OK, s21_create_matrix(2, 4, &A));

  matrix_t check;
  ck_assert_int_eq(OK, s21_create_matrix(4, 2, &check));
  check.matrix[0][0] = 1;
  check.matrix[0][1] = 5;
  check.matrix[1][0] = 2;
  check.matrix[1][1] = 6;
  check.matrix[2][0] = 3;
  check.matrix[2][1] = 7;
  check.matrix[3][0] = 4;
  check.matrix[3][1] = 8;

  matrix_t result;

  s21_FillMatrixFromOne(&A);

  ck_assert_int_eq(OK, s21_transpose(&A, &result));
  ck_assert_int_eq(SUCCESS, s21_eq_matrix(&check, &result));

  s21_remove_matrix(&A);
  s21_remove_matrix(&check);
  s21_remove_matrix(&result);
}
END_TEST

// columns == rows
START_TEST(test_s21_transpose_5) {
  matrix_t A;
  ck_assert_int_eq(OK, s21_create_matrix(2, 2, &A));

  matrix_t check;
  ck_assert_int_eq(OK, s21_create_matrix(2, 2, &check));
  check.matrix[0][0] = 1;
  check.matrix[0][1] = 3;
  check.matrix[1][0] = 2;
  check.matrix[1][1] = 4;

  matrix_t result;

  s21_FillMatrixFromOne(&A);

  ck_assert_int_eq(OK, s21_transpose(&A, &result));
  ck_assert_int_eq(SUCCESS, s21_eq_matrix(&check, &result));

  s21_remove_matrix(&A);
  s21_remove_matrix(&check);
  s21_remove_matrix(&result);
}
END_TEST

TCase *s21_Transpose() {
  TCase *tcase = tcase_create("s21_Transpose");

  tcase_add_test(tcase, test_s21_transpose_1);
  tcase_add_test(tcase, test_s21_transpose_2);
  tcase_add_test(tcase, test_s21_transpose_3);
  tcase_add_test(tcase, test_s21_transpose_4);
  tcase_add_test(tcase, test_s21_transpose_5);

  return tcase;
}