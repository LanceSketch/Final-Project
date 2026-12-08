#pragma once
#include "common.h"

struct Road {
    int id;
    string name;
    string location;
    int trafficLevel;
    string condition;
};

void initRoads(Road roads[], int& count);
void roadMenu(Road roads[], int& count);
void addRoad(Road roads[], int& count);
void viewRoads(const Road roads[], int count);
void updateRoad(Road roads[], int count);
void deleteRoad(Road roads[], int& count);
void analyzeDynamicTraffic(const Road roads[], int count);
