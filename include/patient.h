#ifndef PATIENT_H
#define PATIENT_H

typedef struct {
    int id;
    char firstName[50];
    char lastName[50];
    char phone[20];
    int age;
} Patient;

typedef struct PatientNode {
    Patient data;
    struct PatientNode *next;
} PatientNode;


PatientNode* loadPatients();
void savePatients(PatientNode *head);
void appendPatient(PatientNode **head, Patient p);
PatientNode* findPatientById(PatientNode *head, int id);
void deletePatientById(PatientNode **head, int id);
void editPatient(PatientNode *head);
void listPatients(PatientNode *head);
void freePatients(PatientNode *head);

#endif
