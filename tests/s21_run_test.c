#include "./../s21_test_matrix.h"

unsigned int run_suite(Suite *suite, char *file_logs) {
  SRunner *srunner = srunner_create(suite);

  srunner_set_log(srunner, file_logs);
  srunner_run_all(srunner, CK_ENV);

  int count_failed_tests = srunner_ntests_failed(srunner);

  srunner_free(srunner);

  return count_failed_tests;
}

int main() {
  int count_failed_tests = 0;

  count_failed_tests +=
      run_suite(test_s21_eq_matrix_suite(), "logs/test_s21_eq_matrix.log");

  count_failed_tests +=
      run_suite(test_s21_sum_matrix_suite(), "logs/test_s21_sum_matrix.log");

  count_failed_tests +=
      run_suite(test_s21_sub_matrix_suite(), "logs/test_s21_sub_matrix.log");

  count_failed_tests +=
      run_suite(test_s21_mult_number_suite(), "logs/test_s21_mult_number.log");

  count_failed_tests +=
      run_suite(test_s21_mult_matrix_suite(), "logs/test_s21_mult_matrix.log");

  count_failed_tests +=
      run_suite(test_s21_determinant_suite(), "logs/test_s21_determinant.log");

  count_failed_tests +=
      run_suite(test_s21_transpose_suite(), "logs/test_s21_transpose.log");

  count_failed_tests += run_suite(test_s21_calc_complements_suite(),
                                  "logs/test_s21_calc_complements.log");

  count_failed_tests += run_suite(test_s21_inverse_matrix_suite(),
                                  "logs/test_s21_inverse_matrix.log");

  return count_failed_tests == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}