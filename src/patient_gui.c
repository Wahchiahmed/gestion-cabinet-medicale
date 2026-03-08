#include <gtk/gtk.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "./../include/patient.h"
#include "./../include/utils.h"


PatientNode *patientsHead = NULL;

static GtkWidget *treeview;
static GtkListStore *store;
static GtkTreeSelection *selection;

static GtkWidget *parent_window = NULL;   


void refreshPatientList()
{
    gtk_list_store_clear(store);

    PatientNode *curr = patientsHead;
    while (curr)
    {
        GtkTreeIter iter;
        gtk_list_store_append(store, &iter);
        gtk_list_store_set(store, &iter,
                           0, curr->data.id,
                           1, curr->data.firstName,
                           2, curr->data.lastName,
                           3, curr->data.phone,
                           4, curr->data.age,
                           -1);
        curr = curr->next;
    }
}


void searchPatients(const char *query)
{
    if (!query || strlen(query) == 0) {
        refreshPatientList();
        return;
    }

    gtk_list_store_clear(store);

    PatientNode *curr = patientsHead;
    while (curr)
    {
        if (strcasestr_win(curr->data.firstName, query) ||
            strcasestr_win(curr->data.lastName, query)  ||
            strcasestr_win(curr->data.phone, query))
        {
            GtkTreeIter iter;
            gtk_list_store_append(store, &iter);
            gtk_list_store_set(store, &iter,
                               0, curr->data.id,
                               1, curr->data.firstName,
                               2, curr->data.lastName,
                               3, curr->data.phone,
                               4, curr->data.age,
                               -1);
        }
        curr = curr->next;
    }
}

static void on_search_changed(GtkEntry *entry, gpointer user_data)
{
    const char *text = gtk_entry_get_text(entry);
    searchPatients(text);
}


void patient_on_add_clicked(GtkButton *button, gpointer user_data)
{
    GtkWidget **entries = (GtkWidget **)user_data;

    Patient p;
    p.id = generateId();
    strncpy(p.firstName, gtk_entry_get_text(GTK_ENTRY(entries[0])), sizeof(p.firstName));
    strncpy(p.lastName,  gtk_entry_get_text(GTK_ENTRY(entries[1])), sizeof(p.lastName));
    strncpy(p.phone,     gtk_entry_get_text(GTK_ENTRY(entries[2])), sizeof(p.phone));
    p.age = atoi(gtk_entry_get_text(GTK_ENTRY(entries[3])));

    appendPatient(&patientsHead, p);
    savePatients(patientsHead);
    refreshPatientList();

    gtk_entry_set_text(GTK_ENTRY(entries[0]), "");
    gtk_entry_set_text(GTK_ENTRY(entries[1]), "");
    gtk_entry_set_text(GTK_ENTRY(entries[2]), "");
    gtk_entry_set_text(GTK_ENTRY(entries[3]), "");
}


void patient_on_delete_clicked(GtkButton *button, gpointer user_data)
{
    GtkTreeIter iter;
    GtkTreeModel *model;

    if (!gtk_tree_selection_get_selected(selection, &model, &iter))
        return;

    int id;
    gtk_tree_model_get(model, &iter, 0, &id, -1);

    deletePatientById(&patientsHead, id);

    savePatients(patientsHead);
    refreshPatientList();
}


void patient_on_edit_clicked(GtkButton *button, gpointer user_data)
{
    GtkTreeIter iter;
    GtkTreeModel *model;

    if (!gtk_tree_selection_get_selected(selection, &model, &iter))
        return;

    int id;
    gtk_tree_model_get(model, &iter, 0, &id, -1);

    PatientNode *node = findPatientById(patientsHead, id);
    if (!node) return;

    GtkWidget *dialog = gtk_dialog_new_with_buttons(
        "Edit Patient",
        GTK_WINDOW(parent_window),
        GTK_DIALOG_MODAL,
        "_OK", GTK_RESPONSE_OK,
        "_Cancel", GTK_RESPONSE_CANCEL,
        NULL);

    GtkWidget *area = gtk_dialog_get_content_area(GTK_DIALOG(dialog));
    GtkWidget *grid = gtk_grid_new();
    gtk_container_add(GTK_CONTAINER(area), grid);

    GtkWidget *firstEntry = gtk_entry_new();
    gtk_entry_set_text(GTK_ENTRY(firstEntry), node->data.firstName);

    GtkWidget *lastEntry = gtk_entry_new();
    gtk_entry_set_text(GTK_ENTRY(lastEntry), node->data.lastName);

    GtkWidget *phoneEntry = gtk_entry_new();
    gtk_entry_set_text(GTK_ENTRY(phoneEntry), node->data.phone);

    GtkWidget *ageEntry = gtk_entry_new();
    char ageBuf[10];
    sprintf(ageBuf, "%d", node->data.age);
    gtk_entry_set_text(GTK_ENTRY(ageEntry), ageBuf);

    gtk_grid_attach(GTK_GRID(grid), gtk_label_new("First Name:"), 0, 0, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), firstEntry, 1, 0, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), gtk_label_new("Last Name:"), 0, 1, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), lastEntry, 1, 1, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), gtk_label_new("Phone:"), 0, 2, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), phoneEntry, 1, 2, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), gtk_label_new("Age:"), 0, 3, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), ageEntry, 1, 3, 1, 1);

    gtk_widget_show_all(dialog);

    if (gtk_dialog_run(GTK_DIALOG(dialog)) == GTK_RESPONSE_OK)
    {
        strncpy(node->data.firstName, gtk_entry_get_text(GTK_ENTRY(firstEntry)), sizeof(node->data.firstName));
        strncpy(node->data.lastName,  gtk_entry_get_text(GTK_ENTRY(lastEntry)), sizeof(node->data.lastName));
        strncpy(node->data.phone,     gtk_entry_get_text(GTK_ENTRY(phoneEntry)), sizeof(node->data.phone));
        node->data.age = atoi(gtk_entry_get_text(GTK_ENTRY(ageEntry)));

        savePatients(patientsHead);
        refreshPatientList();
    }

    gtk_widget_destroy(dialog);
}


GtkWidget *create_patient_page(GtkWidget *parent)
{
    parent_window = parent;

    patientsHead = loadPatientsList();

    GtkWidget *vbox = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);

    GtkWidget *first = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(first), "First Name");

    GtkWidget *last = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(last), "Last Name");

    GtkWidget *phone = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(phone), "Phone");

    GtkWidget *age = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(age), "Age");

    GtkWidget *grid = gtk_grid_new();
    gtk_grid_attach(GTK_GRID(grid), first, 0, 0, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), last, 1, 0, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), phone, 0, 1, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), age, 1, 1, 1, 1);

    gtk_box_pack_start(GTK_BOX(vbox), grid, FALSE, FALSE, 5);

    GtkWidget **entries = g_new(GtkWidget *, 4);
    entries[0] = first;
    entries[1] = last;
    entries[2] = phone;
    entries[3] = age;

    GtkWidget *addBtn = gtk_button_new_with_label("Add");
    GtkWidget *editBtn = gtk_button_new_with_label("Edit");
    GtkWidget *delBtn = gtk_button_new_with_label("Delete");

    GtkWidget *hbox = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 5);
    gtk_box_pack_start(GTK_BOX(hbox), addBtn, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(hbox), editBtn, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(hbox), delBtn, TRUE, TRUE, 0);

    gtk_box_pack_start(GTK_BOX(vbox), hbox, FALSE, FALSE, 5);

    
    GtkWidget *searchEntry = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(searchEntry), "Search by name or phone...");
    gtk_box_pack_start(GTK_BOX(vbox), searchEntry, FALSE, FALSE, 5);
    g_signal_connect(searchEntry, "changed", G_CALLBACK(on_search_changed), NULL);

   
    store = gtk_list_store_new(5, G_TYPE_INT, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_INT);
    treeview = gtk_tree_view_new_with_model(GTK_TREE_MODEL(store));

    GtkCellRenderer *r = gtk_cell_renderer_text_new();
    gtk_tree_view_insert_column_with_attributes(GTK_TREE_VIEW(treeview), -1, "ID", r, "text", 0, NULL);
    gtk_tree_view_insert_column_with_attributes(GTK_TREE_VIEW(treeview), -1, "First Name", r, "text", 1, NULL);
    gtk_tree_view_insert_column_with_attributes(GTK_TREE_VIEW(treeview), -1, "Last Name", r, "text", 2, NULL);
    gtk_tree_view_insert_column_with_attributes(GTK_TREE_VIEW(treeview), -1, "Phone", r, "text", 3, NULL);
    gtk_tree_view_insert_column_with_attributes(GTK_TREE_VIEW(treeview), -1, "Age", r, "text", 4, NULL);

    gtk_box_pack_start(GTK_BOX(vbox), treeview, TRUE, TRUE, 5);

    selection = gtk_tree_view_get_selection(GTK_TREE_VIEW(treeview));

    g_signal_connect(addBtn, "clicked", G_CALLBACK(patient_on_add_clicked), entries);
    g_signal_connect(editBtn, "clicked", G_CALLBACK(patient_on_edit_clicked), NULL);
    g_signal_connect(delBtn, "clicked", G_CALLBACK(patient_on_delete_clicked), NULL);

    refreshPatientList();
    return vbox;
}


void open_patient_window()
{
    GtkWidget *window = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(window), "Patient Management");
    gtk_window_set_default_size(GTK_WINDOW(window), 700, 400);

    GtkWidget *page = create_patient_page(window);
    gtk_container_add(GTK_CONTAINER(window), page);

    gtk_widget_show_all(window);
}
