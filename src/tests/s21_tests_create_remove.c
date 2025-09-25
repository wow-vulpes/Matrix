#include "s21_tests_runner.h"

START_TEST(test_s21_create_1) {
  matrix_t result;
  ck_assert_int_eq(ERROR_MATRIX, s21_create_matrix(0, 0, &result));
}
END_TEST

START_TEST(test_s21_create_2) {
  matrix_t result;
  ck_assert_int_eq(ERROR_MATRIX, s21_create_matrix(0, 1032, &result));
}
END_TEST

START_TEST(test_s21_create_3) {
  matrix_t result;
  ck_assert_int_eq(ERROR_MATRIX, s21_create_matrix(223, 0, &result));
}
END_TEST

START_TEST(test_s21_create_4) {
  ck_assert_int_eq(ERROR_MATRIX, s21_create_matrix(1, 1, NULL));
}
END_TEST

START_TEST(test_s21_create_5) {
  matrix_t result;
  ck_assert_int_eq(OK, s21_create_matrix(1, 1, &result));
  ck_assert_int_eq(1, result.rows);
  ck_assert_int_eq(1, result.columns);

  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_s21_create_6) {
  matrix_t result;
  ck_assert_int_eq(OK, s21_create_matrix(4, 10, &result));
  ck_assert_int_eq(4, result.rows);
  ck_assert_int_eq(10, result.columns);

  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_s21_create_7) {
  matrix_t result;
  ck_assert_int_eq(OK, s21_create_matrix(24084, 1231, &result));
  ck_assert_int_eq(24084, result.rows);
  ck_assert_int_eq(1231, result.columns);

  s21_remove_matrix(&result);
}
END_TEST

TCase *s21_CreateRemove() {
  TCase *tcase = tcase_create("s21_CreateRemove");

  tcase_add_test(tcase, test_s21_create_1);
  tcase_add_test(tcase, test_s21_create_2);
  tcase_add_test(tcase, test_s21_create_3);
  tcase_add_test(tcase, test_s21_create_4);
  tcase_add_test(tcase, test_s21_create_5);
  tcase_add_test(tcase, test_s21_create_6);
  tcase_add_test(tcase, test_s21_create_7);

  return tcase;
}
