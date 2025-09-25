#include "s21_tests_runner.h"

START_TEST(test_s21_determinant_1) {
  ck_assert_int_eq(ERROR_MATRIX, s21_determinant(NULL, NULL));
}
END_TEST

START_TEST(test_s21_determinant_2) {
  matrix_t A;
  ck_assert_int_eq(OK, s21_create_matrix(1, 1, &A));

  ck_assert_int_eq(ERROR_MATRIX, s21_determinant(&A, NULL));

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_s21_determinant_3) {
  double result;

  ck_assert_int_eq(ERROR_MATRIX, s21_determinant(NULL, &result));
}
END_TEST

// columns != rows
START_TEST(test_s21_determinant_4) {
  matrix_t A;
  ck_assert_int_eq(OK, s21_create_matrix(2, 4, &A));

  double result;

  s21_FillMatrixFromOne(&A);

  ck_assert_int_eq(ERROR_CALCULATION, s21_determinant(&A, &result));

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_s21_determinant_5) {
  matrix_t A;
  ck_assert_int_eq(OK, s21_create_matrix(1, 1, &A));
  A.matrix[0][0] = 1;

  double result;

  ck_assert_int_eq(OK, s21_determinant(&A, &result));
  ck_assert_double_eq_tol(1, result, EPS);

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_s21_determinant_6) {
  matrix_t A;
  ck_assert_int_eq(OK, s21_create_matrix(2, 2, &A));
  A.matrix[0][0] = 4;
  A.matrix[0][1] = 2;
  A.matrix[1][0] = 2;
  A.matrix[1][1] = 1;

  double result;

  ck_assert_int_eq(OK, s21_determinant(&A, &result));
  ck_assert_double_eq_tol(0, result, EPS);

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_s21_determinant_7) {
  matrix_t A;
  ck_assert_int_eq(OK, s21_create_matrix(3, 3, &A));
  A.matrix[0][0] = 1;
  A.matrix[0][1] = 2;
  A.matrix[0][2] = 3;
  A.matrix[1][0] = 4;
  A.matrix[1][1] = 5;
  A.matrix[1][2] = 6;
  A.matrix[2][0] = 7;
  A.matrix[2][1] = 8;
  A.matrix[2][2] = 9;

  double result;

  ck_assert_int_eq(OK, s21_determinant(&A, &result));
  ck_assert_double_eq_tol(0, result, EPS);

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_s21_determinant_8) {
  matrix_t A;
  ck_assert_int_eq(OK, s21_create_matrix(4, 4, &A));
  A.matrix[0][0] = 1;
  A.matrix[0][1] = 2;
  A.matrix[0][2] = 3;
  A.matrix[0][3] = 23;
  A.matrix[1][0] = 4;
  A.matrix[1][1] = 0;
  A.matrix[1][2] = 5;
  A.matrix[1][3] = 17;
  A.matrix[2][0] = 2;
  A.matrix[2][1] = 7;
  A.matrix[2][2] = 4;
  A.matrix[2][3] = 45;
  A.matrix[3][0] = 6;
  A.matrix[3][1] = 9;
  A.matrix[3][2] = 12;
  A.matrix[3][3] = 54;

  double result;

  ck_assert_int_eq(OK, s21_determinant(&A, &result));
  ck_assert_double_eq_tol(-1281, result, EPS);

  s21_remove_matrix(&A);
}
END_TEST

TCase *s21_Determinant() {
  TCase *tcase = tcase_create("s21_Determinant");

  tcase_add_test(tcase, test_s21_determinant_1);
  tcase_add_test(tcase, test_s21_determinant_2);
  tcase_add_test(tcase, test_s21_determinant_3);
  tcase_add_test(tcase, test_s21_determinant_4);
  tcase_add_test(tcase, test_s21_determinant_5);
  tcase_add_test(tcase, test_s21_determinant_6);
  tcase_add_test(tcase, test_s21_determinant_7);
  tcase_add_test(tcase, test_s21_determinant_8);

  return tcase;
}