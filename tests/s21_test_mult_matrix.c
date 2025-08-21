#include "./../s21_test_matrix.h"

START_TEST(ok_test_1) {
  int n = 1;
  matrix_t a, b;

  s21_create_matrix(n, n, &a);
  s21_create_matrix(n, n, &b);
  a.matrix[0][0] = 0.04;
  b.matrix[0][0] = 12;

  matrix_t result;
  ck_assert_int_eq(OK, s21_mult_matrix(&a, &b, &result));
  ck_assert_double_eq(result.matrix[0][0], 0.48);

  s21_remove_matrix(&a);
  s21_remove_matrix(&b);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(incorrect_size_1) {
  matrix_t a, b;

  s21_create_matrix(102, 108, &a);
  s21_create_matrix(107, 12, &b);

  matrix_t result;
  ck_assert_int_eq(CALCULATION_ERR, s21_mult_matrix(&a, &b, &result));

  s21_remove_matrix(&a);
  s21_remove_matrix(&b);
}

START_TEST(incorrect_size_2) {
  matrix_t a, b;

  s21_create_matrix(100, 108, &a);
  s21_create_matrix(100, 12, &b);

  matrix_t result;
  ck_assert_int_eq(CALCULATION_ERR, s21_mult_matrix(&a, &b, &result));

  s21_remove_matrix(&a);
  s21_remove_matrix(&b);
}

START_TEST(null) {
  matrix_t result;

  matrix_t a;
  s21_create_matrix(3, 3, &a);
  ck_assert_int_eq(INCORRECT_MATRIX, s21_mult_matrix(NULL, NULL, &result));
  ck_assert_int_eq(INCORRECT_MATRIX, s21_mult_matrix(&a, NULL, &result));
  ck_assert_int_eq(INCORRECT_MATRIX, s21_mult_matrix(NULL, &a, &result));
  ck_assert_int_eq(INCORRECT_MATRIX, s21_mult_matrix(NULL, &a, NULL));
  ck_assert_int_eq(INCORRECT_MATRIX, s21_mult_matrix(&a, NULL, NULL));
  ck_assert_int_eq(INCORRECT_MATRIX, s21_mult_matrix(NULL, NULL, NULL));

  s21_remove_matrix(&a);
}
END_TEST

START_TEST(ok_test_2) {
  const int rows_a = 3, columns_a = 5, rows_b = columns_a, columns_b = 2;

  const double matrix_a[3][5] = {
      {0.04, 3, 2, 33, 0}, {-4, 108, 105, 19, 34}, {0.3, 9, 9, 0, 3}};

  const double matrix_b[5][2] = {
      {12, 0.4}, {34.3, 0.001}, {4, 4}, {4, 1}, {0, 1}};

  const double matrix_result[3][2] = {
      {243.38, 41.019}, {4152.4, 471.508}, {348.3, 39.129}};

  matrix_t a, b;
  s21_create_matrix(rows_a, columns_a, &a);
  s21_create_matrix(rows_b, columns_b, &b);

  for (int i = 0; i < rows_a; ++i) {
    for (int j = 0; j < columns_a; ++j) {
      a.matrix[i][j] = matrix_a[i][j];
    }
  }
  for (int i = 0; i < rows_b; ++i) {
    for (int j = 0; j < columns_b; ++j) {
      b.matrix[i][j] = matrix_b[i][j];
    }
  }

  matrix_t result;
  ck_assert_int_eq(OK, s21_mult_matrix(&a, &b, &result));

  for (int i = 0; i < result.rows; ++i) {
    for (int j = 0; j < result.columns; ++j) {
      ck_assert_double_eq_tol(matrix_result[i][j], result.matrix[i][j], EPS);
    }
  }

  s21_remove_matrix(&a);
  s21_remove_matrix(&b);
  s21_remove_matrix(&result);
}
END_TEST

Suite *test_s21_mult_matrix_suite() {
  Suite *suite = suite_create("s21_mult_matrix_suite");

  TCase *tc = tcase_create("s21_mult_matrix_tc");
  tcase_add_test(tc, ok_test_1);
  tcase_add_test(tc, incorrect_size_1);
  tcase_add_test(tc, incorrect_size_2);
  tcase_add_test(tc, null);
  tcase_add_test(tc, ok_test_2);

  suite_add_tcase(suite, tc);

  return suite;
}