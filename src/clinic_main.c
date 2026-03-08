#include <gtk/gtk.h>
#include "./../include/doctor_gui.h"
#include "./../include/patient_gui.h"
#include "./../include/appointment_gui.h"
#include "./../include/doctor.h"

int main(int argc, char *argv[])
{
    gtk_init(&argc, &argv);

    GtkWidget *window = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(window), "Clinic Management");
    gtk_window_set_default_size(GTK_WINDOW(window), 300, 150);
    g_signal_connect(window, "destroy", G_CALLBACK(gtk_main_quit), NULL);

    GtkWidget *vbox = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
    gtk_container_add(GTK_CONTAINER(window), vbox);

    GtkWidget *docBtn = gtk_button_new_with_label("Doctors");
    GtkWidget *patBtn = gtk_button_new_with_label("Patients");
    GtkWidget *appBtn = gtk_button_new_with_label("Appointments");

    gtk_box_pack_start(GTK_BOX(vbox), docBtn, TRUE, TRUE, 5);
    gtk_box_pack_start(GTK_BOX(vbox), patBtn, TRUE, TRUE, 5);
    gtk_box_pack_start(GTK_BOX(vbox), appBtn, TRUE, TRUE, 5);

    g_signal_connect(docBtn, "clicked", G_CALLBACK(open_doctor_window), NULL);
    g_signal_connect(patBtn, "clicked", G_CALLBACK(open_patient_window), NULL);
    g_signal_connect(appBtn, "clicked", G_CALLBACK(open_appointment_window), NULL);

    gtk_widget_show_all(window);
    gtk_main();

    return 0;
}
