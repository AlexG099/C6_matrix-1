#include "s21_matrix.h"

int s21_sum_matrix(matrix_t *A, matrix_t *B, matrix_t *result) {
  res_code res_code = OK;
  if (s21_correct_matrix(A) == OK && s21_correct_matrix(B) == OK &&
      result != NULL) {
    if (A->rows == B->rows && A->columns == B->columns) {
      s21_create_matrix(A->rows, B->columns, result);  // nujna proverka?
      for (int i = 0; i < A->rows; i++) {
        for (int j = 0; j < A->columns; j++) {
          result->matrix[i][j] = A->matrix[i][j] + B->matrix[i][j];
        }
      }
    } else
      res_code = CALCULATION_ERR;
  } else
    res_code = INCORRECT_MATRIX;

  return res_code;
}

int s21_sub_matrix(matrix_t *A, matrix_t *B, matrix_t *result) {
  res_code res_code = OK;
  if (s21_correct_matrix(A) == OK && s21_correct_matrix(B) == OK) {
    if (A->rows == B->rows && A->columns == B->columns && result != NULL) {
      res_code = s21_create_matrix(A->rows, A->columns, result);
      for (int i = 0; i < A->rows && res_code == OK; i++) {
        for (int j = 0; j < A->columns; j++) {
          result->matrix[i][j] = A->matrix[i][j] - B->matrix[i][j];
          if (isinf(result->matrix[i][j]) || isnan(result->matrix[i][j])) {
            res_code = CALCULATION_ERR;
          }
        }
      }
    } else
      res_code = CALCULATION_ERR;
  } else
    res_code = INCORRECT_MATRIX;

  return res_code;
}

int s21_mult_number(matrix_t *A, double number, matrix_t *result) {
  res_code res_code = OK;
  if (s21_correct_matrix(A) == OK) {
    if (!isinf(number) && !isnan(number) && result != NULL) {
      s21_create_matrix(A->rows, A->columns, result);
      for (int i = 0; i < A->rows; i++) {
        for (int j = 0; j < A->columns; j++) {
          result->matrix[i][j] = A->matrix[i][j] * number;
        }
      }
    } else
      res_code = CALCULATION_ERR;
  } else
    res_code = INCORRECT_MATRIX;

  return res_code;
}

int s21_mult_matrix(matrix_t *A, matrix_t *B, matrix_t *result) {
  res_code res_code = OK;
  if (s21_correct_matrix(A) == OK && s21_correct_matrix(B) == OK) {
    if (A->columns == B->rows) {
      s21_create_matrix(A->rows, B->columns, result);
      for (int i = 0; i < result->rows; i++) {
        for (int j = 0; j < result->columns; j++) {
          for (int k = 0; k < A->columns; k++) {
            result->matrix[i][j] += A->matrix[i][k] * B->matrix[k][j];
            if (isinf(result->matrix[i][j]) || isnan(result->matrix[i][j]))
              res_code = CALCULATION_ERR;
          }
        }
      }
    } else
      res_code = CALCULATION_ERR;
  } else
    res_code = INCORRECT_MATRIX;

  return res_code;
}