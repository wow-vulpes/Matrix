#include "s21_tests_runner.h"

START_TEST(test_s21_sub_1) {
  ck_assert_int_eq(ERROR_MATRIX, s21_sub_matrix(NULL, NULL, NULL));
}
END_TEST

START_TEST(test_s21_sub_2) {
  matrix_t A;
  ck_assert_int_eq(OK, s21_create_matrix(1, 1, &A));

  ck_assert_int_eq(ERROR_MATRIX, s21_sub_matrix(&A, NULL, NULL));

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_s21_sub_3) {
  matrix_t B;
  ck_assert_int_eq(OK, s21_create_matrix(1, 1, &B));

  ck_assert_int_eq(ERROR_MATRIX, s21_sub_matrix(NULL, &B, NULL));

  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_s21_sub_4) {
  matrix_t result;

  ck_assert_int_eq(ERROR_MATRIX, s21_sub_matrix(NULL, NULL, &result));
}
END_TEST

// 1x1
START_TEST(test_s21_sub_5) {
  matrix_t A;
  ck_assert_int_eq(OK, s21_create_matrix(1, 1, &A));

  matrix_t B;
  ck_assert_int_eq(OK, s21_create_matrix(1, 1, &B));

  matrix_t result;

  A.matrix[0][0] = 1.1234567;
  B.matrix[0][0] = 1;

  ck_assert_int_eq(OK, s21_sub_matrix(&A, &B, &result));
  ck_assert_double_eq_tol(0.1234567, result.matrix[0][0], EPS);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&result);
}
END_TEST

// разные размеры
START_TEST(test_s21_sub_6) {
  matrix_t A;
  ck_assert_int_eq(OK, s21_create_matrix(3, 6, &A));

  matrix_t B;
  ck_assert_int_eq(OK, s21_create_matrix(4, 5, &B));

  matrix_t result;

  s21_ZeroMatrix(&A);
  s21_ZeroMatrix(&B);
  B.matrix[0][1] = 1;

  ck_assert_int_eq(ERROR_CALCULATION, s21_sub_matrix(&A, &B, &result));

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_s21_sub_7) {
  matrix_t A;
  ck_assert_int_eq(OK, s21_create_matrix(2, 2, &A));

  matrix_t B;
  ck_assert_int_eq(OK, s21_create_matrix(2, 2, &B));

  matrix_t result;

  s21_ZeroMatrix(&A);
  s21_ZeroMatrix(&B);

  B.matrix[0][1] = 1.1234567;

  ck_assert_int_eq(OK, s21_sub_matrix(&A, &B, &result));
  ck_assert_double_eq_tol(-1.1234567, result.matrix[0][1], EPS);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&result);
}
END_TEST

TCase *s21_Sub() {
  TCase *tcase = tcase_create("s21_Sub");

  tcase_add_test(tcase, test_s21_sub_1);
  tcase_add_test(tcase, test_s21_sub_2);
  tcase_add_test(tcase, test_s21_sub_3);
  tcase_add_test(tcase, test_s21_sub_4);
  tcase_add_test(tcase, test_s21_sub_5);
  tcase_add_test(tcase, test_s21_sub_6);
  tcase_add_test(tcase, test_s21_sub_7);

  return tcase;
}