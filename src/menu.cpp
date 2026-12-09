// menu.cpp - Validated input helpers: readDouble, readInt, readYesNo (owner: Riya)
// Each reads a whole line and gives up after MAX_TRIES bad inputs.

#include <iostream>
#include <string>
#include "menu.h"

using namespace std;

const int MAX_TRIES = 3; // readers give up after this many bad inputs

// Reads one whole line; true only if the entire line is a number in [low, high]
bool readDouble(const string &prompt, double low, double high, double &out) {
    for (int tries = 0; tries < MAX_TRIES; tries++) {
        cout << prompt;
        string line;
        if (!getline(cin, line)) {
            return false;
        }
        try {
            size_t used = 0;
            double value = stod(line, &used);
            if (line.find_first_not_of(" \t", used) == string::npos && value >= low && value <= high) {
                out = value;
                return true;
            }
        } catch (...) {
            // not a number, fall through to error message
        }
        cout << "Please enter a number from " << low << " to " << high << ".\n";
    }
    cout << "Too many invalid tries.\n";
    return false;
}

bool readInt(const string &prompt, int low, int hi, int &out) {
    for (int tries = 0; tries < MAX_TRIES; tries++) {
        cout << prompt;
        string line;
        if (!getline(cin, line)) {
            return false;
        }
        try {
            size_t used = 0;
            int value = stoi(line, &used);
            if (line.find_first_not_of(" \t", used) == string::npos && value >= low && value <= hi) {
                out = value;
                return true;
            }
        } catch (...) {
            // not a number, fall through to error message
        }
        cout << "Please enter a whole number from " << low << " to " << hi << ".\n";
    }
    cout << "Too many invalid tries.\n";
    return false;
}

bool readYesNo(const string &prompt, bool &out) {
    for (int tries = 0; tries < MAX_TRIES; tries++) {
        cout << prompt;
        string line;
        if (!getline(cin, line)) {
            return false;
        }
        if (line == "y" || line == "Y" || line == "yes") {
            out = true;
            return true;
        }
        if (line == "n" || line == "N" || line == "no") {
            out = false;
            return true;
        }
        cout << "Please enter y or n.\n";
    }
    cout << "Too many invalid tries.\n";
    return false;
}