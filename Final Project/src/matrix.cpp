#include "algorithms.h"

void showCityStatistics(
    const Road roads[], int roadCount,
    const Facility facilities[], int facCount,
    const EmergencyUnit units[], int unitCount,
    const Utility utilities[], int utilCount,
    const CitizenRequest requests[], int reqCount
) {
    int highTrafficRoads = 0;
    for (int i = 0; i < roadCount; i++) {
        if (roads[i].trafficLevel >= 8) highTrafficRoads++;
    }

    int totalCapacity = 0;
    for (int i = 0; i < facCount; i++) {
        totalCapacity += facilities[i].capacity;
    }

    int availableUnits = 0;
    for (int i = 0; i < unitCount; i++) {
        if (units[i].isAvailable) availableUnits++;
    }

    int criticalUtilities = 0;
    for (int i = 0; i < utilCount; i++) {
        if (utilities[i].status == "Critical") criticalUtilities++;
    }

    int pending = 0, resolved = 0;
    for (int i = 0; i < reqCount; i++) {
        if (requests[i].status == "Pending") pending++;
        else if (requests[i].status == "Resolved") resolved++;
    }

    cout << "\n=========================================\n"
         << "            CITY STATISTICS\n"
         << "=========================================\n"
         << "Total Roads           : " << roadCount << "\n"
         << "High Traffic Roads    : " << highTrafficRoads << " (level 8 and up)\n"
         << "Public Facilities     : " << facCount << " (Combined Capacity: " << totalCapacity << ")\n"
         << "Emergency Units       : " << unitCount << " (Available: " << availableUnits << ")\n"
         << "Utility Sensors       : " << utilCount << " (Critical: " << criticalUtilities << ")\n"
         << "Total Requests        : " << reqCount << "\n"
         << "Pending Requests      : " << pending << "\n"
         << "Resolved Requests     : " << resolved << "\n"
         << "=========================================\n";
}

void districtMatrixMenu() {
    string districts[NUM_DISTRICTS] = {"North", "Central", "West", "East"};
    int baseMatrix[NUM_DISTRICTS][NUM_DISTRICTS] = {
        {0, 4, 2, 1},
        {4, 0, 5, 3},
        {2, 5, 0, 2},
        {1, 3, 2, 0}
    };
    int peakMatrix[NUM_DISTRICTS][NUM_DISTRICTS] = {
        {0, 3, 1, 2},
        {3, 0, 4, 2},
        {1, 4, 0, 1},
        {2, 2, 1, 0}
    };
    int combined[NUM_DISTRICTS][NUM_DISTRICTS] = {0};

    addTrafficMatrices(baseMatrix, peakMatrix, combined);
    displayMatrix(baseMatrix, districts, "Base District Connectivity / Traffic Matrix");
    displayMatrix(combined, districts, "Combined Peak District Traffic Matrix");
    analyzeDistrictConnections(combined, districts);
}

// Matrix display - nested loops, O(n^2)
void displayMatrix(int matrix[NUM_DISTRICTS][NUM_DISTRICTS], const string districts[], const string& title) {
    cout << "\n--- " << title << " ---\n";
    cout << "District |";
    for (int c = 0; c < NUM_DISTRICTS; c++) {
        cout << " " << districts[c] << " |";
    }
    cout << "\n";
    for (int r = 0; r < NUM_DISTRICTS; r++) {
        cout << districts[r] << " |";
        for (int c = 0; c < NUM_DISTRICTS; c++) {
            cout << " " << matrix[r][c] << " |";
        }
        cout << "\n";
    }
}

// Matrix addition - nested loops, O(n^2)
void addTrafficMatrices(int baseMatrix[NUM_DISTRICTS][NUM_DISTRICTS], int peakMatrix[NUM_DISTRICTS][NUM_DISTRICTS], int result[NUM_DISTRICTS][NUM_DISTRICTS]) {
    for (int r = 0; r < NUM_DISTRICTS; r++) {
        for (int c = 0; c < NUM_DISTRICTS; c++) {
            result[r][c] = baseMatrix[r][c] + peakMatrix[r][c];
        }
    }
}

// Row processing - adds up each row, O(n^2)
void analyzeDistrictConnections(int matrix[NUM_DISTRICTS][NUM_DISTRICTS], const string districts[]) {
    cout << "\n--- DISTRICT CONNECTION SUMMARY ---\n";
    for (int r = 0; r < NUM_DISTRICTS; r++) {
        int sum = 0;
        for (int c = 0; c < NUM_DISTRICTS; c++) {
            sum += matrix[r][c];
        }
        cout << districts[r] << " District total route load: " << sum << "\n";
    }
}
