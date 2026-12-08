#include "algorithms.h"

// Bubble Sort
void bubbleSortRoadsById(Road roads[], int count) {
    for (int i = 0; i < count - 1; i++) {
        bool swapped = false;
        for (int j = 0; j < count - i - 1; j++) {
            if (roads[j].id > roads[j + 1].id) {
                Road temp = roads[j];
                roads[j] = roads[j + 1];
                roads[j + 1] = temp;
                swapped = true;
            }
        }
        if (!swapped) break;
    }
}

// Selection Sort
void selectionSortRoadsByName(Road roads[], int count) {
    for (int i = 0; i < count - 1; i++) {
        int minIdx = i;
        for (int j = i + 1; j < count; j++) {
            if (roads[j].name < roads[minIdx].name) {
                minIdx = j;
            }
        }
        if (minIdx != i) {
            Road temp = roads[i];
            roads[i] = roads[minIdx];
            roads[minIdx] = temp;
        }
    }
}

// Insertion Sort
void insertionSortRequestsByStatus(CitizenRequest requests[], int count) {
    for (int i = 1; i < count; i++) {
        CitizenRequest key = requests[i];
        int j = i - 1;
        while (j >= 0 && requests[j].status > key.status) {
            requests[j + 1] = requests[j];
            j--;
        }
        requests[j + 1] = key;
    }
}
