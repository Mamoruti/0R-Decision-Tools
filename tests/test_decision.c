#include <stdio.h>
#include <assert.h>
#include <decision.h>
#include <string.h>


static void test_create_payoff_matrix(void)

{

	PayoffMatrix *matrix = create_payoff_matrix(3,3);

	assert(matrix != NULL);
	assert(matrix->rows == 3);
	assert(matrix->cols == 3);

	assert(matrix->values != NULL);
	assert(matrix->alternatives != NULL);
	assert(matrix->states != NULL);

	for (int i = 0; i < matrix->rows; i++) {

		assert(matrix->alternatives[i] == NULL);

	}

	for (int j = 0; j < matrix->cols; j++) {


		assert(matrix->states[j] == NULL);

	}

	destroy_payoff_matrix(matrix);

	printf("PASS: test_create_payoff_matrix\n");

}

static void test_invalid_dimensions(void)

{

	assert(create_payoff_matrix(0,3) == NULL);
	assert(create_payoff_matrix(3,0) == NULL);

	assert(create_payoff_matrix(-1,3) == NULL);
	assert(create_payoff_matrix(3,-1) == NULL);

	assert(create_payoff_matrix(0,0) == NULL);
	assert(create_payoff_matrix(-1,-1) == NULL);


	printf("PASS: test_invalid_dimensions\n");




}

static void test_heading_assignment(void)
{

	PayoffMatrix *matrix = create_payoff_matrix(3,3);
	assert(matrix != NULL);

	char alternative[] = "Small order";
	char state[] = "Low demand";

	int result = set_alternative(matrix, 0, alternative);
	assert(result == 1);

	result = set_state(matrix, 0,state);
	assert(result == 1);

	assert(strcmp(matrix->alternatives[0], "Small order") == 0);
	assert(strcmp(matrix->states[0], "Low demand") ==0);

	/*Verufy independent memory locations*/

	assert(matrix->alternatives[0] != alternative);
	assert(matrix->states[0] != state);

	/*Modify original strings */
	alternative[0] = 'X';
	state[0] = 'X';



	/* Stored headdings must remain unchanged*/

	assert(strcmp(matrix->alternatives[0], "Small order") == 0);
	assert(strcmp(matrix->states[0], "Low demand") == 0);

	destroy_payoff_matrix(matrix);

	printf("PASS: test_heading_assignment\n");



}

static void test_heading_replacement(void)
{

	PayoffMatrix *matrix = create_payoff_matrix(3,3);
	assert(matrix != NULL);

	int result = set_alternative(matrix, 0, "Small order");
	assert(result == 1);

	result = set_alternative(matrix, 1, "Medium order");
	assert(result == 1);

	result = set_state(matrix, 0, "Low demand");
	assert(result == 1);

	/*Replace existing headings */
	result = set_alternative(matrix, 0, "Large order");
	assert(result == 1);

	result = set_state(matrix, 0, "High demand");
	assert(result == 1);

	/*Verify replacement*/
	assert(strcmp(matrix->alternatives[0], "Large order") == 0);
	assert(strcmp(matrix->states[0],"High demand") == 0);

	/*Verify unaffacted heading*/
	assert(strcmp(matrix->alternatives[1], "Medium order") == 0);

	destroy_payoff_matrix(matrix);

	printf("PASS: test_heading_replacement \n");


}

static void test_invalid_setter_arguments(void)
{
	    PayoffMatrix *matrix = create_payoff_matrix(2, 3);

	        assert(matrix != NULL);

		    int result = set_alternative(matrix, 0, "Small order");
		        assert(result == 1);

			    result = set_state(matrix, 0, "Low demand");
			        assert(result == 1);

				    /* Invalid alternative arguments */
				    assert(set_alternative(matrix, -1, "Invalid") == 0);
				        assert(set_alternative(matrix, 2, "Invalid") == 0);
					    assert(set_alternative(NULL, 0, "Invalid") == 0);
					        assert(set_alternative(matrix, 0, NULL) == 0);

						    /* Invalid state arguments */
						    assert(set_state(matrix, -1, "Invalid") == 0);
						        assert(set_state(matrix, 3, "Invalid") == 0);
							    assert(set_state(NULL, 0, "Invalid") == 0);
							        assert(set_state(matrix, 0, NULL) == 0);

								    /* Existing headings must remain unchanged */
								    assert(strcmp(matrix->alternatives[0], "Small order") == 0);
								        assert(strcmp(matrix->states[0], "Low demand") == 0);

									    destroy_payoff_matrix(matrix);

									        printf("PASS: test_invalid_setter_arguments\n");
}










int main(void)
{

	test_create_payoff_matrix();
	test_invalid_dimensions();
	test_heading_assignment();
	test_heading_replacement();
	test_invalid_setter_arguments();

	return 0;


}
