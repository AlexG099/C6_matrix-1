#include "./../s21_test_matrix.h"

START_TEST(ok_test) {
  matrix_t a, b;
  int rows = 1, columns = 1;

  s21_create_matrix(rows, columns, &a);
  s21_create_matrix(rows, columns, &b);

  a.matrix[0][0] = 3;
  b.matrix[0][0] = 2;

  matrix_t res;
  ck_assert_int_eq(OK, s21_sum_matrix(&a, &b, &res));
  ck_assert_int_eq(5, res.matrix[0][0]);

  s21_remove_matrix(&a);
  s21_remove_matrix(&b);
  s21_remove_matrix(&res);
}
END_TEST

START_TEST(null_result) {
  matrix_t a, b;

  int rows = 3, columns = 4;

  s21_create_matrix(rows, columns, &a);
  s21_create_matrix(rows, columns, &b);

  for (int i = 0; i < rows; ++i) {
    for (int j = 0; j < columns; ++j) {
      a.matrix[i][j] = i - j + 2;
      b.matrix[i][j] = -a.matrix[i][j];
    }
  }

  matrix_t res;
  ck_assert_int_eq(OK, s21_sum_matrix(&a, &b, &res));

  for (int i = 0; i < rows; ++i) {
    for (int j = 0; j < columns; ++j) {
      ck_assert_int_eq(res.matrix[i][j], 0);
    }
  }

  s21_remove_matrix(&a);
  s21_remove_matrix(&b);
  s21_remove_matrix(&res);
}

START_TEST(diff_size) {
  matrix_t a, b;

  s21_create_matrix(102, 108, &a);
  s21_create_matrix(107, 12, &b);

  matrix_t res;
  ck_assert_int_eq(CALCULATION_ERR, s21_sum_matrix(&a, &b, &res));

  s21_remove_matrix(&a);
  s21_remove_matrix(&b);
}

START_TEST(incorrect_matrix) {
  matrix_t a, b;
  s21_create_matrix(3, 3, &a);
  s21_create_matrix(3, 3, &b);
  matrix_t res;

  ck_assert_int_eq(INCORRECT_MATRIX, s21_sum_matrix(NULL, NULL, NULL));
  ck_assert_int_eq(INCORRECT_MATRIX, s21_sum_matrix(NULL, NULL, &res));
  ck_assert_int_eq(INCORRECT_MATRIX, s21_sum_matrix(&a, NULL, &res));
  ck_assert_int_eq(INCORRECT_MATRIX, s21_sum_matrix(NULL, &a, &res));
  ck_assert_int_eq(INCORRECT_MATRIX, s21_sum_matrix(&a, NULL, NULL));
  ck_assert_int_eq(INCORRECT_MATRIX, s21_sum_matrix(&a, &b, NULL));
  ck_assert_int_eq(INCORRECT_MATRIX, s21_sum_matrix(NULL, &b, NULL));

  s21_remove_matrix(&a);
  s21_remove_matrix(&b);
}
END_TEST

START_TEST(advanced_test) {
  int rows = 3, columns = 5;
  matrix_t a, b, ok_res;

  s21_create_matrix(rows, columns, &a);
  s21_create_matrix(rows, columns, &b);
  s21_create_matrix(rows, columns, &ok_res);

  for (int i = 0; i < a.rows; ++i) {
    for (int j = 0; j < a.columns; ++j) {
      a.matrix[i][j] = ((double)i + 1000 - (double)j * 799.99) / 101;
      b.matrix[i][j] = i - j + 8.001;
      ok_res.matrix[i][j] = a.matrix[i][j] + b.matrix[i][j];
    }
  }

  matrix_t res;
  ck_assert_int_eq(OK, s21_sum_matrix(&a, &b, &res));
  ck_assert_int_eq(SUCCESS, s21_eq_matrix(&ok_res, &res));

  s21_remove_matrix(&a);
  s21_remove_matrix(&b);
  s21_remove_matrix(&ok_res);
  s21_remove_matrix(&res);
}

Suite *test_s21_sum_matrix_suite() {
  Suite *suite = suite_create("s21_sum_matrix_suite");

  TCase *tc = tcase_create("s21_sum_matrix_tc");
  tcase_add_test(tc, ok_test);
  tcase_add_test(tc, null_result);
  tcase_add_test(tc, diff_size);
  tcase_add_test(tc, incorrect_matrix);
  tcase_add_test(tc, advanced_test);

  suite_add_tcase(suite, tc);

  return suite;
}
