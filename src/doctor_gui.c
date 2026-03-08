#include <gtk/gtk.h>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#include "./../include/doctor.h"
#include "./../include/utils.h"


DoctorNode *doctorsHead = NULL;

static GtkWidget *doc_treeview;
static GtkListStore *doc_store;
static GtkTreeSelection *doc_selection;


const char *specializations[] = {
    "Cardiology",
    "Dermatology",
    "Neurology",
    "Pediatrics",
    "General",
    "Other"
};
#define SPECIALIZATION_COUNT (sizeof(specializations)/sizeof(specializations[0]))


int is_valid_phone(const char *phone)
{
    if (!phone || !*phone) return 0;
    int i = 0;
    if (phone[0] == '+') i = 1;
    for (; phone[i]; i++)
        if (!isdigit(phone[i])) return 0;
    return 1;
}




void refreshDoctorList()
{
    gtk_list_store_clear(doc_store);
    DoctorNode *curr = doctorsHead;

    while (curr)
    {
        GtkTreeIter iter;
        gtk_list_store_append(doc_store, &iter);
        gtk_list_store_set(doc_store, &iter,
                           0, curr->data.id,
                           1, curr->data.firstName,
                           2, curr->data.lastName,
                           3, curr->data.specialization,
                           4, curr->data.phone,
                           -1);
        curr = curr->next;
    }
}


void searchDoctors(const char *query)
{
    if (!query || strlen(query) == 0) {
        refreshDoctorList();
        return;
    }

    gtk_list_store_clear(doc_store);
    DoctorNode *curr = doctorsHead;

    while (curr)
    {
        if (strcasestr_win(curr->data.firstName, query) ||
            strcasestr_win(curr->data.lastName, query)  ||
            strcasestr_win(curr->data.specialization, query))
        {
            GtkTreeIter iter;
            gtk_list_store_append(doc_store, &iter);
            gtk_list_store_set(doc_store, &iter,
                               0, curr->data.id,
                               1, curr->data.firstName,
                               2, curr->data.lastName,
                               3, curr->data.specialization,
                               4, curr->data.phone,
                               -1);
        }
        curr = curr->next;
    }
}


static void on_search_changed(GtkEntry *entry, gpointer user_data)
{
    const char *text = gtk_entry_get_text(entry);
    searchDoctors(text);
}


void doctor_on_delete_clicked(GtkButton *button, gpointer user_data)
{
    GtkTreeIter iter;
    GtkTreeModel *model;

    if (!gtk_tree_selection_get_selected(doc_selection, &model, &iter))
        return;

    int id;
    gtk_tree_model_get(model, &iter, 0, &id, -1);

    GtkWidget *dialog = gtk_message_dialog_new(
        NULL,
        GTK_DIALOG_MODAL,
        GTK_MESSAGE_WARNING,
        GTK_BUTTONS_YES_NO,
        "Are you sure you want to delete this doctor?");
    int response = gtk_dialog_run(GTK_DIALOG(dialog));
    gtk_widget_destroy(dialog);
    if (response != GTK_RESPONSE_YES) return;

    deleteDoctorById(&doctorsHead, id);
    saveDoctors(doctorsHead);
    refreshDoctorList();
}


void doctor_on_edit_clicked(GtkButton *button, gpointer user_data)
{
    GtkTreeIter iter;
    GtkTreeModel *model;

    if (!gtk_tree_selection_get_selected(doc_selection, &model, &iter))
        return;

    int id;
    gtk_tree_model_get(model, &iter, 0, &id, -1);

    DoctorNode *node = findDoctorById(doctorsHead, id);
    if (!node) return;

    GtkWidget *dialog = gtk_dialog_new_with_buttons(
        "Edit Doctor",
        NULL,
        GTK_DIALOG_MODAL,
        "_OK", GTK_RESPONSE_OK,
        "_Cancel", GTK_RESPONSE_CANCEL,
        NULL);

    GtkWidget *content = gtk_dialog_get_content_area(GTK_DIALOG(dialog));
    GtkWidget *grid = gtk_grid_new();
    gtk_container_add(GTK_CONTAINER(content), grid);

    GtkWidget *firstNameEntry = gtk_entry_new();
    gtk_entry_set_text(GTK_ENTRY(firstNameEntry), node->data.firstName);

    GtkWidget *lastNameEntry = gtk_entry_new();
    gtk_entry_set_text(GTK_ENTRY(lastNameEntry), node->data.lastName);

    GtkWidget *specCombo = gtk_combo_box_text_new();
    int activeIndex = 0;
    for (int i = 0; i < SPECIALIZATION_COUNT; i++)
    {
        gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(specCombo), specializations[i]);
        if (strcmp(specializations[i], node->data.specialization) == 0)
            activeIndex = i;
    }
    gtk_combo_box_set_active(GTK_COMBO_BOX(specCombo), activeIndex);

    GtkWidget *phoneEntry = gtk_entry_new();
    gtk_entry_set_text(GTK_ENTRY(phoneEntry), node->data.phone);

    gtk_grid_attach(GTK_GRID(grid), gtk_label_new("First Name:"), 0, 0, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), firstNameEntry, 1, 0, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), gtk_label_new("Last Name:"), 0, 1, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), lastNameEntry, 1, 1, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), gtk_label_new("Specialization:"), 0, 2, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), specCombo, 1, 2, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), gtk_label_new("Phone:"), 0, 3, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), phoneEntry, 1, 3, 1, 1);

    gtk_widget_show_all(dialog);

    if (gtk_dialog_run(GTK_DIALOG(dialog)) == GTK_RESPONSE_OK)
    {
        const char *first = gtk_entry_get_text(GTK_ENTRY(firstNameEntry));
        const char *last  = gtk_entry_get_text(GTK_ENTRY(lastNameEntry));
        const char *spec  = gtk_combo_box_text_get_active_text(GTK_COMBO_BOX_TEXT(specCombo));
        const char *phone = gtk_entry_get_text(GTK_ENTRY(phoneEntry));

        if (!is_valid_phone(phone))
        {
            GtkWidget *dlg = gtk_message_dialog_new(NULL, GTK_DIALOG_MODAL, GTK_MESSAGE_ERROR,
                                                    GTK_BUTTONS_OK, "Phone number is invalid!");
            gtk_dialog_run(GTK_DIALOG(dlg));
            gtk_widget_destroy(dlg);
        }
        else
        {
            strncpy(node->data.firstName, first, sizeof(node->data.firstName));
            strncpy(node->data.lastName, last, sizeof(node->data.lastName));
            strncpy(node->data.specialization, spec, sizeof(node->data.specialization));
            strncpy(node->data.phone, phone, sizeof(node->data.phone));

            saveDoctors(doctorsHead);
            refreshDoctorList();
        }
    }

    gtk_widget_destroy(dialog);
}


void doctor_on_add_clicked(GtkButton *button, gpointer user_data)
{
    GtkWidget **entries = (GtkWidget **)user_data;

    const gchar *first = gtk_entry_get_text(GTK_ENTRY(entries[0]));
    const gchar *last  = gtk_entry_get_text(GTK_ENTRY(entries[1]));
    const gchar *spec  = gtk_combo_box_text_get_active_text(GTK_COMBO_BOX_TEXT(entries[2]));
    const gchar *phone = gtk_entry_get_text(GTK_ENTRY(entries[3]));

    if (!spec) spec = "Other";

    if (!is_valid_phone(phone))
    {
        GtkWidget *dlg = gtk_message_dialog_new(NULL, GTK_DIALOG_MODAL, GTK_MESSAGE_ERROR,
                                                GTK_BUTTONS_OK, "Invalid phone number");
        gtk_dialog_run(GTK_DIALOG(dlg));
        gtk_widget_destroy(dlg);
        return;
    }

    Doctor d;
    d.id = generateId();
    strncpy(d.firstName, first, sizeof(d.firstName));
    strncpy(d.lastName, last, sizeof(d.lastName));
    strncpy(d.specialization, spec, sizeof(d.specialization));
    strncpy(d.phone, phone, sizeof(d.phone));

    appendDoctor(&doctorsHead, d);

    saveDoctors(doctorsHead);
    refreshDoctorList();

    gtk_entry_set_text(GTK_ENTRY(entries[0]), "");
    gtk_entry_set_text(GTK_ENTRY(entries[1]), "");
    gtk_combo_box_set_active(GTK_COMBO_BOX(entries[2]), 0);
    gtk_entry_set_text(GTK_ENTRY(entries[3]), "");
}


void open_doctor_window()
{
    doctorsHead = loadDoctors();

    GtkWidget *window = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(window), "Doctor Management");
    gtk_window_set_default_size(GTK_WINDOW(window), 800, 500);

    GtkWidget *vbox = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);

    GtkWidget *first = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(first), "First Name");

    GtkWidget *last = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(last), "Last Name");

    GtkWidget *specCombo = gtk_combo_box_text_new();
    for (int i = 0; i < SPECIALIZATION_COUNT; i++)
        gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(specCombo), specializations[i]);
    gtk_combo_box_set_active(GTK_COMBO_BOX(specCombo), 0);

    GtkWidget *phone = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(phone), "Phone");

    GtkWidget *grid = gtk_grid_new();
    gtk_grid_attach(GTK_GRID(grid), first, 0, 0, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), last, 1, 0, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), specCombo, 0, 1, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), phone, 1, 1, 1, 1);

    gtk_box_pack_start(GTK_BOX(vbox), grid, FALSE, FALSE, 5);

    GtkWidget *addBtn = gtk_button_new_with_label("Add Doctor");
    gtk_box_pack_start(GTK_BOX(vbox), addBtn, FALSE, FALSE, 5);

    GtkWidget **entries = g_new(GtkWidget *, 4);
    entries[0] = first;
    entries[1] = last;
    entries[2] = specCombo;
    entries[3] = phone;

    g_signal_connect(addBtn, "clicked", G_CALLBACK(doctor_on_add_clicked), entries);


    GtkWidget *searchEntry = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(searchEntry), "Search by First name or Last name or specialization...");
    gtk_box_pack_start(GTK_BOX(vbox), searchEntry, FALSE, FALSE, 5);
    g_signal_connect(searchEntry, "changed", G_CALLBACK(on_search_changed), NULL);

    doc_store = gtk_list_store_new(5, G_TYPE_INT, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING);
    doc_treeview = gtk_tree_view_new_with_model(GTK_TREE_MODEL(doc_store));

    GtkCellRenderer *renderer = gtk_cell_renderer_text_new();
    gtk_tree_view_insert_column_with_attributes(GTK_TREE_VIEW(doc_treeview), -1, "ID", renderer, "text", 0, NULL);
    gtk_tree_view_insert_column_with_attributes(GTK_TREE_VIEW(doc_treeview), -1, "First Name", renderer, "text", 1, NULL);
    gtk_tree_view_insert_column_with_attributes(GTK_TREE_VIEW(doc_treeview), -1, "Last Name", renderer, "text", 2, NULL);
    gtk_tree_view_insert_column_with_attributes(GTK_TREE_VIEW(doc_treeview), -1, "Specialization", renderer, "text", 3, NULL);
    gtk_tree_view_insert_column_with_attributes(GTK_TREE_VIEW(doc_treeview), -1, "Phone", renderer, "text", 4, NULL);

    gtk_box_pack_start(GTK_BOX(vbox), doc_treeview, TRUE, TRUE, 5);

    GtkWidget *hbox = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 5);
    GtkWidget *editBtn = gtk_button_new_with_label("Edit Selected");
    GtkWidget *delBtn  = gtk_button_new_with_label("Delete Selected");

    gtk_box_pack_start(GTK_BOX(hbox), editBtn, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(hbox), delBtn, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(vbox), hbox, FALSE, FALSE, 5);

    doc_selection = gtk_tree_view_get_selection(GTK_TREE_VIEW(doc_treeview));
    g_signal_connect(editBtn, "clicked", G_CALLBACK(doctor_on_edit_clicked), NULL);
    g_signal_connect(delBtn, "clicked", G_CALLBACK(doctor_on_delete_clicked), NULL);

    gtk_container_add(GTK_CONTAINER(window), vbox);

    refreshDoctorList();
    gtk_widget_show_all(window);
}
