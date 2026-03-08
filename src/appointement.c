#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "./../include/appointment.h"
#include "./../include/utils.h"

#define FILE_APPOINTMENTS "./../data/appointments.txt"

void appendAppointment(AppointmentNode **head, Appointment a)
{
    AppointmentNode *node = malloc(sizeof(AppointmentNode));
    node->data = a;
    node->next = NULL;

    if (!*head)
    {
        *head = node;
        return;
    }

    AppointmentNode *cur = *head;
    while (cur->next)
        cur = cur->next;
    cur->next = node;
}

AppointmentNode *loadAppointments()
{
    FILE *file = fopen(FILE_APPOINTMENTS, "r");
    if (!file)
        return NULL;

    AppointmentNode *head = NULL;
    Appointment temp;

    while (fscanf(file, "%d %d %d %19s %9s",
                  &temp.id,
                  &temp.doctorId,
                  &temp.patientId,
                  temp.date,
                  temp.time) == 5)
    {
        appendAppointment(&head, temp);
    }

    fclose(file);
    return head;
}

void saveAppointments(AppointmentNode *head)
{
    FILE *file = fopen(FILE_APPOINTMENTS, "w");
    if (!file)
        return;

    AppointmentNode *cur = head;
    while (cur)
    {
        fprintf(file, "%d %d %d %s %s\n",
                cur->data.id,
                cur->data.doctorId,
                cur->data.patientId,
                cur->data.date,
                cur->data.time);
        cur = cur->next;
    }

    fclose(file);
}

void listAppointments(AppointmentNode *head,
                      DoctorNode *doctorHead,
                      PatientNode *patientHead)
{
    if (!head)
    {
        printf("No appointments.\n");
        return;
    }

    printf("ID | Doctor | Patient | Date | Time\n");
    printf("----------------------------------------\n");

    while (head)
    {
        DoctorNode *d = findDoctorById(doctorHead, head->data.doctorId);
        PatientNode *p = findPatientById(patientHead, head->data.patientId);

        printf("%d | Dr. %s | %s %s | %s | %s\n",
               head->data.id,
               d ? d->data.lastName : "Unknown",
               p ? p->data.firstName : "",
               p ? p->data.lastName : "",
               head->data.date,
               head->data.time);

        head = head->next;
    }
}

AppointmentNode *findAppointmentById(AppointmentNode *head, int id)
{
    while (head)
    {
        if (head->data.id == id)
            return head;
        head = head->next;
    }
    return NULL;
}

void deleteAppointmentById(AppointmentNode **head, int id)
{
    AppointmentNode *curr = *head;
    AppointmentNode *prev = NULL;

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
    saveAppointments(*head);
}

void editAppointment(AppointmentNode *head)
{
    int id;
    printf("Enter appointment ID to edit: ");
    scanf("%d", &id);
    clearInput();
    AppointmentNode *node = findAppointmentById(head, id);
    if (!node)
    {
        printf("Appointment not found.\n");
        return;
    }

    printf("Editing appointment ID %d\n", id);
    printf("New doctor ID (%d): ", node->data.doctorId);
    scanf("%d", &node->data.doctorId);
    clearInput();
    printf("New patient ID (%d): ", node->data.patientId);
    scanf("%d", &node->data.patientId);
    clearInput();
    printf("New date (%s): ", node->data.date);
    scanf("%19s", node->data.date);
    clearInput();
    printf("New time (%s): ", node->data.time);
    scanf("%9s", node->data.time);
    clearInput();

    saveAppointments(head);
}

void freeAppointments(AppointmentNode *head)
{
    AppointmentNode *tmp;
    while (head)
    {
        tmp = head;
        head = head->next;
        free(tmp);
    }
}
