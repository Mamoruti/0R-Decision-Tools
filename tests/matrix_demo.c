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


    if (!set_alternative(payoff,0, "Small order")) {

	    fprintf(stderr, "Failed to set alternative. \n");
	    destroy_payoff_matrix(payoff);
	    return 1;




    }


    printf("Alternative 0: %s\n", payoff -> alternatives[0]);
    printf("Structure size: %zu bytes\n", sizeof(PayoffMatrix));
    printf("Rows: %d\n",payoff -> rows);
    printf("Cols: %d\n",payoff -> cols);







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

    print_matrix(payoff->values, payoff->rows,payoff->cols);

    destroy_payoff_matrix(payoff);


    return 0;
}
