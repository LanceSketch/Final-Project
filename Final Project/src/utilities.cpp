#include "utilities.h"

void initUtilities(Utility utilities[], int& count) {
    utilities[0] = {401, "Water", "North District", "Normal", 64.5};
    utilities[1] = {402, "Electricity", "Central District", "Warning", 88.2};
    utilities[2] = {403, "Waste", "East District", "Normal", 52.0};
    count = 3;
}

void utilityMenu(Utility utilities[], int& count) {
    int choice;
    do {
        cout << "\n--- UTILITY MONITORING ---\n"
             << "[1] Add Utility Sensor\n"
             << "[2] View All Utilities\n"
             << "[3] Update Usage & Status\n"
             << "[4] Delete Utility Sensor\n"
             << "[0] Back to Main Menu\n";
        choice = getValidInt("Enter choice: ", 0, 4);

        switch (choice) {
            case 1: addUtility(utilities, count); break;
            case 2: viewUtilities(utilities, count); break;
            case 3: updateUtility(utilities, count); break;
            case 4: deleteUtility(utilities, count); break;
        }
    } while (choice != 0);
}

void addUtility(Utility utilities[], int& count) {
    if (count >= MAX_RECORDS) {
        cout << "  [Error] Utility sensor limit reached.\n";
        return;
    }
    Utility u;
    u.id = getValidInt("Enter Utility ID (400-999): ", 400, 999);
    for (int i = 0; i < count; i++) {
        if (utilities[i].id == u.id) {
            cout << "  [Error] Utility ID already exists.\n";
            return;
        }
    }
    u.utilityType = getValidString("Enter Utility Type (Water/Electricity/Waste): ");
    u.area = getValidString("Enter Service Area: ");
    u.usageLevel = getValidInt("Enter Usage Load Percentage (0-100): ", 0, 100);
    u.status = (u.usageLevel >= 90) ? "Critical" : (u.usageLevel >= 75 ? "Warning" : "Normal");

    utilities[count++] = u;
    cout << "  [Success] Utility added (Auto-classified as " << u.status << ").\n";
}

void viewUtilities(const Utility utilities[], int count) {
    if (count == 0) {
        cout << "  No utility sensors active.\n";
        return;
    }
    cout << "\nID | Utility | Area | Usage (%) | Status\n";
    cout << string(68, '-') << "\n";
    for (int i = 0; i < count; i++) {
        cout << utilities[i].id << " | "
             << utilities[i].utilityType << " | "
             << utilities[i].area << " | "
             << utilities[i].usageLevel << " | "
             << utilities[i].status << "\n";
    }
}

void updateUtility(Utility utilities[], int count) {
    int id = getValidInt("Enter Utility ID to update: ", 400, 999);
    for (int i = 0; i < count; i++) {
        if (utilities[i].id == id) {
            utilities[i].usageLevel = getValidInt("Enter New Usage Percentage (0-100): ", 0, 100);
            utilities[i].status = (utilities[i].usageLevel >= 90) ? "Critical" : (utilities[i].usageLevel >= 75 ? "Warning" : "Normal");
            cout << "  [Success] Utility updated. Status is now: " << utilities[i].status << "\n";
            return;
        }
    }
    cout << "  [Error] Utility ID not found.\n";
}

void deleteUtility(Utility utilities[], int& count) {
    int id = getValidInt("Enter Utility ID to delete: ", 400, 999);
    for (int i = 0; i < count; i++) {
        if (utilities[i].id == id) {
            for (int j = i; j < count - 1; j++) utilities[j] = utilities[j + 1];
            count--;
            cout << "  [Success] Utility deleted.\n";
            return;
        }
    }
    cout << "  [Error] Utility ID not found.\n";
}
