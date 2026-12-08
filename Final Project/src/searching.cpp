#include "algorithms.h"

void searchAndSortMenu(Road roads[], int roadCount, CitizenRequest requests[], int reqCount) {
    int choice;
    do {
        cout << "\n=========================================\n"
             << "           SEARCH & SORT CENTER          \n"
             << "=========================================\n"
             << "[1] Linear Search (Road by Name - O(n))\n"
             << "[2] Binary Search (Road by ID - O(log n))\n"
             << "[3] Sort Roads by ID (Bubble Sort - O(n^2))\n"
             << "[4] Sort Roads by Name (Selection Sort - O(n^2))\n"
             << "[5] Sort Requests by Status (Insertion Sort - O(n^2))\n"
             << "[0] Back to Main Menu\n";
        choice = getValidInt("Enter your choice: ", 0, 5);

        if (choice == 1) {
            string target = getValidString("Enter exact Road Name to search: ");
            int idx = linearSearchRoadByName(roads, roadCount, target);
            if (idx != -1) {
                cout << "  [Found at index " << idx << "] ID: " << roads[idx].id
                     << " | Name: " << roads[idx].name
                     << " | Traffic: " << roads[idx].trafficLevel << "/10\n";
            } else {
                cout << "  [Not Found] No road named '" << target << "'.\n";
            }
        } else if (choice == 2) {
            cout << "  [Note] Binary Search requires sorted data. Sorting Roads by ID first...\n";
            bubbleSortRoadsById(roads, roadCount);
            int targetId = getValidInt("Enter Road ID to search: ", 100, 999);
            int idx = binarySearchRoadById(roads, roadCount, targetId);
            if (idx != -1) {
                cout << "  [Found at sorted index " << idx << "] ID: " << roads[idx].id
                     << " | Name: " << roads[idx].name
                     << " | Location: " << roads[idx].location << "\n";
            } else {
                cout << "  [Not Found] Road ID " << targetId << " does not exist.\n";
            }
        } else if (choice == 3) {
            bubbleSortRoadsById(roads, roadCount);
            cout << "  [Success] Roads sorted ascending by ID using Bubble Sort.\n";
            viewRoads(roads, roadCount);
        } else if (choice == 4) {
            selectionSortRoadsByName(roads, roadCount);
            cout << "  [Success] Roads sorted alphabetically by Name using Selection Sort.\n";
            viewRoads(roads, roadCount);
        } else if (choice == 5) {
            insertionSortRequestsByStatus(requests, reqCount);
            cout << "  [Success] Citizen Requests sorted by Status using Insertion Sort.\n";
            viewRequests(requests, reqCount);
        }
    } while (choice != 0);
}

// Linear Search
int linearSearchRoadByName(const Road roads[], int count, const string& targetName) {
    for (int i = 0; i < count; i++) {
        if (roads[i].name == targetName) {
            return i;
        }
    }
    return -1;
}

// Binary Search
int binarySearchRoadById(const Road roads[], int count, int targetId) {
    int left = 0;
    int right = count - 1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (roads[mid].id == targetId) return mid;
        if (roads[mid].id < targetId) left = mid + 1;
        else right = mid - 1;
    }
    return -1;
}
