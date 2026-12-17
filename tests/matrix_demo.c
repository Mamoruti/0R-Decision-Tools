#include <stdio.h>
#include <stdlib.h>
#include "decision.h"

int main(void)
{
    int rows = 3;
    int cols = 3;



    PayoffMatrix *payoff = create_payoff_matrix(rows,cols);

    if (payoff == NULL) {

        fprintf(stderr, "PayoffMatrix allocation failed. \n");
        return 1;

    }


    if (!set_alternative(payoff,0, "Small order") ||

        !set_alternative(payoff,1, "Medium order")  ||
        !set_alternative(payoff,2, "Large order")  ||
        !set_state(payoff,0, "Low demand")  ||
        !set_state(payoff,1, "Medium demand")  ||
        !set_state(payoff,2, "High demand")) {

            fprintf(stderr, "Failed to set alternative. \n");
            destroy_payoff_matrix(payoff);
            return 1;




    }

/*
    printf("Alternatives :\n");

    for (int i = 0; i < payoff->rows; i++) {

        printf("[%d] %s\n", i, payoff->alternatives[i]);

    }

    printf("\nStates:\n");

    for (int j = 0; j <payoff->cols; j++) {

        printf("[%d] %s\n", j, payoff->states[j]);

    }





    printf("Structure size: %zu bytes\n", sizeof(PayoffMatrix));
    printf("Rows: %d\n",payoff -> rows);
    printf("Cols: %d\n",payoff -> cols);

*/





    double values[3][3] = {
        {40, 70, 90},
        {60, 50, 80},
        {30, 100, 60}
    };

    for (int i = 0; i < payoff->rows; i++) {
        for (int j = 0; j < payoff->cols; j++) {
            payoff->values[i *payoff-> cols + j] = values[i][j];
        }
    }

    print_payoff_matrix(payoff);

    destroy_payoff_matrix(payoff);


    return 0;
}
