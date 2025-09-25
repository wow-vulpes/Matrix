#include "s21_tests_runner.h"

int main() {
  RunAllTests();
  return 0;
}

void RunAllTests() {
  SRunner *runner = srunner_create(NULL);

  srunner_add_suite(runner, s21_Matrix());

  srunner_run_all(runner, CK_NORMAL);

  srunner_ntests_failed(runner);

  srunner_free(runner);
}

Suite *s21_Matrix() {
  Suite *suite = suite_create("s21_Matrix");
  suite_add_tcase(suite, s21_CreateRemove());
  suite_add_tcase(suite, s21_Eq());
  suite_add_tcase(suite, s21_Sum());
  suite_add_tcase(suite, s21_Sub());
  suite_add_tcase(suite, s21_MultNumber());
  suite_add_tcase(suite, s21_MultMatrix());
  suite_add_tcase(suite, s21_Transpose());
  suite_add_tcase(suite, s21_CalcComplements());
  suite_add_tcase(suite, s21_Determinant());
  suite_add_tcase(suite, s21_InverseMatrix());

  return suite;
}