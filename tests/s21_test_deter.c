#include "./../s21_test_matrix.h"

START_TEST(OK_1) {
  int n = 1;
  matrix_t a;
  s21_create_matrix(n, n, &a);
  a.matrix[0][0] = 4.002;

  double result = 0.0;
  ck_assert_int_eq(OK, s21_determinant(&a, &result));

  ck_assert_double_eq(result, a.matrix[0][0]);

  s21_remove_matrix(&a);
}
END_TEST

START_TEST(incorrect_size) {
  matrix_t a;
  s21_create_matrix(102, 108, &a);

  double result = 0.0;
  ck_assert_int_eq(CALCULATION_ERR, s21_determinant(&a, &result));

  s21_remove_matrix(&a);
}

START_TEST(null) {
  double result;
  ck_assert_int_eq(INCORRECT_MATRIX, s21_determinant(NULL, &result));

  matrix_t a;
  s21_create_matrix(1, 1, &a);
  a.matrix[0][0] = 1;

  ck_assert_int_eq(CALCULATION_ERR, s21_determinant(&a, NULL));

  ck_assert_int_eq(INCORRECT_MATRIX, s21_determinant(NULL, NULL));

  s21_remove_matrix(&a);
}
END_TEST

START_TEST(OK_2) {
  int n = 3;
  const double matrix_a[3][3] = {{0.04, 3, 2}, {-4, 108, 105}, {0.3, 9, 9}};

  matrix_t a;
  s21_create_matrix(n, n, &a);
  for (int i = 0; i < n; ++i) {
    for (int j = 0; j < n; ++j) {
      a.matrix[i][j] = matrix_a[i][j];
    }
  }

  double result = 0.0;

  ck_assert_int_eq(OK, s21_determinant(&a, &result));
  ck_assert_double_eq(66.78, result);

  s21_remove_matrix(&a);
}
END_TEST

START_TEST(OK_3) {
  matrix_t a;
  s21_create_matrix(3, 3, &a);

  for (int i = 0; i < 3; ++i) {
    for (int j = 0; j < 3; ++j) {
      a.matrix[i][j] = i * 3 + j + 1;
    }
  }

  double result = 0.0;

  ck_assert_int_eq(OK, s21_determinant(&a, &result));
  ck_assert_double_eq(0.0, result);

  s21_remove_matrix(&a);
}
END_TEST

Suite *test_s21_determinant_suite() {
  Suite *suite = suite_create("s21_determinant_suite");

  TCase *tc = tcase_create("s21_determinant_tc");
  tcase_add_test(tc, OK_1);
  tcase_add_test(tc, incorrect_size);
  tcase_add_test(tc, null);
  tcase_add_test(tc, OK_2);
  tcase_add_test(tc, OK_3);

  suite_add_tcase(suite, tc);

  return suite;
}