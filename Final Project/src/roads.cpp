#include "roads.h"

void initRoads(Road roads[], int& count) {
    roads[0] = {104, "Rizal Avenue", "North District", 8, "Fair"};
    roads[1] = {101, "EDSA Highway", "Central District", 9, "Good"};
    roads[2] = {103, "Roxas Boulevard", "West District", 5, "Good"};
    roads[3] = {102, "Quezon Avenue", "East District", 7, "Poor"};
    count = 4;
}

void roadMenu(Road roads[], int& count) {
    int choice;
    do {
        cout << "\n--- ROAD & TRANSPORTATION MANAGEMENT ---\n"
             << "[1] Add Road\n"
             << "[2] View All Roads\n"
             << "[3] Update Road (Pointer Demonstration)\n"
             << "[4] Delete Road\n"
             << "[5] Dynamic Traffic Load Analyzer (new & delete[])\n"
             << "[0] Back to Main Menu\n";
        choice = getValidInt("Enter choice: ", 0, 5);

        switch (choice) {
            case 1: addRoad(roads, count); break;
            case 2: viewRoads(roads, count); break;
            case 3: updateRoad(roads, count); break;
            case 4: deleteRoad(roads, count); break;
            case 5: analyzeDynamicTraffic(roads, count); break;
        }
    } while (choice != 0);
}

void addRoad(Road roads[], int& count) {
    if (count >= MAX_RECORDS) {
        cout << "  [Error] Road storage is full (Max " << MAX_RECORDS << ").\n";
        return;
    }
    Road r;
    r.id = getValidInt("Enter Road ID (100-999): ", 100, 999);
    for (int i = 0; i < count; i++) {
        if (roads[i].id == r.id) {
            cout << "  [Error] Road ID already exists.\n";
            return;
        }
    }
    r.name = getValidString("Enter Road Name: ");
    r.location = getValidString("Enter District/Location: ");
    r.trafficLevel = getValidInt("Enter Traffic Level (1-10): ", 1, 10);
    r.condition = getValidString("Enter Condition (Good/Fair/Poor): ");

    roads[count++] = r;
    cout << "  [Success] Road added successfully.\n";
}

void viewRoads(const Road roads[], int count) {
    if (count == 0) {
        cout << "  No road records available.\n";
        return;
    }
    cout << "\nID | Road Name | Location | Traffic | Condition\n";
    cout << string(72, '-') << "\n";
    for (int i = 0; i < count; i++) {
        cout << roads[i].id << " | "
             << roads[i].name << " | "
             << roads[i].location << " | "
             << roads[i].trafficLevel << "/10 | "
             << roads[i].condition << "\n";
    }
}

void updateRoad(Road roads[], int count) {
    int id = getValidInt("Enter Road ID to update: ", 100, 999);
    for (int i = 0; i < count; i++) {
        if (roads[i].id == id) {
            Road* roadPtr = &roads[i];
            cout << "Updating: " << roadPtr->name << " (Memory Address: " << roadPtr << ")\n";
            roadPtr->trafficLevel = getValidInt("New Traffic Level (1-10): ", 1, 10);
            roadPtr->condition = getValidString("New Condition (Good/Fair/Poor): ");
            cout << "  [Success] Road updated via pointer dereferencing.\n";
            return;
        }
    }
    cout << "  [Error] Road ID " << id << " not found.\n";
}

void deleteRoad(Road roads[], int& count) {
    int id = getValidInt("Enter Road ID to delete: ", 100, 999);
    for (int i = 0; i < count; i++) {
        if (roads[i].id == id) {
            for (int j = i; j < count - 1; j++) {
                roads[j] = roads[j + 1];
            }
            count--;
            cout << "  [Success] Road ID " << id << " deleted.\n";
            return;
        }
    }
    cout << "  [Error] Road ID " << id << " not found.\n";
}

void analyzeDynamicTraffic(const Road roads[], int count) {
    if (count == 0) {
        cout << "  No roads available to analyze.\n";
        return;
    }

    int* trafficData = new int[count];
    int total = 0;
    int* maxPtr = nullptr;

    for (int i = 0; i < count; i++) {
        *(trafficData + i) = roads[i].trafficLevel;
        total += *(trafficData + i);
        if (maxPtr == nullptr || *(trafficData + i) > *maxPtr) {
            maxPtr = (trafficData + i);
        }
    }

    double avgTraffic = (double)total / count;
    int avgHundredths = (int)(avgTraffic * 100 + (avgTraffic >= 0 ? 0.5 : -0.5));

    cout << "\n--- DYNAMIC TRAFFIC MEMORY ANALYSIS ---\n";
    cout << "Allocated Heap Array Address : " << trafficData << "\n";
    cout << "Peak Traffic Value: " << *maxPtr << "/10 (at address " << maxPtr << ")\n";
    cout << "Citywide Average Traffic     : " << (avgHundredths / 100) << "."
         << (avgHundredths % 100 < 10 ? "0" : "") << (avgHundredths % 100) << "/10\n";

    delete[] trafficData;
    trafficData = nullptr;
    maxPtr = nullptr;
    cout << "[System] Memory freed.\n";
}
