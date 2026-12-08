#pragma once
#include "common.h"
#include "roads.h"
#include "facilities.h"
#include "emergency.h"
#include "utilities.h"
#include "request.h"

// searching.cpp
void searchAndSortMenu(Road roads[], int roadCount, CitizenRequest requests[], int reqCount);
int linearSearchRoadByName(const Road roads[], int count, const string& targetName);
int binarySearchRoadById(const Road roads[], int count, int targetId);

// sorting.cpp
void bubbleSortRoadsById(Road roads[], int count);
void selectionSortRoadsByName(Road roads[], int count);
void insertionSortRequestsByStatus(CitizenRequest requests[], int count);

// matrix.cpp
void showCityStatistics(
    const Road roads[], int roadCount,
    const Facility facilities[], int facCount,
    const EmergencyUnit units[], int unitCount,
    const Utility utilities[], int utilCount,
    const CitizenRequest requests[], int reqCount
);
void districtMatrixMenu();
void displayMatrix(int matrix[NUM_DISTRICTS][NUM_DISTRICTS], const string districts[], const string& title);
void addTrafficMatrices(int baseMatrix[NUM_DISTRICTS][NUM_DISTRICTS], int peakMatrix[NUM_DISTRICTS][NUM_DISTRICTS], int result[NUM_DISTRICTS][NUM_DISTRICTS]);
void analyzeDistrictConnections(int matrix[NUM_DISTRICTS][NUM_DISTRICTS], const string districts[]);
