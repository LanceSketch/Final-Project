#pragma once
#include <iostream>
#include <string>

using namespace std;

// Shared constants
const int MAX_RECORDS = 50;
const int NUM_DISTRICTS = 4;

// Input validation
inline int getValidInt(const string& prompt, int minVal, int maxVal) {
    int val;
    while (true) {
        cout << prompt;
        if (cin >> val && val >= minVal && val <= maxVal) {
            cin.ignore(10000, '\n');
            return val;
        }
        cout << "  [Error] Invalid input. Enter a number between " << minVal << " and " << maxVal << ".\n";
        cin.clear();
        cin.ignore(10000, '\n');
    }
}

inline string getValidString(const string& prompt) {
    string input;
    while (true) {
        cout << prompt;
        getline(cin, input);
        if (!input.empty()) return input;
        cout << "  [Error] Input cannot be empty.\n";
    }
}
