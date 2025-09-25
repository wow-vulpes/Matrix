#include "s21_tests_runner.h"

START_TEST(test_s21_eq_1) {
  ck_assert_int_eq(FAILURE, s21_eq_matrix(NULL, NULL));
}
END_TEST

// 7 знаков после запятой
START_TEST(test_s21_eq_2) {
  matrix_t A;
  ck_assert_int_eq(OK, s21_create_matrix(2, 2, &A));

  matrix_t B;
  ck_assert_int_eq(OK, s21_create_matrix(2, 2, &B));

  s21_FillMatrixSevenAfterPoint(&A);
  s21_FillMatrixSevenAfterPoint(&B);

  ck_assert_int_eq(SUCCESS, s21_eq_matrix(&A, &B));

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

// 8-й знак отличается
START_TEST(test_s21_eq_3) {
  matrix_t A;
  ck_assert_int_eq(OK, s21_create_matrix(2, 2, &A));

  matrix_t B;
  ck_assert_int_eq(OK, s21_create_matrix(2, 2, &B));

  s21_FillMatrixSevenAfterPoint(&A);
  s21_FillMatrixEightAfterPoint(&B);

  ck_assert_int_eq(SUCCESS, s21_eq_matrix(&A, &B));

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

// 7-й знак отличается
START_TEST(test_s21_eq_4) {
  matrix_t A;
  ck_assert_int_eq(OK, s21_create_matrix(2, 2, &A));

  matrix_t B;
  ck_assert_int_eq(OK, s21_create_matrix(2, 2, &B));

  s21_FillMatrixSevenAfterPoint(&A);
  s21_FillMatrixSevenAfterPoint(&B);

  B.matrix[1][1] += 0.0000001;

  ck_assert_int_eq(FAILURE, s21_eq_matrix(&A, &B));

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

// целая часть отличается
START_TEST(test_s21_eq_5) {
  matrix_t A;
  ck_assert_int_eq(OK, s21_create_matrix(2, 2, &A));

  matrix_t B;
  ck_assert_int_eq(OK, s21_create_matrix(2, 2, &B));

  s21_FillMatrixSevenAfterPoint(&A);
  s21_FillMatrixSevenAfterPoint(&B);

  B.matrix[1][1] += 1;

  ck_assert_int_eq(FAILURE, s21_eq_matrix(&A, &B));

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

// 1x1, 7 знак отличается
START_TEST(test_s21_eq_6) {
  matrix_t A;
  ck_assert_int_eq(OK, s21_create_matrix(1, 1, &A));

  matrix_t B;
  ck_assert_int_eq(OK, s21_create_matrix(1, 1, &B));

  A.matrix[0][0] = 1.1234567;

  B.matrix[0][0] = 1.1234566;

  ck_assert_int_eq(FAILURE, s21_eq_matrix(&A, &B));

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

// разный размер (столбцов)
START_TEST(test_s21_eq_7) {
  matrix_t A;
  ck_assert_int_eq(OK, s21_create_matrix(2, 3, &A));

  matrix_t B;
  ck_assert_int_eq(OK, s21_create_matrix(2, 2, &B));

  s21_FillMatrixSevenAfterPoint(&A);
  s21_FillMatrixSevenAfterPoint(&B);

  ck_assert_int_eq(FAILURE, s21_eq_matrix(&A, &B));

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

// разный размер (строк)
START_TEST(test_s21_eq_8) {
  matrix_t A;
  ck_assert_int_eq(OK, s21_create_matrix(5, 3, &A));

  matrix_t B;
  ck_assert_int_eq(OK, s21_create_matrix(4, 3, &B));

  s21_FillMatrixSevenAfterPoint(&A);
  s21_FillMatrixSevenAfterPoint(&B);

  ck_assert_int_eq(FAILURE, s21_eq_matrix(&A, &B));

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

TCase *s21_Eq() {
  TCase *tcase = tcase_create("s21_Eq");

  tcase_add_test(tcase, test_s21_eq_1);
  tcase_add_test(tcase, test_s21_eq_2);
  tcase_add_test(tcase, test_s21_eq_3);
  tcase_add_test(tcase, test_s21_eq_4);
  tcase_add_test(tcase, test_s21_eq_5);
  tcase_add_test(tcase, test_s21_eq_6);
  tcase_add_test(tcase, test_s21_eq_7);
  tcase_add_test(tcase, test_s21_eq_8);

  return tcase;
}