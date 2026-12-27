#include <stdio.h>
#include <assert.h>
#include <limits.h>

#include "input_validation.h"

void test_valid_input(void)
{
    int value = 0;

    assert(parse_positive_int("5", &value));
    assert(value == 5);

    assert(parse_positive_int("125", &value));
    assert(value == 125);
}

void test_invalid_input(void)
{
    int value = 0;

    assert(!parse_positive_int("0", &value));
    assert(!parse_positive_int("-5", &value));
    assert(!parse_positive_int("abc", &value));
    assert(!parse_positive_int("", &value));
    assert(!parse_positive_int("2.5", &value));
}

void test_whitespace(void)
{
    int value = 0;

    assert(parse_positive_int("  5  ", &value));
    assert(value == 5);
}

void test_integer_limits(void)
{
    int value = 0;

    assert(parse_positive_int("2147483647", &value) ==
           (INT_MAX == 2147483647));

    assert(!parse_positive_int("999999999999999999999", &value));
}

void test_null_input(void)
{
    int value = 0;

    assert(!parse_positive_int(NULL, &value));
    assert(!parse_positive_int("5", NULL));
}


void test_additional_valid_input(void)
{
    int value = 0;

    assert(parse_positive_int("+5", &value));
    assert(value == 5);

    assert(parse_positive_int("0005", &value));
    assert(value == 5);

    assert(parse_positive_int("\t12\n", &value));
    assert(value == 12);
}

void test_additional_invalid_input(void)
{
    int value = 0;

    assert(!parse_positive_int("5abc", &value));
    assert(!parse_positive_int("1 2", &value));
    assert(!parse_positive_int("--5", &value));
    assert(!parse_positive_int("+", &value));
    assert(!parse_positive_int("   ", &value));
}

void test_output_unchanged_on_failure(void)
{
    int value = 42;

    assert(!parse_positive_int("abc", &value));
    assert(value == 42);

    assert(!parse_positive_int("0", &value));
    assert(value == 42);
}

int main(void)
{
    test_valid_input();
    test_invalid_input();
    test_whitespace();
    test_integer_limits();
    test_null_input();
    test_additional_valid_input();
    test_additional_invalid_input();
    test_output_unchanged_on_failure();

    printf("All input validation tests passed.\n");

    return 0;
}
