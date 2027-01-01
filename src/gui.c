#include <gtk/gtk.h>
#include "input_validation.h"
#include "decision.h"
#define MAX_MATRIX_DIMENSION 20



typedef struct {
    GtkWidget *alternatives_entry;
    GtkWidget *states_entry;
    GtkWidget *main_box;
    GtkWidget *matrix_grid;
    PayoffMatrix *matrix;
} MatrixInputs;







void on_create_matrix_clicked(GtkButton *button, gpointer data)
{
    (void)button;

    MatrixInputs *inputs = (MatrixInputs *)data;

    const gchar *alternatives_text =
        gtk_entry_get_text(GTK_ENTRY(inputs->alternatives_entry));

    const gchar *states_text =
        gtk_entry_get_text(GTK_ENTRY(inputs->states_entry));

    int alternatives;
    int states;

    if (!parse_positive_int(alternatives_text, &alternatives) ||
        !parse_positive_int(states_text, &states)) {

        GtkWidget *dialog = gtk_message_dialog_new(
            NULL,
            GTK_DIALOG_MODAL,
            GTK_MESSAGE_ERROR,
            GTK_BUTTONS_OK,
            "Invalid matrix dimensions."
        );

        gtk_message_dialog_format_secondary_text(
            GTK_MESSAGE_DIALOG(dialog),
            "Enter positive whole numbers for both alternatives and states."
        );

        gtk_dialog_run(GTK_DIALOG(dialog));
        gtk_widget_destroy(dialog);

        return;
    }

    if (alternatives > MAX_MATRIX_DIMENSION ||
        states > MAX_MATRIX_DIMENSION) {

        GtkWidget *dialog = gtk_message_dialog_new(
            NULL,
            GTK_DIALOG_MODAL,
            GTK_MESSAGE_WARNING,
            GTK_BUTTONS_OK,
            "Matrix dimensions are too large."
        );

        gtk_message_dialog_format_secondary_text(
            GTK_MESSAGE_DIALOG(dialog),
            "The maximum is 20 alternatives and 20 states."
        );

        gtk_dialog_run(GTK_DIALOG(dialog));
        gtk_widget_destroy(dialog);

        return;
    }

    PayoffMatrix *new_matrix = create_payoff_matrix(alternatives, states);

    if (new_matrix == NULL) {
        GtkWidget *dialog = gtk_message_dialog_new(
            NULL,
            GTK_DIALOG_MODAL,
            GTK_MESSAGE_ERROR,
            GTK_BUTTONS_OK,
            "Unable to create payoff matrix."
        );

        gtk_dialog_run(GTK_DIALOG(dialog));
        gtk_widget_destroy(dialog);
        return;
    }

    destroy_payoff_matrix(inputs->matrix);
    inputs->matrix = new_matrix;

    if (inputs->matrix_grid != NULL) {
        gtk_container_remove(
            GTK_CONTAINER(inputs->main_box),
            inputs->matrix_grid
        );
        inputs->matrix_grid = NULL;
    }

    GtkWidget *grid = gtk_grid_new();

    gtk_grid_set_row_spacing(GTK_GRID(grid), 8);
    gtk_grid_set_column_spacing(GTK_GRID(grid), 10);
    gtk_grid_set_column_homogeneous(GTK_GRID(grid), FALSE);

    GtkWidget *corner_label = gtk_label_new("Alternative / State");
    gtk_grid_attach(GTK_GRID(grid), corner_label, 0, 0, 1, 1);

    for (int j = 0; j < states; j++) {
        GtkWidget *state_entry = gtk_entry_new();
        gchar *placeholder = g_strdup_printf("State %d", j + 1);

        gtk_entry_set_placeholder_text(
            GTK_ENTRY(state_entry), placeholder
        );

        g_free(placeholder);

        gtk_entry_set_width_chars(GTK_ENTRY(state_entry), 12);

        gtk_grid_attach(
            GTK_GRID(grid), state_entry, j + 1, 0, 1, 1
        );
    }

    for (int i = 0; i < alternatives; i++) {
        GtkWidget *alternative_entry = gtk_entry_new();
        gchar *placeholder = g_strdup_printf("Alternative %d", i + 1);

        gtk_entry_set_placeholder_text(
            GTK_ENTRY(alternative_entry), placeholder
        );

        g_free(placeholder);

        gtk_entry_set_width_chars(GTK_ENTRY(alternative_entry), 16);

        gtk_grid_attach(
            GTK_GRID(grid), alternative_entry, 0, i + 1, 1, 1
        );

        for (int j = 0; j < states; j++) {
            GtkWidget *payoff_entry = gtk_entry_new();

            gtk_entry_set_placeholder_text(
                GTK_ENTRY(payoff_entry), "Payoff"
            );

            gtk_entry_set_width_chars(GTK_ENTRY(payoff_entry), 12);

            gtk_grid_attach(
                GTK_GRID(grid), payoff_entry, j + 1, i + 1, 1, 1
            );
        }
    }

    inputs->matrix_grid = grid;

    gtk_box_pack_start(
        GTK_BOX(inputs->main_box), grid, FALSE, FALSE, 0
    );

    gtk_widget_show_all(grid);

}





void on_maximax_clicked(GtkButton *button, gpointer data)
{
    (void)button;

    MatrixInputs *inputs = (MatrixInputs *)data;
    PayoffMatrix *matrix = inputs->matrix;

    if (matrix == NULL || inputs->matrix_grid == NULL) {
        GtkWidget *dialog = gtk_message_dialog_new(
            NULL,
            GTK_DIALOG_MODAL,
            GTK_MESSAGE_WARNING,
            GTK_BUTTONS_OK,
            "Create a matrix first."
        );

        gtk_dialog_run(GTK_DIALOG(dialog));
        gtk_widget_destroy(dialog);
        return;
    }

    for (int i = 0; i < matrix->rows; i++) {
        GtkWidget *entry = gtk_grid_get_child_at(
            GTK_GRID(inputs->matrix_grid), 0, i + 1
        );

        const gchar *name = gtk_entry_get_text(GTK_ENTRY(entry));

        if (*name == '\0' || !set_alternative(matrix, i, name)) {
            GtkWidget *dialog = gtk_message_dialog_new(
                NULL, GTK_DIALOG_MODAL, GTK_MESSAGE_ERROR,
                GTK_BUTTONS_OK, "Invalid alternative name."
            );

            gtk_dialog_run(GTK_DIALOG(dialog));
            gtk_widget_destroy(dialog);
            return;
        }
    }

    for (int j = 0; j < matrix->cols; j++) {
        GtkWidget *entry = gtk_grid_get_child_at(
            GTK_GRID(inputs->matrix_grid), j + 1, 0
        );

        const gchar *name = gtk_entry_get_text(GTK_ENTRY(entry));

        if (*name == '\0' || !set_state(matrix, j, name)) {
            GtkWidget *dialog = gtk_message_dialog_new(
                NULL, GTK_DIALOG_MODAL, GTK_MESSAGE_ERROR,
                GTK_BUTTONS_OK, "Invalid state name."
            );

            gtk_dialog_run(GTK_DIALOG(dialog));
            gtk_widget_destroy(dialog);
            return;
        }
    }

    for (int i = 0; i < matrix->rows; i++) {
        for (int j = 0; j < matrix->cols; j++) {
            GtkWidget *entry = gtk_grid_get_child_at(
                GTK_GRID(inputs->matrix_grid), j + 1, i + 1
            );

            const gchar *text = gtk_entry_get_text(GTK_ENTRY(entry));
            double payoff;

            if (!parse_double(text, &payoff)) {
                GtkWidget *dialog = gtk_message_dialog_new(
                    NULL, GTK_DIALOG_MODAL, GTK_MESSAGE_ERROR,
                    GTK_BUTTONS_OK, "Invalid payoff value."
                );

                gtk_message_dialog_format_secondary_text(
                    GTK_MESSAGE_DIALOG(dialog),
                    "Check the payoff for alternative %d, state %d.",
                    i + 1, j + 1
                );

                gtk_dialog_run(GTK_DIALOG(dialog));
                gtk_widget_destroy(dialog);
                return;
            }

            matrix->values[i * matrix->cols + j] = payoff;
        }
    }

    double best_payoff;

    int best_alternative = maximax(matrix, &best_payoff);

    if (best_alternative < 0) {
        return;
    }

    GtkWidget *dialog = gtk_message_dialog_new(
        NULL,
        GTK_DIALOG_MODAL,
        GTK_MESSAGE_INFO,
        GTK_BUTTONS_OK,
        "Maximax Result"
    );

    gtk_message_dialog_format_secondary_text(
        GTK_MESSAGE_DIALOG(dialog),
        "Selected alternative: %s\nBest possible payoff: %.2f",
        matrix->alternatives[best_alternative],
        best_payoff
    );

    gtk_dialog_run(GTK_DIALOG(dialog));
    gtk_widget_destroy(dialog);
}

int  main (int argc, char *argv[])

{
	gtk_init(&argc, &argv);

	GtkWidget *window = gtk_window_new(GTK_WINDOW_TOPLEVEL);

	gtk_window_set_title(GTK_WINDOW(window), "OR Decision Tools");
	gtk_window_set_default_size(GTK_WINDOW(window), 900, 600);
	gtk_window_set_position(GTK_WINDOW(window), GTK_WIN_POS_CENTER);
	GtkWidget *main_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 15);
	gtk_container_add(GTK_CONTAINER(window), main_box);
	GtkWidget *heading = gtk_label_new("OR Decision Tools");
	GtkWidget *config_grid = gtk_grid_new();

	gtk_grid_set_row_spacing(GTK_GRID(config_grid),10);
	gtk_grid_set_column_spacing(GTK_GRID(config_grid),15);
	gtk_box_pack_start(GTK_BOX(main_box), heading, FALSE, FALSE,0);
	gtk_box_pack_start(GTK_BOX(main_box), config_grid, FALSE,FALSE,0);
	GtkWidget *alternatives_label = gtk_label_new("Number of alternatives:");
	GtkWidget *alternatives_entry = gtk_entry_new();
	

	GtkWidget *states_label = gtk_label_new("Number of states:");
	GtkWidget *states_entry = gtk_entry_new();

	MatrixInputs inputs;
	inputs.alternatives_entry = alternatives_entry;
	inputs.states_entry = states_entry;
        inputs.main_box = main_box;
        inputs.matrix_grid = NULL;
        inputs.matrix = NULL;

	gtk_grid_attach(GTK_GRID(config_grid), alternatives_label, 0, 0, 1, 1);
	gtk_grid_attach(GTK_GRID(config_grid), alternatives_entry, 1, 0, 1, 1);

	gtk_grid_attach(GTK_GRID(config_grid), states_label, 0, 1, 1, 1);
	gtk_grid_attach(GTK_GRID(config_grid), states_entry, 1, 1, 1, 1);

	GtkWidget *create_button = gtk_button_new_with_label("Create Matrix");

	gtk_box_pack_start(GTK_BOX(main_box), create_button, FALSE, FALSE, 0);
	g_signal_connect(create_button, "clicked",
			                 G_CALLBACK(on_create_matrix_clicked),
					 &inputs);




	g_signal_connect(window, "destroy", G_CALLBACK(gtk_main_quit), NULL);


	GtkWidget *maximax_button =
    gtk_button_new_with_label("Calculate Maximax");

gtk_box_pack_start(
    GTK_BOX(main_box), maximax_button, FALSE, FALSE, 0
);

g_signal_connect(
    maximax_button, "clicked",
    G_CALLBACK(on_maximax_clicked), &inputs
);

gtk_widget_show_all(window);

	gtk_main();

	return 0;









}
