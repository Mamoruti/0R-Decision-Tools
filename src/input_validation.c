#include "input_validation.h"

#include <stdlib.h>
#include <errno.h>
#include <limits.h>
#include <ctype.h>
#include <math.h>

bool parse_positive_int(const char *text, int *value)
{
    if (text == NULL || value == NULL) {
        return false;
    }

    char *endptr;
    errno = 0;

    long parsed = strtol(text, &endptr, 10);

    if (text == endptr || errno == ERANGE) {
        return false;
    }

    while (isspace((unsigned char)*endptr)) {
        endptr++;
    }

    if (*endptr != '\0' || parsed <= 0 || parsed > INT_MAX) {
        return false;
    }

    *value = (int)parsed;
    return true;
}


bool parse_double(const char *text, double *value)
{
    if (text == NULL || value == NULL) {
        return false;
    }

    char *endptr;
    errno = 0;

    double parsed = strtod(text, &endptr);

    if (text == endptr || errno == ERANGE) {
        return false;
    }

    while (isspace((unsigned char)*endptr)) {
        endptr++;
    }

    if (*endptr != '\0' || !isfinite(parsed)) {
        return false;
    }

    *value = parsed;
    return true;
}
