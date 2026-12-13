#ifndef DECISION_H
#define DECISION_H


typedef struct {

	int rows;
	int cols;
	double *values;
	char **alternatives;
	char **states;



} PayoffMatrix;







double *create_matrix(int rows, int cols);
void print_matrix(const double *matrix, int rows, int cols);
PayoffMatrix *create_payoff_matrix(int rows, int cols);
void destroy_payoff_matrix(PayoffMatrix *matrix);
#endif

