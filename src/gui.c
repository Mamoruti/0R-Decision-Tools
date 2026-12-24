#include <gtk/gtk.h>



typedef struct {
	    GtkWidget *alternatives_entry;
	        GtkWidget *states_entry;
} MatrixInputs;






void on_create_matrix_clicked(GtkButton *button, gpointer data)
{
	(void)button;

	MatrixInputs *inputs = (MatrixInputs *)data;

	const gchar *alternatives =
		    gtk_entry_get_text(GTK_ENTRY(inputs->alternatives_entry));

	const gchar *states =
		    gtk_entry_get_text(GTK_ENTRY(inputs->states_entry));

	g_print("Alternatives entered: %s\n", alternatives);
	g_print("States entered: %s\n", states);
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


	gtk_widget_show_all(window);

	gtk_main();

	return 0;









}
