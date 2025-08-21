// #include "s21_matrix.h"

// void s21_print_matrix(matrix_t *new) {
//   for (int i = 0; i < new->rows; i++) {
//     for (int j = 0; j < new->columns; j++) {
//       printf("%f ", new->matrix[i][j]);
//     }
//     printf("\n");
//   }
// }

// int main() {
//   matrix_t result;
//   s21_calc_complements(NULL, &result);

//   matrix_t a;
//   s21_create_matrix(1, 1, &a);
//   s21_calc_complements(&a, NULL);

//   s21_calc_complements(NULL, NULL);

//   s21_remove_matrix(&a);

//   // matrix_t A;
//   // // matrix_t B;
//   // matrix_t result;
//   // // double number;
//   // s21_create_matrix(3, 3, &A);
//   // s21_create_matrix(2, 3, &B);
//   // s21_create_matrix(3, 3, &result);

//   // A.matrix[0][0] = 2;
//   // A.matrix[0][1] = 5;
//   // A.matrix[0][2] = 7;
//   // A.matrix[1][0] = 6;
//   // A.matrix[1][1] = 3;
//   // A.matrix[1][2] = 4;
//   // A.matrix[2][0] = 5;
//   // A.matrix[2][1] = -2;
//   // A.matrix[2][2] = -3;

//   // B.matrix[0][0] = 1;
//   // B.matrix[0][1] = -1;
//   // B.matrix[0][2] = 1;
//   // B.matrix[1][0] = 2;
//   // B.matrix[1][1] = 3;
//   // B.matrix[1][2] = 4;
//   // B.matrix[2][0] = 2;
//   // B.matrix[2][1] = 2;
//   // B.matrix[2][2] = 3;

//   s21_print_matrix(&A);
//   printf("\n");
//   // s21_print_matrix(&B);
//   // printf("\n");

//   // s21_transpose(&A, &result);
//   // s21_sub_matrix(&A, &B, &result);
//   //int res_code = s21_eq_matrix(&A, &B);
//   //printf ("Equality %d\n", res_code);
//   // s21_mult_number(&A, number, &result);
//   // s21_mult_matrix(&A, &B, &result);
//   // s21_calc_complements(&A, &result);
//   // s21_determinant(&A, &number);
//   // printf ("Determinant %f\n", number);
//   s21_inverse_matrix(&A, &result);
//   s21_print_matrix(&result);

//   // s21_remove_matrix(&A);
//   // // s21_remove_matrix(&B);
//   // s21_remove_matrix(&result);

//   return 0;
// }