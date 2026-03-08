#include <gtk/gtk.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/appointment.h"
#include "../include/doctor.h"
#include "../include/patient.h"
#include "../include/utils.h"

AppointmentNode *appt_head = NULL;
DoctorNode *doctor_head = NULL;
PatientNode *patient_head = NULL;

static GtkListStore *appt_store;
static GtkTreeSelection *appt_selection;
static GtkWidget *appt_treeview;

static GtkWidget *appt_doctorCombo;
static GtkWidget *appt_patientCombo;
static GtkWidget *appt_calendar;
static GtkWidget *appt_hourSpin;
static GtkWidget *appt_minSpin;

void appt_refresh_list()
{
    gtk_list_store_clear(appt_store);

    AppointmentNode *curr = appt_head;
    while (curr)
    {
        GtkTreeIter iter;

        DoctorNode *doc = findDoctorById(doctor_head, curr->data.doctorId);
        PatientNode *pat = findPatientById(patient_head, curr->data.patientId);

        const char *docName = doc ? doc->data.lastName : "Unknown";
        const char *patName = pat ? pat->data.lastName : "Unknown";

        gtk_list_store_append(appt_store, &iter);
        gtk_list_store_set(appt_store, &iter,
                           0, curr->data.id,
                           1, curr->data.doctorId,
                           2, docName,
                           3, curr->data.patientId,
                           4, patName,
                           5, curr->data.date,
                           6, curr->data.time,
                           -1);

        curr = curr->next;
    }
}

void appt_on_add_clicked(GtkButton *button, gpointer user_data)
{
    int dIndex = gtk_combo_box_get_active(GTK_COMBO_BOX(appt_doctorCombo));
    int pIndex = gtk_combo_box_get_active(GTK_COMBO_BOX(appt_patientCombo));
    if (dIndex == -1 || pIndex == -1)
        return;

    DoctorNode *doc = (DoctorNode *)getNodeByIndex(doctor_head, dIndex, 'D');

    PatientNode *pat = (PatientNode *)getNodeByIndex(patient_head, pIndex, 'P');

    if (!doc || !pat)
        return;

    Appointment a;
    a.id = generateId();
    a.doctorId = doc->data.id;
    a.patientId = pat->data.id;

    guint year, month, day;
    gtk_calendar_get_date(GTK_CALENDAR(appt_calendar), &year, &month, &day);
    sprintf(a.date, "%02d/%02d/%04d", day, month + 1, year);

    int hour = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(appt_hourSpin));
    int minute = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(appt_minSpin));
    sprintf(a.time, "%02d:%02d", hour, minute);

    appendAppointment(&appt_head, a);
    saveAppointmentsList(appt_head);
    appt_refresh_list();
}

void appt_on_delete_clicked(GtkButton *button, gpointer user_data)
{
    GtkTreeIter iter;
    GtkTreeModel *model;

    if (!gtk_tree_selection_get_selected(appt_selection, &model, &iter))
        return;

    int id;
    gtk_tree_model_get(model, &iter, 0, &id, -1);

    GtkWidget *confirm = gtk_message_dialog_new(
        NULL, GTK_DIALOG_MODAL, GTK_MESSAGE_WARNING,
        GTK_BUTTONS_YES_NO, "Delete this appointment?");
    int resp = gtk_dialog_run(GTK_DIALOG(confirm));
    gtk_widget_destroy(confirm);
    if (resp != GTK_RESPONSE_YES)
        return;

    deleteAppointmentById(&appt_head, id);
    saveAppointmentsList(appt_head);
    appt_refresh_list();
}

void appt_on_edit_clicked(GtkButton *button, gpointer user_data)
{
    GtkTreeIter iter;
    GtkTreeModel *model;

    if (!gtk_tree_selection_get_selected(appt_selection, &model, &iter))
        return;

    int id;
    gtk_tree_model_get(model, &iter, 0, &id, -1);

    AppointmentNode *node = findAppointmentById(appt_head, id);
    if (!node)
        return;

    GtkWidget *dialog = gtk_dialog_new_with_buttons(
        "Edit Appointment", NULL, GTK_DIALOG_MODAL,
        "_Save", GTK_RESPONSE_OK,
        "_Cancel", GTK_RESPONSE_CANCEL, NULL);

    GtkWidget *area = gtk_dialog_get_content_area(GTK_DIALOG(dialog));
    GtkWidget *grid = gtk_grid_new();
    gtk_container_add(GTK_CONTAINER(area), grid);

    GtkWidget *doctorCombo = gtk_combo_box_text_new();
    int selectedDoctorIndex = 0, i = 0;
    for (DoctorNode *d = doctor_head; d; d = d->next, i++)
    {
        char label[100];
        sprintf(label, "%d - Dr. %s %s", d->data.id, d->data.firstName, d->data.lastName);
        gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(doctorCombo), label);
        if (d->data.id == node->data.doctorId)
            selectedDoctorIndex = i;
    }
    gtk_combo_box_set_active(GTK_COMBO_BOX(doctorCombo), selectedDoctorIndex);

    GtkWidget *patientCombo = gtk_combo_box_text_new();
    int selectedPatientIndex = 0;
    i = 0;
    for (PatientNode *p = patient_head; p; p = p->next, i++)
    {
        char label[100];
        sprintf(label, "%d - %s %s", p->data.id, p->data.firstName, p->data.lastName);
        gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(patientCombo), label);
        if (p->data.id == node->data.patientId)
            selectedPatientIndex = i;
    }
    gtk_combo_box_set_active(GTK_COMBO_BOX(patientCombo), selectedPatientIndex);

    GtkWidget *calendar = gtk_calendar_new();
    int d, m, y;
    sscanf(node->data.date, "%d/%d/%d", &d, &m, &y);
    gtk_calendar_select_month(GTK_CALENDAR(calendar), m - 1, y);
    gtk_calendar_select_day(GTK_CALENDAR(calendar), d);

    int hh, mm;
    sscanf(node->data.time, "%d:%d", &hh, &mm);
    GtkWidget *hourSpin = gtk_spin_button_new_with_range(0, 23, 1);
    GtkWidget *minSpin = gtk_spin_button_new_with_range(0, 59, 1);
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(hourSpin), hh);
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(minSpin), mm);

    gtk_grid_attach(GTK_GRID(grid), gtk_label_new("Doctor:"), 0, 0, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), doctorCombo, 1, 0, 2, 1);
    gtk_grid_attach(GTK_GRID(grid), gtk_label_new("Patient:"), 0, 1, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), patientCombo, 1, 1, 2, 1);
    gtk_grid_attach(GTK_GRID(grid), gtk_label_new("Date:"), 0, 2, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), calendar, 1, 2, 2, 1);
    gtk_grid_attach(GTK_GRID(grid), gtk_label_new("Time:"), 0, 3, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), hourSpin, 1, 3, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), minSpin, 2, 3, 1, 1);

    gtk_widget_show_all(dialog);

    if (gtk_dialog_run(GTK_DIALOG(dialog)) == GTK_RESPONSE_OK)
    {
        int dIndex = gtk_combo_box_get_active(GTK_COMBO_BOX(doctorCombo));
        int pIndex = gtk_combo_box_get_active(GTK_COMBO_BOX(patientCombo));
        if (dIndex == -1 || pIndex == -1)
        {
            gtk_widget_destroy(dialog);
            return;
        }

        DoctorNode *doc = (DoctorNode *)getNodeByIndex(doctor_head, dIndex, 'D');
        PatientNode *pat = (PatientNode *)getNodeByIndex(patient_head, pIndex, 'P');
        if (!doc || !pat)
        {
            gtk_widget_destroy(dialog);
            return;
        }

        node->data.doctorId = doc->data.id;
        node->data.patientId = pat->data.id;

        guint year, month, day;
        gtk_calendar_get_date(GTK_CALENDAR(calendar), &year, &month, &day);
        sprintf(node->data.date, "%02d/%02d/%04d", day, month + 1, year);

        int hour = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(hourSpin));
        int minute = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(minSpin));
        sprintf(node->data.time, "%02d:%02d", hour, minute);

        saveAppointmentsList(appt_head);
        appt_refresh_list();
    }

    gtk_widget_destroy(dialog);
}

GtkWidget *create_appointment_page()
{
    appt_head = loadAppointmentsList();
    doctor_head = loadDoctorsList();
    patient_head = loadPatientsList();

    GtkWidget *vbox = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);

    appt_doctorCombo = gtk_combo_box_text_new();
    int i = 0;
    for (DoctorNode *d = doctor_head; d; d = d->next, i++)
    {
        char label[100];
        sprintf(label, "%d - Dr. %s %s", d->data.id, d->data.firstName, d->data.lastName);
        gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(appt_doctorCombo), label);
    }

    appt_patientCombo = gtk_combo_box_text_new();
    for (PatientNode *p = patient_head; p; p = p->next)
    {
        char label[100];
        sprintf(label, "%d - %s %s", p->data.id, p->data.firstName, p->data.lastName);
        gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(appt_patientCombo), label);
    }

    appt_calendar = gtk_calendar_new();
    appt_hourSpin = gtk_spin_button_new_with_range(0, 23, 1);
    appt_minSpin = gtk_spin_button_new_with_range(0, 59, 1);

    GtkWidget *grid = gtk_grid_new();
    gtk_grid_attach(GTK_GRID(grid), gtk_label_new("Doctor:"), 0, 0, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), appt_doctorCombo, 1, 0, 2, 1);
    gtk_grid_attach(GTK_GRID(grid), gtk_label_new("Patient:"), 0, 1, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), appt_patientCombo, 1, 1, 2, 1);
    gtk_grid_attach(GTK_GRID(grid), gtk_label_new("Date:"), 0, 2, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), appt_calendar, 1, 2, 2, 1);
    gtk_grid_attach(GTK_GRID(grid), gtk_label_new("Time:"), 0, 3, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), appt_hourSpin, 1, 3, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), appt_minSpin, 2, 3, 1, 1);

    gtk_box_pack_start(GTK_BOX(vbox), grid, FALSE, FALSE, 5);

    GtkWidget *addBtn = gtk_button_new_with_label("Add Appointment");
    gtk_box_pack_start(GTK_BOX(vbox), addBtn, FALSE, FALSE, 5);
    g_signal_connect(addBtn, "clicked", G_CALLBACK(appt_on_add_clicked), NULL);

    appt_store = gtk_list_store_new(7,
                                    G_TYPE_INT,
                                    G_TYPE_INT,
                                    G_TYPE_STRING,
                                    G_TYPE_INT,
                                    G_TYPE_STRING,
                                    G_TYPE_STRING,
                                    G_TYPE_STRING);
    appt_treeview = gtk_tree_view_new_with_model(GTK_TREE_MODEL(appt_store));
    GtkCellRenderer *renderer = gtk_cell_renderer_text_new();
    gtk_tree_view_insert_column_with_attributes(GTK_TREE_VIEW(appt_treeview), -1, "ID", renderer, "text", 0, NULL);
    gtk_tree_view_insert_column_with_attributes(GTK_TREE_VIEW(appt_treeview), -1, "Doctor ID", renderer, "text", 1, NULL);
    gtk_tree_view_insert_column_with_attributes(GTK_TREE_VIEW(appt_treeview), -1, "Doctor", renderer, "text", 2, NULL);
    gtk_tree_view_insert_column_with_attributes(GTK_TREE_VIEW(appt_treeview), -1, "Patient ID", renderer, "text", 3, NULL);
    gtk_tree_view_insert_column_with_attributes(GTK_TREE_VIEW(appt_treeview), -1, "Patient", renderer, "text", 4, NULL);
    gtk_tree_view_insert_column_with_attributes(GTK_TREE_VIEW(appt_treeview), -1, "Date", renderer, "text", 5, NULL);
    gtk_tree_view_insert_column_with_attributes(GTK_TREE_VIEW(appt_treeview), -1, "Time", renderer, "text", 6, NULL);

    gtk_box_pack_start(GTK_BOX(vbox), appt_treeview, TRUE, TRUE, 5);

    GtkWidget *hbox = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 5);
    GtkWidget *editBtn = gtk_button_new_with_label("Edit Selected");
    GtkWidget *delBtn = gtk_button_new_with_label("Delete Selected");

    gtk_box_pack_start(GTK_BOX(hbox), editBtn, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(hbox), delBtn, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(vbox), hbox, FALSE, FALSE, 5);

    appt_selection = gtk_tree_view_get_selection(GTK_TREE_VIEW(appt_treeview));
    g_signal_connect(editBtn, "clicked", G_CALLBACK(appt_on_edit_clicked), NULL);
    g_signal_connect(delBtn, "clicked", G_CALLBACK(appt_on_delete_clicked), NULL);

    appt_refresh_list();
    return vbox;
}

void open_appointment_window()
{
    GtkWidget *window = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(window), "Appointment Management");
    gtk_window_set_default_size(GTK_WINDOW(window), 800, 500);

    GtkWidget *page = create_appointment_page();
    gtk_container_add(GTK_CONTAINER(window), page);
    gtk_widget_show_all(window);
}
