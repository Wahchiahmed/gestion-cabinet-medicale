#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "./../include/utils.h"
#include "./../include/patient.h"
#include "./../include/appointment.h"
#include "./../include/doctor.h"
#include <string.h>
#include <ctype.h>

AppointmentNode *loadAppointmentsList()
{
    return loadAppointments();
}

void saveAppointmentsList(AppointmentNode *head)
{
    saveAppointments(head);
}

DoctorNode *loadDoctorsList()
{
    return loadDoctors();
}

PatientNode *loadPatientsList()
{
    return loadPatients();
}

void *getNodeByIndex(void *head, int index, char type)
{
    if (!head)
        return NULL;

    if (type == 'D')
    {
        DoctorNode *curr = (DoctorNode *)head;
        for (int i = 0; i < index && curr; i++)
            curr = curr->next;
        return curr;
    }
    else if (type == 'P')
    {
        PatientNode *curr = (PatientNode *)head;
        for (int i = 0; i < index && curr; i++)
            curr = curr->next;
        return curr;
    }
    return NULL;
}

void clearInput()
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
        ;
}

void pauseScreen()
{
    printf("\nPress Enter to continue...");
    clearInput();
    getchar();
}

int generateId()
{
    srand((unsigned int)time(NULL));
    return rand() % 100000;
}
char *strcasestr_win(const char *haystack, const char *needle)
{
    if (!*needle)
        return (char *)haystack;
    for (; *haystack; haystack++)
    {
        const char *h = haystack;
        const char *n = needle;
        while (*h && *n && tolower((unsigned char)*h) == tolower((unsigned char)*n))
        {
            h++;
            n++;
        }
        if (!*n)
            return (char *)haystack;
    }
    return NULL;
}

void mainMenu()
{
    printf("------------------------------------------------\n");
    printf("       MEDICAL OFFICE MANAGEMENT SYSTEM        \n");
    printf("------------------------------------------------\n");
    printf("1. Manage Doctors\n");
    printf("2. Manage Patients\n");
    printf("3. Manage Appointments\n");
    printf("0. Exit\n");
    printf("------------------------------------------------\n");
    printf("Enter your choice: ");
}
