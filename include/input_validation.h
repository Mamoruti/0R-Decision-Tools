#ifndef INPUT_VALIDATION_H
#define INPUT_VALIDATION_H

#include <stdbool.h>

bool parse_positive_int(const char *text, int *value);
bool parse_double(const char *text, double *value);

#endif
