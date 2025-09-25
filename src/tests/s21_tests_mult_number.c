#include "s21_tests_runner.h"

START_TEST(test_s21_mult_number_1) {
  ck_assert_int_eq(ERROR_MATRIX, s21_mult_number(NULL, 0, NULL));
}
END_TEST

START_TEST(test_s21_mult_number_2) {
  matrix_t A;
  ck_assert_int_eq(OK, s21_create_matrix(1, 1, &A));

  ck_assert_int_eq(ERROR_MATRIX, s21_mult_number(&A, 0, NULL));

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_s21_mult_number_3) {
  matrix_t result;

  ck_assert_int_eq(ERROR_MATRIX, s21_mult_number(NULL, 0, &result));
}
END_TEST

// 1x1
START_TEST(test_s21_mult_number_4) {
  matrix_t A;
  ck_assert_int_eq(OK, s21_create_matrix(1, 1, &A));

  matrix_t result;

  s21_FillMatrixSevenAfterPoint(&A);

  ck_assert_int_eq(OK, s21_mult_number(&A, 2, &result));
  ck_assert_double_eq_tol(0.24691374, result.matrix[0][0], EPS);

  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
}
END_TEST

// * 0
START_TEST(test_s21_mult_number_5) {
  matrix_t A;
  ck_assert_int_eq(OK, s21_create_matrix(4, 5, &A));

  matrix_t B;
  ck_assert_int_eq(OK, s21_create_matrix(4, 5, &B));

  s21_ZeroMatrix(&B);

  matrix_t result;

  s21_FillMatrixSevenAfterPoint(&A);

  ck_assert_int_eq(OK, s21_mult_number(&A, 0, &result));
  ck_assert_int_eq(SUCCESS, s21_eq_matrix(&B, &result));

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&result);
}
END_TEST

// * 1
START_TEST(test_s21_mult_number_6) {
  matrix_t A;
  ck_assert_int_eq(OK, s21_create_matrix(2, 2, &A));

  matrix_t B;
  ck_assert_int_eq(OK, s21_create_matrix(2, 2, &B));

  matrix_t result;

  s21_FillMatrixSevenAfterPoint(&A);

  ck_assert_int_eq(OK, s21_mult_number(&A, 1, &result));
  ck_assert_int_eq(SUCCESS, s21_eq_matrix(&A, &A));

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&result);
}
END_TEST

TCase *s21_MultNumber() {
  TCase *tcase = tcase_create("s21_MultNumber");

  tcase_add_test(tcase, test_s21_mult_number_1);
  tcase_add_test(tcase, test_s21_mult_number_2);
  tcase_add_test(tcase, test_s21_mult_number_3);
  tcase_add_test(tcase, test_s21_mult_number_4);
  tcase_add_test(tcase, test_s21_mult_number_5);
  tcase_add_test(tcase, test_s21_mult_number_6);

  return tcase;
}