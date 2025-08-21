#include "s21_matrix.h"

int s21_eq_matrix(matrix_t *A, matrix_t *B) {
  int res_code = SUCCESS;
  if (s21_correct_matrix(A) == OK && s21_correct_matrix(B) == OK) {
    if (A->rows == B->rows && A->columns == B->columns) {
      for (int i = 0; i < A->rows && res_code == SUCCESS; i++) {
        for (int j = 0; j < A->columns && res_code == SUCCESS; j++) {
          if (fabs(A->matrix[i][j] - B->matrix[i][j]) > EPS) res_code = FAILURE;
        }
      }
    } else
      res_code = FAILURE;
  } else
    res_code = FAILURE;

  return res_code;
}

// int s21_eq_matrix(matrix_t *A, matrix_t *B) {
//   int result_code = SUCCESS;
//   if (A == NULL || B == NULL) {
//     result_code = FAILURE;
//   }
//   if (result_code == SUCCESS && A->columns == B->columns &&
//       A->rows == B->rows) {
//     if (A->matrix == NULL || B->matrix == NULL) {
//       result_code = FAILURE;
//     }
//     for (int i = 0; result_code == SUCCESS && i < A->rows; i++) {
//       for (int j = 0; result_code == SUCCESS && j < B->columns; j++) {
//         if (fabs(A->matrix[i][j] - B->matrix[i][j]) > EPS) {
//           result_code = FAILURE;
//         }
//       }
//     }
//   } else {
//     result_code = FAILURE;
//   }
//   return result_code;
// }