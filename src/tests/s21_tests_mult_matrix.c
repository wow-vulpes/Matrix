#include "s21_tests_runner.h"

START_TEST(test_s21_mult_matrix_1) {
  ck_assert_int_eq(ERROR_MATRIX, s21_mult_matrix(NULL, NULL, NULL));
}
END_TEST

START_TEST(test_s21_mult_matrix_2) {
  matrix_t A;
  ck_assert_int_eq(OK, s21_create_matrix(1, 1, &A));

  ck_assert_int_eq(ERROR_MATRIX, s21_mult_matrix(&A, NULL, NULL));

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_s21_mult_matrix_3) {
  matrix_t result;

  ck_assert_int_eq(ERROR_MATRIX, s21_mult_matrix(NULL, NULL, &result));
}
END_TEST

// разные A.columns и B.rows
START_TEST(test_s21_mult_matrix_4) {
  matrix_t A;
  ck_assert_int_eq(OK, s21_create_matrix(2, 4, &A));

  matrix_t B;
  ck_assert_int_eq(OK, s21_create_matrix(3, 4, &B));

  matrix_t result;

  s21_FillMatrixSevenAfterPoint(&A);
  s21_FillMatrixSevenAfterPoint(&B);

  ck_assert_int_eq(ERROR_CALCULATION, s21_mult_matrix(&A, &B, &result));

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

// * 0
START_TEST(test_s21_mult_matrix_5) {
  matrix_t A;
  ck_assert_int_eq(OK, s21_create_matrix(4, 5, &A));

  matrix_t B;
  ck_assert_int_eq(OK, s21_create_matrix(5, 3, &B));

  matrix_t check;
  ck_assert_int_eq(OK, s21_create_matrix(4, 3, &check));
  s21_ZeroMatrix(&check);

  s21_FillMatrixSevenAfterPoint(&A);
  s21_ZeroMatrix(&B);

  matrix_t result;

  ck_assert_int_eq(OK, s21_mult_matrix(&A, &B, &result));
  ck_assert_int_eq(SUCCESS, s21_eq_matrix(&check, &result));

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&check);
  s21_remove_matrix(&result);
}
END_TEST

// * 1
START_TEST(test_s21_mult_matrix_6) {
  matrix_t A;
  ck_assert_int_eq(OK, s21_create_matrix(2, 2, &A));

  matrix_t B;
  ck_assert_int_eq(OK, s21_create_matrix(2, 2, &B));

  matrix_t check;
  ck_assert_int_eq(OK, s21_create_matrix(2, 2, &check));
  check.matrix[0][0] = 2;
  check.matrix[0][1] = 2;
  check.matrix[1][0] = 2;
  check.matrix[1][1] = 2;

  matrix_t result;

  s21_OneMatrix(&A);
  s21_OneMatrix(&B);

  ck_assert_int_eq(OK, s21_mult_matrix(&A, &B, &result));

  ck_assert_int_eq(SUCCESS, s21_eq_matrix(&check, &result));

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&check);
  s21_remove_matrix(&result);
}
END_TEST

// 1x1
START_TEST(test_s21_mult_matrix_7) {
  matrix_t A;
  ck_assert_int_eq(OK, s21_create_matrix(1, 1, &A));

  matrix_t B;
  ck_assert_int_eq(OK, s21_create_matrix(1, 1, &B));

  matrix_t result;

  A.matrix[0][0] = 1.27;
  B.matrix[0][0] = 2;

  ck_assert_int_eq(OK, s21_mult_matrix(&A, &B, &result));
  ck_assert_double_eq_tol(2.54, result.matrix[0][0], EPS);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&result);
}
END_TEST

TCase *s21_MultMatrix() {
  TCase *tcase = tcase_create("s21_MultMatrix");

  tcase_add_test(tcase, test_s21_mult_matrix_1);
  tcase_add_test(tcase, test_s21_mult_matrix_2);
  tcase_add_test(tcase, test_s21_mult_matrix_3);
  tcase_add_test(tcase, test_s21_mult_matrix_4);
  tcase_add_test(tcase, test_s21_mult_matrix_5);
  tcase_add_test(tcase, test_s21_mult_matrix_6);
  tcase_add_test(tcase, test_s21_mult_matrix_7);

  return tcase;
}