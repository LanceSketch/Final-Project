#include "emergency.h"

void initEmergency(EmergencyUnit units[], int& count) {
    units[0] = {301, "Ambulance", "Central District", true, "Standby"};
    units[1] = {302, "FireTruck", "North District", false, "EnRoute"};
    units[2] = {303, "Police", "East District", true, "Standby"};
    count = 3;
}

void emergencyMenu(EmergencyUnit units[], int& count) {
    int choice;
    do {
        cout << "\n--- EMERGENCY SERVICE MANAGEMENT ---\n"
             << "[1] Register Emergency Unit\n"
             << "[2] View All Units\n"
             << "[3] Dispatch / Update Unit Status\n"
             << "[4] Remove Unit\n"
             << "[0] Back to Main Menu\n";
        choice = getValidInt("Enter choice: ", 0, 4);

        switch (choice) {
            case 1: addEmergencyUnit(units, count); break;
            case 2: viewEmergencyUnits(units, count); break;
            case 3: dispatchOrUpdateUnit(units, count); break;
            case 4: deleteEmergencyUnit(units, count); break;
        }
    } while (choice != 0);
}

void addEmergencyUnit(EmergencyUnit units[], int& count) {
    if (count >= MAX_RECORDS) {
        cout << "  [Error] Unit registry full.\n";
        return;
    }
    EmergencyUnit u;
    u.id = getValidInt("Enter Unit ID (300-999): ", 300, 999);
    for (int i = 0; i < count; i++) {
        if (units[i].id == u.id) {
            cout << "  [Error] Unit ID already exists.\n";
            return;
        }
    }
    u.unitType = getValidString("Enter Unit Type (Ambulance/FireTruck/Police): ");
    u.location = getValidString("Enter Assigned District: ");
    int avail = getValidInt("Is Unit Available? (1 = Yes, 0 = No): ", 0, 1);
    u.isAvailable = (avail == 1);
    u.responseStatus = u.isAvailable ? "Standby" : "EnRoute";

    units[count++] = u;
    cout << "  [Success] Emergency unit registered.\n";
}

void viewEmergencyUnits(const EmergencyUnit units[], int count) {
    if (count == 0) {
        cout << "  No emergency units registered.\n";
        return;
    }
    cout << "\nID | Type | Location | Available | Response Status\n";
    cout << string(72, '-') << "\n";
    for (int i = 0; i < count; i++) {
        cout << units[i].id << " | "
             << units[i].unitType << " | "
             << units[i].location << " | "
             << (units[i].isAvailable ? "Yes" : "No") << " | "
             << units[i].responseStatus << "\n";
    }
}

void dispatchOrUpdateUnit(EmergencyUnit units[], int count) {
    int id = getValidInt("Enter Unit ID to update: ", 300, 999);
    for (int i = 0; i < count; i++) {
        if (units[i].id == id) {
            int avail = getValidInt("Set Availability (1 = Available, 0 = Dispatched): ", 0, 1);
            units[i].isAvailable = (avail == 1);
            units[i].responseStatus = getValidString("Enter Response Status (Standby/EnRoute/OnScene): ");
            cout << "  [Success] Unit status updated.\n";
            return;
        }
    }
    cout << "  [Error] Unit ID not found.\n";
}

void deleteEmergencyUnit(EmergencyUnit units[], int& count) {
    int id = getValidInt("Enter Unit ID to remove: ", 300, 999);
    for (int i = 0; i < count; i++) {
        if (units[i].id == id) {
            for (int j = i; j < count - 1; j++) units[j] = units[j + 1];
            count--;
            cout << "  [Success] Unit removed.\n";
            return;
        }
    }
    cout << "  [Error] Unit ID not found.\n";
}
