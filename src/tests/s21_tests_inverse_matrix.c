#include "s21_tests_runner.h"

START_TEST(test_s21_inverse_matrix_1) {
  ck_assert_int_eq(ERROR_MATRIX, s21_inverse_matrix(NULL, NULL));
}
END_TEST

START_TEST(test_s21_inverse_matrix_2) {
  matrix_t A;
  ck_assert_int_eq(OK, s21_create_matrix(1, 1, &A));

  ck_assert_int_eq(ERROR_MATRIX, s21_inverse_matrix(&A, NULL));

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_s21_inverse_matrix_3) {
  matrix_t result;

  ck_assert_int_eq(ERROR_MATRIX, s21_inverse_matrix(NULL, &result));
}
END_TEST

// columns != rows
START_TEST(test_s21_inverse_matrix_4) {
  matrix_t A;
  ck_assert_int_eq(OK, s21_create_matrix(2, 4, &A));

  matrix_t result;

  s21_FillMatrixFromOne(&A);

  ck_assert_int_eq(ERROR_CALCULATION, s21_inverse_matrix(&A, &result));

  s21_remove_matrix(&A);
}
END_TEST

// determinant = 0
START_TEST(test_s21_inverse_matrix_5) {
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

  matrix_t result;

  ck_assert_int_eq(ERROR_CALCULATION, s21_inverse_matrix(&A, &result));

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_s21_inverse_matrix_6) {
  matrix_t A;
  ck_assert_int_eq(OK, s21_create_matrix(3, 3, &A));
  A.matrix[0][0] = 2;
  A.matrix[0][1] = 5;
  A.matrix[0][2] = 7;
  A.matrix[1][0] = 6;
  A.matrix[1][1] = 3;
  A.matrix[1][2] = 4;
  A.matrix[2][0] = 5;
  A.matrix[2][1] = -2;
  A.matrix[2][2] = -3;

  // Инверсированная матрица
  matrix_t check;
  ck_assert_int_eq(OK, s21_create_matrix(3, 3, &check));
  check.matrix[0][0] = 1;
  check.matrix[0][1] = -1;
  check.matrix[0][2] = 1;
  check.matrix[1][0] = -38;
  check.matrix[1][1] = 41;
  check.matrix[1][2] = -34;
  check.matrix[2][0] = 27;
  check.matrix[2][1] = -29;
  check.matrix[2][2] = 24;

  matrix_t result;

  ck_assert_int_eq(OK, s21_inverse_matrix(&A, &result));
  ck_assert_int_eq(SUCCESS, s21_eq_matrix(&check, &result));

  s21_remove_matrix(&A);
  s21_remove_matrix(&check);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_s21_inverse_matrix_7) {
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

  matrix_t check;
  ck_assert_int_eq(OK, s21_create_matrix(4, 4, &check));
  check.matrix[0][0] = -0.7423887588;
  check.matrix[0][1] = 0.4192037471;
  check.matrix[0][2] = 0.3466042155;
  check.matrix[0][3] = -0.1046057767;
  check.matrix[1][0] = -0.3793911007;
  check.matrix[1][1] = -0.1264637002;
  check.matrix[1][2] = 0.1077283372;
  check.matrix[1][3] = 0.1116315379;
  check.matrix[2][0] = 0.4028103044;
  check.matrix[2][1] = -0.1990632319;
  check.matrix[2][2] = -0.3489461358;
  check.matrix[2][3] = 0.1818891491;
  check.matrix[3][0] = 0.0562060890;
  check.matrix[3][1] = 0.0187353630;
  check.matrix[3][2] = 0.0210772834;
  check.matrix[3][3] = -0.0288836846;

  matrix_t result;

  ck_assert_int_eq(OK, s21_inverse_matrix(&A, &result));
  ck_assert_int_eq(SUCCESS, s21_eq_matrix(&check, &result));

  s21_remove_matrix(&A);
  s21_remove_matrix(&check);
  s21_remove_matrix(&result);
}
END_TEST

TCase *s21_InverseMatrix() {
  TCase *tcase = tcase_create("s21_InverseMatrix");

  tcase_add_test(tcase, test_s21_inverse_matrix_1);
  tcase_add_test(tcase, test_s21_inverse_matrix_2);
  tcase_add_test(tcase, test_s21_inverse_matrix_3);
  tcase_add_test(tcase, test_s21_inverse_matrix_4);
  tcase_add_test(tcase, test_s21_inverse_matrix_5);
  tcase_add_test(tcase, test_s21_inverse_matrix_6);
  tcase_add_test(tcase, test_s21_inverse_matrix_7);

  return tcase;
}