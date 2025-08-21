#include "s21_matrix.h"

int s21_create_matrix(int rows, int columns, matrix_t *result) {
  res_code res_code = OK;
  if (result == NULL || rows < 1 || columns < 1) {
    res_code = INCORRECT_MATRIX;
  } else {
    result->rows = rows;
    result->columns = columns;
    result->matrix = calloc(rows, sizeof(double *));
    for (int i = 0; i < rows; i++) {
      result->matrix[i] = calloc(columns, sizeof(double));
    }
  }
  return res_code;
}

void s21_remove_matrix(matrix_t *A) {
  if (A != NULL) {
    for (int i = 0; i < A->rows && A->matrix; i++) {
      free(A->matrix[i]);
    }
    free(A->matrix);
    A->matrix = NULL;
    A->rows = 0;
    A->columns = 0;
  }
}

int s21_correct_matrix(matrix_t *A) {
  res_code res_code = INCORRECT_MATRIX;
  if (A != NULL && A->matrix != NULL && A->rows > 0 && A->columns > 0) {
    res_code = OK;
  }
  return res_code;
}