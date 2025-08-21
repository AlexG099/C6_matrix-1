#include "./../s21_test_matrix.h"

START_TEST(ok_test) {
  int rows = 3, columns = 4;
  matrix_t a;

  s21_create_matrix(rows, columns, &a);

  for (int i = 0; i < rows; ++i) {
    for (int j = 0; j < columns; ++j) {
      a.matrix[i][j] = i + j;
    }
  }

  double number = 34.2;
  matrix_t res;
  ck_assert_int_eq(OK, s21_mult_number(&a, number, &res));
  for (int i = 0; i < rows; ++i) {
    for (int j = 0; j < columns; ++j) {
      ck_assert_double_eq(res.matrix[i][j], (i + j) * number);
    }
  }

  s21_remove_matrix(&a);
  s21_remove_matrix(&res);
}
END_TEST

START_TEST(infinity_num) {
  int rows = 3, columns = 4;
  matrix_t a;

  s21_create_matrix(rows, columns, &a);

  matrix_t res;
  ck_assert_int_eq(CALCULATION_ERR, s21_mult_number(&a, INFINITY, &res));

  s21_remove_matrix(&a);
}
END_TEST;

START_TEST(incorrect_matrix) {
  matrix_t res;
  ck_assert_int_eq(INCORRECT_MATRIX, s21_mult_number(NULL, 100, &res));

  matrix_t a;
  s21_create_matrix(1, 3, &a);
  ck_assert_int_eq(CALCULATION_ERR, s21_mult_number(&a, 100, NULL));

  ck_assert_int_eq(INCORRECT_MATRIX, s21_mult_number(NULL, 0, NULL));

  s21_remove_matrix(&a);
}
END_TEST

START_TEST(advanced_test) {
  int rows = 3, columns = 5;
  matrix_t a, ok_res;
  double number = 0.83;

  s21_create_matrix(rows, columns, &a);
  s21_create_matrix(rows, columns, &ok_res);

  for (int i = 0; i < a.rows; ++i) {
    for (int j = 0; j < a.columns; ++j) {
      a.matrix[i][j] = ((double)i + 100 - (double)j * 89.01) / 102;
      ok_res.matrix[i][j] = a.matrix[i][j] * number;
    }
  }

  matrix_t res;
  ck_assert_int_eq(OK, s21_mult_number(&a, number, &res));
  ck_assert_int_eq(SUCCESS, s21_eq_matrix(&ok_res, &res));

  s21_remove_matrix(&a);
  s21_remove_matrix(&ok_res);
  s21_remove_matrix(&res);
}

Suite *test_s21_mult_number_suite() {
  Suite *suite = suite_create("s21_mult_number_suite");

  TCase *tc = tcase_create("s21_mult_number_tc");
  tcase_add_test(tc, ok_test);
  tcase_add_test(tc, infinity_num);
  tcase_add_test(tc, incorrect_matrix);
  tcase_add_test(tc, advanced_test);

  suite_add_tcase(suite, tc);

  return suite;
}
