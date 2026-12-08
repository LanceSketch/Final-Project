#include "algorithms.h"

void showSystemInfo() {
    cout << "\n--- SYSTEM INFORMATION ---\n"
         << "Application : Smart City Infrastructure System\n"
         << "Headers Used: <iostream>, <string> (no <limits>, no <iomanip>)\n"
         << "Max Records : " << MAX_RECORDS << " per module\n";
}

int main() {
    Road roads[MAX_RECORDS];
    int roadCount = 0;

    Facility facilities[MAX_RECORDS];
    int facCount = 0;

    EmergencyUnit units[MAX_RECORDS];
    int unitCount = 0;

    Utility utilities[MAX_RECORDS];
    int utilCount = 0;

    CitizenRequest requests[MAX_RECORDS];
    int reqCount = 0;

    initRoads(roads, roadCount);
    initFacilities(facilities, facCount);
    initEmergency(units, unitCount);
    initUtilities(utilities, utilCount);
    initRequests(requests, reqCount);

    int choice;
    do {
        cout << "\n=========================================\n"
             << "     SMART CITY INFRASTRUCTURE SYSTEM    \n"
             << "=========================================\n"
             << "[1] Road & Transportation Management\n"
             << "[2] Public Facility Management\n"
             << "[3] Emergency Service Management\n"
             << "[4] Utility Monitoring\n"
             << "[5] Citizen Service Requests\n"
             << "[6] City Statistics\n"
             << "[7] Search and Sort Records\n"
             << "[8] District Connectivity Matrix\n"
             << "[9] System Information\n"
             << "[0] Exit\n"
             << "=========================================\n";
        choice = getValidInt("Enter your choice: ", 0, 9);

        switch (choice) {
            case 1: roadMenu(roads, roadCount); break;
            case 2: facilityMenu(facilities, facCount); break;
            case 3: emergencyMenu(units, unitCount); break;
            case 4: utilityMenu(utilities, utilCount); break;
            case 5: requestMenu(requests, reqCount); break;
            case 6:
                showCityStatistics(roads, roadCount, facilities, facCount,
                                   units, unitCount, utilities, utilCount,
                                   requests, reqCount);
                break;
            case 7: searchAndSortMenu(roads, roadCount, requests, reqCount); break;
            case 8: districtMatrixMenu(); break;
            case 9: showSystemInfo(); break;
            case 0: cout << "\nExiting Smart City Infrastructure System. Goodbye!\n"; break;
        }
    } while (choice != 0);

    return 0;
}
