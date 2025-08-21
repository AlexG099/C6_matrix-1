#include "s21_matrix.h"

int s21_transpose(matrix_t *A, matrix_t *result) {
  res_code res_code = OK;
  if (s21_correct_matrix(A) == OK && result != NULL) {
    s21_create_matrix(A->columns, A->rows, result);
    for (int i = 0; i < A->columns; i++) {
      for (int j = 0; j < A->rows; j++) {
        result->matrix[i][j] = A->matrix[j][i];
      }
    }
  } else
    res_code = INCORRECT_MATRIX;

  return res_code;
}