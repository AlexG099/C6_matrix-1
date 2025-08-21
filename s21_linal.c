#include "s21_matrix.h"

int s21_calc_complements(matrix_t *A, matrix_t *result) {
  int exit_flag = OK;

  if (s21_correct_matrix(A) != OK || result == NULL) {
    exit_flag = INCORRECT_MATRIX;
  } else {
    if (A->rows != A->columns || A->columns < 2) {
      exit_flag = CALCULATION_ERR;
    } else {
      if (s21_create_matrix(A->rows, A->columns, result) != OK) {
        s21_remove_matrix(result);
        exit_flag = CALCULATION_ERR;
      } else {
        exit_flag = s21_calc_complements_simple(A, result);
      }
    }
  }
  return exit_flag;
}

int s21_calc_complements_simple(matrix_t *A, matrix_t *result) {
  int exit_flag = OK;

  for (int i = 0; i < A->columns; i++) {
    for (int j = 0; j < A->rows; j++) {
      if (exit_flag == OK) {
        matrix_t minor;
        if (s21_minor_matrix(i, j, A, &minor) == OK) {
          double sign = 0.0;

          exit_flag = s21_determinant(&minor, &sign);

          result->matrix[i][j] = (i + j) % 2 == 0 ? sign : sign * (-1);
          s21_remove_matrix(&minor);
        } else {
          exit_flag = CALCULATION_ERR;
          s21_remove_matrix(&minor);
        }
      } else {
        break;
      }
    }
  }
  return exit_flag;
}

int s21_minor_matrix(int row, int col, matrix_t *A, matrix_t *result) {
  int exit_flag = OK;

  if (s21_correct_matrix(A) != OK || A->rows != A->columns || result == NULL) {
    exit_flag = INCORRECT_MATRIX;
  } else if (A->rows < row || A->columns < col) {
    exit_flag = CALCULATION_ERR;
  } else {
    if (s21_create_matrix(A->rows - 1, A->columns - 1, result) == OK) {
      int del_row = 0;
      int del_col = 0;

      for (int i = 0; i < result->rows; i++) {
        if (i == row) {
          del_row = 1;
        }
        for (int j = 0; j < result->columns; j++) {
          if (j == col) {
            del_col = 1;
          }
          result->matrix[i][j] = A->matrix[i + del_row][j + del_col];
        }
        del_col = 0;
      }
    } else {
      exit_flag = CALCULATION_ERR;
      s21_remove_matrix(result);
    }
  }
  return exit_flag;
}

int s21_determinant(matrix_t *A, double *result) {
  int exit_flag = OK;

  if (s21_correct_matrix(A) != OK) {
    exit_flag = INCORRECT_MATRIX;
  }

  else if (A->rows != A->columns || result == NULL) {
    exit_flag = CALCULATION_ERR;
  }

  else if (A->rows == 1)
    *result = A->matrix[0][0];

  else if (A->rows == 2) {
    *result =
        A->matrix[0][0] * A->matrix[1][1] - A->matrix[0][1] * A->matrix[1][0];
  }

  else {
    double sign = 1.0;

    for (int i = 0; i < A->columns; i++) {
      matrix_t minor_matrix;
      s21_minor_matrix(0, i, A, &minor_matrix);

      double temp = 0;
      s21_determinant(&minor_matrix, &temp);

      *result += sign * temp * A->matrix[0][i];
      sign = -sign;

      s21_remove_matrix(&minor_matrix);
    }
  }

  return exit_flag;
}

int s21_inverse_matrix(matrix_t *A, matrix_t *result) {
  int res_code = OK;
  if (s21_correct_matrix(A) == OK) {
    double determinant = 0.0;
    if (s21_determinant(A, &determinant) == OK) {
      matrix_t compl_matrix;
      if (s21_calc_complements(A, &compl_matrix) == OK) {
        matrix_t transposed_compl_matrix;
        if (s21_transpose(&compl_matrix, &transposed_compl_matrix) == OK) {
          res_code = s21_mult_number(&transposed_compl_matrix,
                                     1.0 / determinant, result);
          s21_remove_matrix(&transposed_compl_matrix);
        }
        s21_remove_matrix(&compl_matrix);
      } else
        res_code = CALCULATION_ERR;
    } else
      res_code = CALCULATION_ERR;
  } else
    res_code = INCORRECT_MATRIX;
  return res_code;
}