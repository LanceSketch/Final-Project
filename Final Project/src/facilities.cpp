#include "facilities.h"

void initFacilities(Facility facilities[], int& count) {
    facilities[0] = {201, "City General Hospital", "Hospital", "Central District", 500, "Operational"};
    facilities[1] = {202, "Metro Science High", "School", "North District", 1200, "Operational"};
    facilities[2] = {203, "Rizal Central Park", "Park", "West District", 3000, "Operational"};
    count = 3;
}

void facilityMenu(Facility facilities[], int& count) {
    int choice;
    do {
        cout << "\n--- PUBLIC FACILITY MANAGEMENT ---\n"
             << "[1] Add Facility\n"
             << "[2] View All Facilities\n"
             << "[3] Update Facility Status\n"
             << "[4] Delete Facility\n"
             << "[0] Back to Main Menu\n";
        choice = getValidInt("Enter choice: ", 0, 4);

        switch (choice) {
            case 1: addFacility(facilities, count); break;
            case 2: viewFacilities(facilities, count); break;
            case 3: updateFacility(facilities, count); break;
            case 4: deleteFacility(facilities, count); break;
        }
    } while (choice != 0);
}

void addFacility(Facility facilities[], int& count) {
    if (count >= MAX_RECORDS) {
        cout << "  [Error] Facility storage full.\n";
        return;
    }
    Facility f;
    f.id = getValidInt("Enter Facility ID (200-999): ", 200, 999);
    for (int i = 0; i < count; i++) {
        if (facilities[i].id == f.id) {
            cout << "  [Error] Facility ID already exists.\n";
            return;
        }
    }
    f.name = getValidString("Enter Facility Name: ");
    f.type = getValidString("Enter Type (School/Hospital/Park/GovOffice/Evacuation): ");
    f.location = getValidString("Enter Location: ");
    f.capacity = getValidInt("Enter Max Capacity: ", 10, 50000);
    f.status = getValidString("Enter Status (Operational/Maintenance/Full): ");

    facilities[count++] = f;
    cout << "  [Success] Facility added.\n";
}

void viewFacilities(const Facility facilities[], int count) {
    if (count == 0) {
        cout << "  No facilities recorded.\n";
        return;
    }
    cout << "\nID | Facility Name | Type | Location | Cap. | Status\n";
    cout << string(86, '-') << "\n";
    for (int i = 0; i < count; i++) {
        cout << facilities[i].id << " | "
             << facilities[i].name << " | "
             << facilities[i].type << " | "
             << facilities[i].location << " | "
             << facilities[i].capacity << " | "
             << facilities[i].status << "\n";
    }
}

void updateFacility(Facility facilities[], int count) {
    int id = getValidInt("Enter Facility ID to update: ", 200, 999);
    for (int i = 0; i < count; i++) {
        if (facilities[i].id == id) {
            facilities[i].capacity = getValidInt("Enter Updated Capacity: ", 10, 50000);
            facilities[i].status = getValidString("Enter New Status (Operational/Maintenance/Full): ");
            cout << "  [Success] Facility updated.\n";
            return;
        }
    }
    cout << "  [Error] Facility not found.\n";
}

void deleteFacility(Facility facilities[], int& count) {
    int id = getValidInt("Enter Facility ID to delete: ", 200, 999);
    for (int i = 0; i < count; i++) {
        if (facilities[i].id == id) {
            for (int j = i; j < count - 1; j++) facilities[j] = facilities[j + 1];
            count--;
            cout << "  [Success] Facility deleted.\n";
            return;
        }
    }
    cout << "  [Error] Facility not found.\n";
}
