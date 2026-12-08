#pragma once
#include "common.h"

struct CitizenRequest {
    int id;
    string citizenName;
    string category;
    string location;
    string priority;
    string status;
};

void initRequests(CitizenRequest requests[], int& count);
void requestMenu(CitizenRequest requests[], int& count);
void addRequest(CitizenRequest requests[], int& count);
void viewRequests(const CitizenRequest requests[], int count);
void updateRequestStatus(CitizenRequest requests[], int count);
void deleteRequest(CitizenRequest requests[], int& count);
