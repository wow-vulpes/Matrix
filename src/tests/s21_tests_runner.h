#ifndef TESTS_RUN_H
#define TESTS_RUN_H

#include <check.h>

#include "../s21_matrix.h"

// tests
Suite *s21_Matrix();
TCase *s21_CreateRemove();
TCase *s21_Eq();
TCase *s21_Sum();
TCase *s21_Sub();
TCase *s21_MultNumber();
TCase *s21_MultMatrix();
TCase *s21_Transpose();
TCase *s21_CalcComplements();
TCase *s21_Determinant();
TCase *s21_InverseMatrix();

// for tests
void s21_FillMatrixSevenAfterPoint(matrix_t *A);
void s21_FillMatrixEightAfterPoint(matrix_t *A);
void s21_FillMatrixFromOne(matrix_t *result);
void s21_OneMatrix(matrix_t *result);
// void s21_PrintMatrix(matrix_t *result);

// run tests
void RunAllTests();

#endif
