#ifndef UTILS_H
#define UTILS_H

#include "doctor.h"
#include "patient.h"
#include "appointment.h"


AppointmentNode* loadAppointmentsList();
void saveAppointmentsList(AppointmentNode* head);


DoctorNode* loadDoctorsList();


PatientNode* loadPatientsList();


void* getNodeByIndex(void* head, int index, char type);

char *strcasestr_win(const char *haystack, const char *needle);



void clearInput();
void pauseScreen();
int generateId();
void mainMenu();

#endif
