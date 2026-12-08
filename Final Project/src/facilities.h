#pragma once
#include "common.h"

struct Facility {
    int id;
    string name;
    string type;
    string location;
    int capacity;
    string status;
};

void initFacilities(Facility facilities[], int& count);
void facilityMenu(Facility facilities[], int& count);
void addFacility(Facility facilities[], int& count);
void viewFacilities(const Facility facilities[], int count);
void updateFacility(Facility facilities[], int count);
void deleteFacility(Facility facilities[], int& count);
