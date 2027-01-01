#include <stdio.h>
#include <stddef.h>

int main(void)
{
    size_t max_size = 100;
    size_t cols = 4;
    size_t rows;

    printf("Enter number of rows: ");
    if (scanf("%zu", &rows) != 1) {
        return 1;
    }

    size_t max_rows = max_size / sizeof(double) / cols;

    printf("Maximum allowed rows: %zu\n", max_rows);

    if (rows > max_rows) {
        printf("ERROR: Requested matrix is too large!\n");
    } else {
        printf("SUCCESS: Matrix size is within the limit.\n");
        printf("Required bytes: %zu\n",
               rows * cols * sizeof(double));
    }

    return 0;
}
