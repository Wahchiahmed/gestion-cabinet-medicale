#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "./../include/patient.h"
#include "./../include/utils.h"

#define FILE_PATIENTS "./../data/patients.txt"


void appendPatient(PatientNode **head, Patient p) {
    PatientNode *node = malloc(sizeof(PatientNode));
    node->data = p;
    node->next = NULL;

    if (!*head) {
        *head = node;
        return;
    }

    PatientNode *cur = *head;
    while (cur->next) cur = cur->next;
    cur->next = node;
}


PatientNode* loadPatients() {
    FILE *file = fopen(FILE_PATIENTS, "r");
    if (!file) return NULL;

    PatientNode *head = NULL;
    Patient temp;

    while (fscanf(file, "%d %49s %49s %19s %d",
                  &temp.id,
                  temp.firstName,
                  temp.lastName,
                  temp.phone,
                  &temp.age) == 5) {
        appendPatient(&head, temp);
    }

    fclose(file);
    return head;
}


void savePatients(PatientNode *head) {
    FILE *file = fopen(FILE_PATIENTS, "w");
    if (!file) return;

    PatientNode *cur = head;
    while (cur) {
        fprintf(file, "%d %s %s %s %d\n",
                cur->data.id,
                cur->data.firstName,
                cur->data.lastName,
                cur->data.phone,
                cur->data.age);
        cur = cur->next;
    }

    fclose(file);
}


void listPatients(PatientNode *head) {
    if (!head) { printf("No patients.\n"); return; }
    printf("ID\tFirst\tLast\tPhone\tAge\n");
    printf("----------------------------------------\n");
    for (PatientNode *cur = head; cur; cur = cur->next) {
        printf("%d\t%s\t%s\t%s\t%d\n",
               cur->data.id,
               cur->data.firstName,
               cur->data.lastName,
               cur->data.phone,
               cur->data.age);
    }
}


PatientNode* findPatientById(PatientNode *head, int id) {
    while (head) {
        if (head->data.id == id) return head;
        head = head->next;
    }
    return NULL;
}


void deletePatientById(PatientNode **head, int id) {
    PatientNode *cur = *head;
    PatientNode *prev = NULL;

    while (cur && cur->data.id != id) {
        prev = cur;
        cur = cur->next;
    }

    if (!cur) return;

    if (!prev) *head = cur->next;
    else prev->next = cur->next;

    free(cur);
    savePatients(*head);
}


void editPatient(PatientNode *head) {
    int id; 
    printf("Enter patient ID to edit: "); scanf("%d", &id); clearInput();

    PatientNode *node = findPatientById(head, id);
    if (!node) { printf("Patient not found.\n"); return; }

    Patient *p = &node->data;
    printf("Editing patient: %s %s\n", p->firstName, p->lastName);

    printf("New first name (%s): ", p->firstName); scanf("%49s", p->firstName); clearInput();
    printf("New last name (%s): ", p->lastName); scanf("%49s", p->lastName); clearInput();
    printf("New phone (%s): ", p->phone); scanf("%19s", p->phone); clearInput();
    printf("New age (%d): ", p->age); scanf("%d", &p->age); clearInput();

    savePatients(head);
}


PatientNode* searchPatientByFirstName(PatientNode *head, const char *firstName) {
    PatientNode *result = NULL;
    while (head) {
        if (strcasecmp(head->data.firstName, firstName) == 0) {
            appendPatient(&result, head->data);
        }
        head = head->next;
    }
    return result;
}


PatientNode* searchPatientByLastName(PatientNode *head, const char *lastName) {
    PatientNode *result = NULL;
    while (head) {
        if (strcasecmp(head->data.lastName, lastName) == 0) {
            appendPatient(&result, head->data);
        }
        head = head->next;
    }
    return result;
}

PatientNode* searchPatientByPhone(PatientNode *head, const char *phone) {
    PatientNode *result = NULL;
    while (head) {
        if (strcmp(head->data.phone, phone) == 0) {
            appendPatient(&result, head->data);
        }
        head = head->next;
    }
    return result;
}


void printPatientsList(PatientNode *head) {
    if (!head) {
        printf("No patients found.\n");
        return;
    }
    printf("ID\tFirst\tLast\tPhone\tAge\n");
    printf("---------------------------------------\n");
    while (head) {
        printf("%d\t%s\t%s\t%s\t%d\n",
               head->data.id,
               head->data.firstName,
               head->data.lastName,
               head->data.phone,
               head->data.age);
        head = head->next;
    }
}



void freePatients(PatientNode *head) {
    PatientNode *tmp;
    while (head) {
        tmp = head;
        head = head->next;
        free(tmp);
    }
}


