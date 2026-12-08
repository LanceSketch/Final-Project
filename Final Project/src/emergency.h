#pragma once
#include "common.h"

struct EmergencyUnit {
    int id;
    string unitType;
    string location;
    bool isAvailable;
    string responseStatus;
};

void initEmergency(EmergencyUnit units[], int& count);
void emergencyMenu(EmergencyUnit units[], int& count);
void addEmergencyUnit(EmergencyUnit units[], int& count);
void viewEmergencyUnits(const EmergencyUnit units[], int count);
void dispatchOrUpdateUnit(EmergencyUnit units[], int count);
void deleteEmergencyUnit(EmergencyUnit units[], int& count);
