#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "./../include/doctor.h"
#include "./../include/utils.h"

#define FILE_DOCTORS "./../data/doctors.txt"

void appendDoctor(DoctorNode **head, Doctor d)
{
    DoctorNode *node = malloc(sizeof(DoctorNode));
    node->data = d;
    node->next = NULL;

    if (*head == NULL)
    {
        *head = node;
        return;
    }

    DoctorNode *curr = *head;
    while (curr->next != NULL)
        curr = curr->next;

    curr->next = node;
}

DoctorNode *loadDoctors()
{
    FILE *file = fopen(FILE_DOCTORS, "r");
    if (!file)
        return NULL;

    DoctorNode *head = NULL;
    DoctorNode *tail = NULL;
    Doctor temp;

    while (fscanf(file, "%d %49s %49s %49s %19s",
                  &temp.id,
                  temp.firstName,
                  temp.lastName,
                  temp.specialization,
                  temp.phone) == 5)
    {

        DoctorNode *node = malloc(sizeof(DoctorNode));
        node->data = temp;
        node->next = NULL;

        if (!head)
            head = node;
        else
            tail->next = node;

        tail = node;
    }

    fclose(file);
    return head;
}

void saveDoctors(DoctorNode *head)
{
    FILE *file = fopen(FILE_DOCTORS, "w");
    if (!file)
        return;

    DoctorNode *current = head;
    while (current)
    {
        fprintf(file, "%d %s %s %s %s\n",
                current->data.id,
                current->data.firstName,
                current->data.lastName,
                current->data.specialization,
                current->data.phone);
        current = current->next;
    }

    fclose(file);
}

void addDoctor(DoctorNode **head)
{
    DoctorNode *node = malloc(sizeof(DoctorNode));
    node->data.id = generateId();

    printf("Enter first name: ");
    scanf("%49s", node->data.firstName);
    clearInput();
    printf("Enter last name: ");
    scanf("%49s", node->data.lastName);
    clearInput();
    printf("Enter specialization: ");
    scanf("%49s", node->data.specialization);
    clearInput();
    printf("Enter phone: ");
    scanf("%19s", node->data.phone);
    clearInput();

    node->next = *head;
    *head = node;

    saveDoctors(*head);
    printf("Doctor added successfully.\n");
}

void listDoctors(DoctorNode *head)
{
    if (!head)
    {
        printf("No doctors.\n");
        return;
    }
    printf("ID\tFirst\tLast\tSpecialization\tPhone\n");
    printf("----------------------------------------\n");
    DoctorNode *curr = head;
    while (curr)
    {
        printf("%d\t%s\t%s\t%s\t%s\n",
               curr->data.id,
               curr->data.firstName,
               curr->data.lastName,
               curr->data.specialization,
               curr->data.phone);
        curr = curr->next;
    }
}

DoctorNode *findDoctorById(DoctorNode *head, int id)
{
    while (head)
    {
        if (head->data.id == id)
            return head;
        head = head->next;
    }
    return NULL;
}

void deleteDoctorById(DoctorNode **head, int id)
{
    DoctorNode *curr = *head;
    DoctorNode *prev = NULL;

    while (curr && curr->data.id != id)
    {
        prev = curr;
        curr = curr->next;
    }
    if (!curr)
        return;

    if (!prev)
        *head = curr->next;
    else
        prev->next = curr->next;

    free(curr);
    saveDoctors(*head);
}

void editDoctor(DoctorNode *head)
{
    int id;
    printf("Enter doctor ID to edit: ");
    scanf("%d", &id);
    clearInput();
    DoctorNode *node = findDoctorById(head, id);
    if (!node)
    {
        printf("Doctor not found.\n");
        return;
    }

    printf("Editing doctor: %s %s\n", node->data.firstName, node->data.lastName);
    printf("Enter new first name (%s): ", node->data.firstName);
    scanf("%49s", node->data.firstName);
    clearInput();
    printf("Enter new last name (%s): ", node->data.lastName);
    scanf("%49s", node->data.lastName);
    clearInput();
    printf("Enter new specialization (%s): ", node->data.specialization);
    scanf("%49s", node->data.specialization);
    clearInput();
    printf("Enter new phone (%s): ", node->data.phone);
    scanf("%19s", node->data.phone);
    clearInput();

    saveDoctors(head);
}

DoctorNode *searchDoctorByFirstName(DoctorNode *head, const char *firstName)
{
    DoctorNode *result = NULL;
    while (head)
    {
        if (strcasecmp(head->data.firstName, firstName) == 0)
        {
            appendDoctor(&result, head->data);
        }
        head = head->next;
    }
    return result;
}

DoctorNode *searchDoctorByLastName(DoctorNode *head, const char *lastName)
{
    DoctorNode *result = NULL;
    while (head)
    {
        if (strcasecmp(head->data.lastName, lastName) == 0)
        {
            appendDoctor(&result, head->data);
        }
        head = head->next;
    }
    return result;
}

DoctorNode *searchDoctorBySpecialization(DoctorNode *head, const char *spec)
{
    DoctorNode *result = NULL;
    while (head)
    {
        if (strcasecmp(head->data.specialization, spec) == 0)
        {
            appendDoctor(&result, head->data);
        }
        head = head->next;
    }
    return result;
}
