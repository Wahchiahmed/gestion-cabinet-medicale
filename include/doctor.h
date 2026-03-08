#ifndef DOCTOR_H
#define DOCTOR_H

typedef struct {
    int id;
    char firstName[50];
    char lastName[50];
    char specialization[50];
    char phone[20];
} Doctor;

typedef struct DoctorNode {
    Doctor data;
    struct DoctorNode *next;
} DoctorNode;


DoctorNode* loadDoctors();
void saveDoctors(DoctorNode *head);
void appendDoctor(DoctorNode **head, Doctor d);
DoctorNode* findDoctorById(DoctorNode *head, int id);
void deleteDoctorById(DoctorNode **head, int id);
void editDoctor(DoctorNode *head);
void listDoctors(DoctorNode *head);
void freeDoctors(DoctorNode *head);

#endif
