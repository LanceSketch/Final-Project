#include "request.h"

void initRequests(CitizenRequest requests[], int& count) {
    requests[0] = {501, "Maria Santos", "Road Repair", "Quezon Avenue", "High", "Pending"};
    requests[1] = {502, "Juan Dela Cruz", "Water Leak", "North District", "Medium", "In Progress"};
    requests[2] = {503, "Ana Reyes", "Streetlight", "West District", "Low", "Resolved"};
    count = 3;
}

void requestMenu(CitizenRequest requests[], int& count) {
    int choice;
    do {
        cout << "\n--- CITIZEN SERVICE REQUESTS ---\n"
             << "[1] Submit New Request\n"
             << "[2] View All Requests\n"
             << "[3] Update Request Status\n"
             << "[4] Delete Request\n"
             << "[0] Back to Main Menu\n";
        choice = getValidInt("Enter choice: ", 0, 4);

        switch (choice) {
            case 1: addRequest(requests, count); break;
            case 2: viewRequests(requests, count); break;
            case 3: updateRequestStatus(requests, count); break;
            case 4: deleteRequest(requests, count); break;
        }
    } while (choice != 0);
}

void addRequest(CitizenRequest requests[], int& count) {
    if (count >= MAX_RECORDS) {
        cout << "  [Error] Request queue full.\n";
        return;
    }
    CitizenRequest r;
    r.id = getValidInt("Enter Request ID (500-999): ", 500, 999);
    for (int i = 0; i < count; i++) {
        if (requests[i].id == r.id) {
            cout << "  [Error] Request ID already exists.\n";
            return;
        }
    }
    r.citizenName = getValidString("Enter Citizen Name: ");
    r.category = getValidString("Enter Category (Road Repair/Water Leak/Power/Waste): ");
    r.location = getValidString("Enter Location: ");
    r.priority = getValidString("Enter Priority (Low/Medium/High): ");
    r.status = "Pending";

    requests[count++] = r;
    cout << "  [Success] Request submitted with status 'Pending'.\n";
}

void viewRequests(const CitizenRequest requests[], int count) {
    if (count == 0) {
        cout << "  No citizen requests found.\n";
        return;
    }
    cout << "\nID | Citizen | Category | Location | Priority | Status\n";
    cout << string(82, '-') << "\n";
    for (int i = 0; i < count; i++) {
        cout << requests[i].id << " | "
             << requests[i].citizenName << " | "
             << requests[i].category << " | "
             << requests[i].location << " | "
             << requests[i].priority << " | "
             << requests[i].status << "\n";
    }
}

void updateRequestStatus(CitizenRequest requests[], int count) {
    int id = getValidInt("Enter Request ID to update: ", 500, 999);
    for (int i = 0; i < count; i++) {
        if (requests[i].id == id) {
            cout << "Current Status: " << requests[i].status << "\n";
            requests[i].status = getValidString("Enter New Status (Pending/In Progress/Resolved): ");
            cout << "  [Success] Request status updated.\n";
            return;
        }
    }
    cout << "  [Error] Request ID not found.\n";
}

void deleteRequest(CitizenRequest requests[], int& count) {
    int id = getValidInt("Enter Request ID to delete: ", 500, 999);
    for (int i = 0; i < count; i++) {
        if (requests[i].id == id) {
            for (int j = i; j < count - 1; j++) requests[j] = requests[j + 1];
            count--;
            cout << "  [Success] Request deleted.\n";
            return;
        }
    }
    cout << "  [Error] Request ID not found.\n";
}
