
#include "decision.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static char *copy_string(const char *text) {

  if (text == NULL) {

    return NULL;
  }

  char *copy = malloc(strlen(text) + 1);

  if (copy == NULL) {

    return NULL;
  }

  strcpy(copy, text);

  return copy;
}

PayoffMatrix *create_payoff_matrix(int rows, int cols) {

  if (rows <= 0 || cols <= 0) {

    return NULL;
  }

  PayoffMatrix *matrix = malloc(sizeof(PayoffMatrix));

  if (matrix == NULL) {

    return NULL;
  }

  matrix->rows = rows;
  matrix->cols = cols;

  matrix->values = create_matrix(rows, cols);

  if (matrix->values == NULL) {

    free(matrix);
    return NULL;
  }

  matrix->alternatives = calloc((size_t)rows, sizeof(char *));
  matrix->states = calloc((size_t)cols, sizeof(char *));

  if (matrix->alternatives == NULL || matrix->states == NULL) {

    free(matrix->alternatives);
    free(matrix->states);
    free(matrix->values);
    free(matrix);
    return NULL;
  }

  return matrix;
}

double *create_matrix(int rows, int cols) {

  if (rows <= 0 || cols <= 0) {

    return NULL;
  }
  // check/ prevent overflows//
  if ((size_t)rows > SIZE_MAX / sizeof(double) / (size_t)cols) {

    return NULL;
  }

  double *matrix = malloc((size_t)rows * (size_t)cols * sizeof(double));

  return matrix;
}

void print_matrix(const double *matrix, int rows, int cols) {
  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < cols; j++) {
      printf("%8.2f", matrix[i * cols + j]);
    }
    printf("\n");
  }
}

void destroy_payoff_matrix(PayoffMatrix *matrix) {
  if (matrix == NULL) {

    return;
  }

  if (matrix->alternatives != NULL) {

    for (int i = 0; i < matrix->rows; i++) {

      free(matrix->alternatives[i]);
    }
  }

  if (matrix->states != NULL) {

    for (int j = 0; j < matrix->cols; j++) {
      free(matrix->states[j]);
    }
  }

  free(matrix->alternatives);
  free(matrix->states);
  free(matrix->values);
  free(matrix);
}

int set_alternative(PayoffMatrix *matrix, int row, const char *heading) {

  if (matrix == NULL || row < 0 || row >= matrix->rows) {

    return 0;
  }

  char *copy = copy_string(heading);

  if (copy == NULL) {

    return 0;
  }

  free(matrix->alternatives[row]);
  matrix->alternatives[row] = copy;

  return 1;
}

int set_state(PayoffMatrix *matrix, int col, const char *heading) {
  if (matrix == NULL || col < 0 || col >= matrix->cols) {

    return 0;
  }

  char *copy = copy_string(heading);

  if (copy == NULL) {

    return 0;
  }

  free(matrix->states[col]);
  matrix->states[col] = copy;

  return 1;
}

void print_payoff_matrix(const PayoffMatrix *matrix)

{
  if (matrix == NULL) {

    return;
  }

  /* print column headings*/

  printf("%-20s", "Alternatives");

  for (int j = 0; j < matrix->cols; j++) {

    printf("%18s", matrix->states[j] != NULL ? matrix->states[j] : "");
  }

  printf("\n");

  /*Print each row*/

  for (int i = 0; i < matrix->rows; i++) {

    printf("%-20s",
           matrix->alternatives[i] != NULL ? matrix->alternatives[i] : "");

    for (int j = 0; j < matrix->cols; j++) {

      printf("%18.2f", matrix->values[i * matrix->cols + j]);
    }

    printf("\n");
  }
}

int maximax(const PayoffMatrix *matrix, double *best_payoff) {

  if (matrix == NULL || matrix->values == NULL ||
      best_payoff == NULL || matrix->rows <= 0 || matrix->cols <= 0) {

    return -1;
  }

  int best_alternative = 0;

  double overall_max = matrix->values[0];

  for (int i = 0; i < matrix->rows; i++) {

    double row_max = matrix->values[i * matrix->cols];

    for (int j = 1; j < matrix->cols; j++) {

      double payoff = matrix->values[i * matrix->cols + j];

      if (payoff > row_max) {
        row_max = payoff;
      }
    }

    if (row_max > overall_max) {
      overall_max = row_max;
      best_alternative = i;
    }
  }

  *best_payoff = overall_max;

  return best_alternative;
}
