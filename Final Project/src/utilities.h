#pragma once
#include "common.h"

struct Utility {
    int id;
    string utilityType;
    string area;
    string status;
    double usageLevel;
};

void initUtilities(Utility utilities[], int& count);
void utilityMenu(Utility utilities[], int& count);
void addUtility(Utility utilities[], int& count);
void viewUtilities(const Utility utilities[], int count);
void updateUtility(Utility utilities[], int count);
void deleteUtility(Utility utilities[], int& count);
