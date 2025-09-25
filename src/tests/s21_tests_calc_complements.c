#include "s21_tests_runner.h"

START_TEST(test_s21_calc_complements_1) {
  ck_assert_int_eq(ERROR_MATRIX, s21_calc_complements(NULL, NULL));
}
END_TEST

START_TEST(test_s21_calc_complements_2) {
  matrix_t A;
  ck_assert_int_eq(OK, s21_create_matrix(1, 1, &A));

  ck_assert_int_eq(ERROR_MATRIX, s21_calc_complements(&A, NULL));

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_s21_calc_complements_3) {
  matrix_t result;

  ck_assert_int_eq(ERROR_MATRIX, s21_calc_complements(NULL, &result));
}
END_TEST

// columns != rows
START_TEST(test_s21_calc_complements_4) {
  matrix_t A;
  ck_assert_int_eq(OK, s21_create_matrix(2, 4, &A));

  matrix_t result;

  s21_FillMatrixFromOne(&A);

  ck_assert_int_eq(ERROR_CALCULATION, s21_calc_complements(&A, &result));

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_s21_calc_complements_5) {
  matrix_t A;
  ck_assert_int_eq(OK, s21_create_matrix(3, 3, &A));
  A.matrix[0][0] = 1;
  A.matrix[0][1] = 2;
  A.matrix[0][2] = 3;
  A.matrix[1][0] = 0;
  A.matrix[1][1] = 4;
  A.matrix[1][2] = 2;
  A.matrix[2][0] = 5;
  A.matrix[2][1] = 2;
  A.matrix[2][2] = 1;

  // Матрица алгебраических дополнений
  matrix_t check;
  ck_assert_int_eq(OK, s21_create_matrix(3, 3, &check));
  check.matrix[0][0] = 0;
  check.matrix[0][1] = 10;
  check.matrix[0][2] = -20;
  check.matrix[1][0] = 4;
  check.matrix[1][1] = -14;
  check.matrix[1][2] = 8;
  check.matrix[2][0] = -8;
  check.matrix[2][1] = -2;
  check.matrix[2][2] = 4;

  matrix_t result;

  ck_assert_int_eq(OK, s21_calc_complements(&A, &result));
  ck_assert_int_eq(SUCCESS, s21_eq_matrix(&check, &result));

  s21_remove_matrix(&A);
  s21_remove_matrix(&check);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_s21_calc_complements_6) {
  matrix_t A;
  ck_assert_int_eq(OK, s21_create_matrix(4, 4, &A));
  A.matrix[0][0] = 0;
  A.matrix[0][1] = 3;
  A.matrix[0][2] = -1;
  A.matrix[0][3] = 2;
  A.matrix[1][0] = 2;
  A.matrix[1][1] = 1;
  A.matrix[1][2] = 0;
  A.matrix[1][3] = 0;
  A.matrix[2][0] = -2;
  A.matrix[2][1] = -1;
  A.matrix[2][2] = 0;
  A.matrix[2][3] = 2;
  A.matrix[3][0] = -5;
  A.matrix[3][1] = 7;
  A.matrix[3][2] = 1;
  A.matrix[3][3] = 1;

  // Матрица алгебраических дополнений
  matrix_t check;
  ck_assert_int_eq(OK, s21_create_matrix(4, 4, &check));
  check.matrix[0][0] = -2;
  check.matrix[0][1] = 4;
  check.matrix[0][2] = -38;
  check.matrix[0][3] = 0;
  check.matrix[1][0] = 23;
  check.matrix[1][1] = 4;
  check.matrix[1][2] = 62;
  check.matrix[1][3] = 25;
  check.matrix[2][0] = 3;
  check.matrix[2][1] = -6;
  check.matrix[2][2] = 32;
  check.matrix[2][3] = 25;
  check.matrix[3][0] = -2;
  check.matrix[3][1] = 4;
  check.matrix[3][2] = 12;
  check.matrix[3][3] = 0;

  matrix_t result;

  ck_assert_int_eq(OK, s21_calc_complements(&A, &result));
  ck_assert_int_eq(SUCCESS, s21_eq_matrix(&check, &result));

  s21_remove_matrix(&A);
  s21_remove_matrix(&check);
  s21_remove_matrix(&result);
}
END_TEST

TCase *s21_CalcComplements() {
  TCase *tcase = tcase_create("s21_CalcComplements");

  tcase_add_test(tcase, test_s21_calc_complements_1);
  tcase_add_test(tcase, test_s21_calc_complements_2);
  tcase_add_test(tcase, test_s21_calc_complements_3);
  tcase_add_test(tcase, test_s21_calc_complements_4);
  tcase_add_test(tcase, test_s21_calc_complements_5);
  tcase_add_test(tcase, test_s21_calc_complements_6);

  return tcase;
}