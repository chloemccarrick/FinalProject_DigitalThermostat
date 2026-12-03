//View history log
//Prints a table of step, temperature and HVAC state
// history_log.cpp - T9 View history log (owner: Chloe McCarrick)
#include <iomanip>
#include <iostream>
#include "tasks.h"

using namespace std;

// T9 Riya
const vector<LogEntry> &ThermostatController::getHistory() const { 
    return history; 
}

// T9 Riya
string HVACSystem::toString(HVACState s) {
    switch (s) {
        case HVACState::HEATING : 
            return "HEATING";
        case HVACState::COOLING : 
            return "COOLING";
        default :
            return "STANDBY";
    }
}

// T9 Chloe
void printHistoryHeader() { 
    cout << "  Step  Temp (F)  Target   Mode  HVAC\n"; 
}

// T9 Chloe
void printHistoryRow(const LogEntry &e) { 
    cout << setw(6) << e.step << " " << setw(8) << e.temperature << " " << setw(7) << e.target << " " << setw(5) << ThermostatController::modeToString(e.mode) << " " << HVACSystem::toString(e.state) << "\n";
}

// T9 Chloe
void taskShowHistory(const ThermostatController &ctrl) { 
    const vector<LogEntry> &h = ctrl.getHistory();
    if (h.empty()) {
        cout << "No history yet. Run the simulation first (option 4). \n";
        return;
    }
    cout << fixed << setprecision(1);
    printHistoryHeader();
    for (const LogEntry &e : h) {
        printHistoryRow(e);
    }
    cout << h.size() << " entries.\n";
}
