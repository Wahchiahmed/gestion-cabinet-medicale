#ifndef APPOINTMENT_H
#define APPOINTMENT_H

#include "doctor.h"
#include "patient.h"

typedef struct {
    int id;
    int doctorId;
    int patientId;
    char date[20];
    char time[10];
} Appointment;

typedef struct AppointmentNode {
    Appointment data;
    struct AppointmentNode *next;
} AppointmentNode;


AppointmentNode* loadAppointments();
void saveAppointments(AppointmentNode *head);
void appendAppointment(AppointmentNode **head, Appointment a);
AppointmentNode* findAppointmentById(AppointmentNode *head, int id);
void deleteAppointmentById(AppointmentNode **head, int id);
void editAppointment(AppointmentNode *head); 
void listAppointments(AppointmentNode *head, DoctorNode *doctorHead, PatientNode *patientHead);
void freeAppointments(AppointmentNode *head);

#endif
